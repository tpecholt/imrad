// Android front end for the ImRAD editor.
//
// This file is the Android equivalent of the desktop main(): it owns the
// activity lifecycle, the EGL surface and the input pumping. All editor logic
// comes from the shared core (see editor_core.h / src/imrad.cpp).
//
// Based on Dear ImGui's official Android example
// (examples/example_android_opengl3) which is Apache-2.0 / MIT.

#include <android/log.h>
#include <android_native_app_glue.h>
#include <android/asset_manager.h>
#include <android/input.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <jni.h>

#include <imgui.h>
#include <imgui_internal.h> // GetTopMostAndVisiblePopupModal
#include <backends/imgui_impl_android.h>
#include <backends/imgui_impl_opengl3.h>

#include <string>

#include "utils.h"
#include "platform.h"
#include "imrad.h"
#include "editor_core.h"

#define LOG_TAG "ImRAD"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// --- GL context ------------------------------------------------------------
static EGLDisplay g_EglDisplay = EGL_NO_DISPLAY;
static EGLSurface g_EglSurface = EGL_NO_SURFACE;
static EGLContext g_EglContext = EGL_NO_CONTEXT;
static EGLConfig  g_EglConfig;
static struct android_app* g_App = nullptr;
static bool g_Initialized = false;
static std::string g_IniFilename;

// --- Display state fed by the Java activity ---------------------------------
float g_AndroidDpi = 160.f;
float g_AndroidContentScale = 1.f;
static int g_StatusBarHeight = 0;
static int g_NavBarHeight = 0;
static int g_KbdHeight = 0;
static int g_RotAngle = 0;
static int g_ImeType = 0;
static ImGuiID g_longPressID = 0;
static JNIEnv* g_javaEnv = nullptr;
static jclass g_nativeActivityClazz = nullptr;
static bool g_backPressed = false;

void SetAndroidApp(struct android_app* app);
void UpdateScreenRect();

// ---------------------------------------------------------------------------
// JNI callbacks invoked by MainActivity.java
// ---------------------------------------------------------------------------

extern "C" JNIEXPORT void JNICALL
Java_com_example_imrad_MainActivity_OnGlobalLayout(JNIEnv*, jobject, jint statusBarHeight,
                                                   jint navBarHeight, jint kbdHeight)
{
    g_StatusBarHeight = statusBarHeight;
    g_NavBarHeight = navBarHeight;
    g_KbdHeight = kbdHeight;
    bool kbdShown = (float)kbdHeight / ImRad::GetUserData().dpiScale > 100;
    if (!kbdShown)
        g_ImeType = 0;
    UpdateScreenRect();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_imrad_MainActivity_OnScreenRotation(JNIEnv*, jobject, jint angle)
{
    g_RotAngle = angle;
    UpdateScreenRect();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_imrad_MainActivity_OnInputCharacter(JNIEnv*, jobject, jint ch)
{
    ImGui::GetIO().AddInputCharacter(ch);
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_imrad_MainActivity_OnSpecialKey(JNIEnv*, jobject, jint code)
{
    ImGuiKey key = code == 4 ? ImGuiKey_AppBack : ImGuiKey_AppForward;
    ImGui::GetIO().AddKeyEvent(key, true);
    ImGui::GetIO().AddKeyEvent(key, false);
    // The back gesture also arrives as ImGuiKey_AppBack, so editors and the
    // in-app navigation can react to it the same way as on desktop.
    if (code == 4)
        g_backPressed = true;
}

// Back button: close the topmost popup, otherwise ask the editor to shut down.
extern "C" JNIEXPORT void JNICALL
Java_com_example_imrad_MainActivity_OnBackPressed(JNIEnv*, jobject)
{
    g_backPressed = true;
}

// ---------------------------------------------------------------------------
// EGL / lifecycle
// ---------------------------------------------------------------------------

void UpdateScreenRect()
{
    ImRad::GetUserData().kbdHeight = g_KbdHeight;
    switch (g_RotAngle) {
        case 0:
            ImRad::GetUserData().displayOffsetMin = { 0, (float)g_StatusBarHeight };
            ImRad::GetUserData().displayOffsetMax = { 0, (float)g_NavBarHeight };
            break;
        case 90:
            ImRad::GetUserData().displayOffsetMin = { 0, (float)g_StatusBarHeight };
            ImRad::GetUserData().displayOffsetMax = { (float)g_NavBarHeight, 0 };
            break;
        case 270:
            ImRad::GetUserData().displayOffsetMin = { (float)g_NavBarHeight, (float)g_StatusBarHeight };
            ImRad::GetUserData().displayOffsetMax = { 0, 0 };
            break;
        default:
            break;
    }
}

static int ShowSoftKeyboardInput(int mode)
{
    if (!g_javaEnv || !g_nativeActivityClazz)
        return -1;
    jmethodID method_id = g_javaEnv->GetMethodID(g_nativeActivityClazz, "showSoftInput", "(I)V");
    if (method_id == nullptr)
        return -4;
    g_javaEnv->CallVoidMethod(g_App->activity->clazz, method_id, mode);
    return 0;
}

static void PerformHapticFeedback(int kind)
{
    if (!g_javaEnv || !g_nativeActivityClazz)
        return;
    jmethodID method_id = g_javaEnv->GetMethodID(g_nativeActivityClazz, "performHapticFeedback", "(I)V");
    if (!method_id)
        return;
    g_javaEnv->CallVoidMethod(g_App->activity->clazz, method_id, kind);
}

static void GetDisplayInfo()
{
    if (!g_javaEnv || !g_nativeActivityClazz)
        return;

    jmethodID method_id = g_javaEnv->GetMethodID(g_nativeActivityClazz, "getDpi", "()I");
    if (method_id) {
        jint dpi = g_javaEnv->CallIntMethod(g_App->activity->clazz, method_id);
        g_AndroidDpi = (float)dpi;
        ImRad::GetUserData().dpiScale = (float)dpi / 140.f;
        // Round dpiScale otherwise when using box sizers floating point errors in imgui
        // accumulate and cause the window contentRegionRect to grow continuously.
        ImRad::GetUserData().dpiScale =
            (float)std::round(1000 * ImRad::GetUserData().dpiScale) / 1000.f;
        g_AndroidContentScale = ImRad::GetUserData().dpiScale;
        ImGui::GetStyle().FontScaleDpi = ImRad::GetUserData().dpiScale;
    }

    method_id = g_javaEnv->GetMethodID(g_nativeActivityClazz, "getRotation", "()I");
    if (method_id) {
        g_RotAngle = g_javaEnv->CallIntMethod(g_App->activity->clazz, method_id);
        UpdateScreenRect();
    }
}

static void PlatformInit(struct android_app* app)
{
    ANativeWindow_acquire(app->window);

    if (g_EglDisplay == EGL_NO_DISPLAY)
    {
        g_EglDisplay = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if (g_EglDisplay == EGL_NO_DISPLAY)
            LOGE("eglGetDisplay() returned EGL_NO_DISPLAY");
        if (eglInitialize(g_EglDisplay, nullptr, nullptr) != EGL_TRUE)
            LOGE("eglInitialize() returned with an error");

        const EGLint egl_attributes[] = {
            EGL_BLUE_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_RED_SIZE, 8,
            EGL_DEPTH_SIZE, 24, EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_NONE };
        EGLint num_configs = 0;
        if (eglChooseConfig(g_EglDisplay, egl_attributes, nullptr, 0, &num_configs) != EGL_TRUE)
            LOGE("eglChooseConfig() returned with an error");
        if (num_configs == 0)
            LOGE("eglChooseConfig() returned 0 matching config");
        eglChooseConfig(g_EglDisplay, egl_attributes, &g_EglConfig, 1, &num_configs);
        EGLint egl_format;
        eglGetConfigAttrib(g_EglDisplay, g_EglConfig, EGL_NATIVE_VISUAL_ID, &egl_format);
        ANativeWindow_setBuffersGeometry(app->window, 0, 0, egl_format);
    }
    if (g_EglContext == EGL_NO_CONTEXT)
    {
        const EGLint egl_context_attributes[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
        g_EglContext = eglCreateContext(g_EglDisplay, g_EglConfig, EGL_NO_CONTEXT,
                                        egl_context_attributes);
        if (g_EglContext == EGL_NO_CONTEXT)
            LOGE("eglCreateContext() returned EGL_NO_CONTEXT");
    }
    if (g_EglSurface == EGL_NO_SURFACE)
    {
        g_EglSurface = eglCreateWindowSurface(g_EglDisplay, g_EglConfig, app->window, nullptr);
        eglMakeCurrent(g_EglDisplay, g_EglSurface, g_EglSurface, g_EglContext);
    }

    if (!g_Initialized)
    {
        g_Initialized = true;

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();

        // Keep the ini in the app's private storage. g_IniFilename must outlive
        // the ImGui context.
        g_IniFilename = std::string(app->activity->internalDataPath) + "/imgui.ini";
        io.IniFilename = g_IniFilename.c_str();
        io.ConfigWindowsMoveFromTitleBarOnly = true;

        ImGui_ImplAndroid_Init(app->window);
        ImGui_ImplOpenGL3_Init("#version 300 es");

        // JNI plumbing for the soft keyboard, haptics and display metrics.
        JavaVM* java_vm = app->activity->vm;
        if (java_vm->GetEnv((void**)&g_javaEnv, JNI_VERSION_1_6) == JNI_ERR ||
            java_vm->AttachCurrentThread(&g_javaEnv, nullptr) != JNI_OK)
        {
            LOGE("JNI initialization failed");
        }
        if (g_javaEnv)
        {
            jclass clazz = g_javaEnv->GetObjectClass(app->activity->clazz);
            if (clazz)
                g_nativeActivityClazz = (jclass)g_javaEnv->NewGlobalRef(clazz);
            if (!g_nativeActivityClazz)
                LOGE("JNI class lookup failed");
        }

        // Unpacks assets (style, template) into the writable directory and
        // sets rootPath/GetUserPath().
        SetAndroidApp(app);
        InitPlatform();
        rootPath = GetRootPath();

        // DPI must be known before the style (and its fonts) is loaded, so the
        // display info is queried first. InitPlatform() has already set the
        // asset manager root, which is why this can happen after it.
        GetDisplayInfo();
        io.MouseDragThreshold *= ImRad::GetUserData().dpiScale;

        InitEditorCore();
        // InitEditorCore() ran before the window existed; reload the style now
        // that the device DPI is known so fonts are rasterized at the correct
        // size.
        reloadStyle = true;
    }
}

// Called during app switching so resources can be released without losing state.
static void FreeMem()
{
    if (g_EglSurface != EGL_NO_SURFACE)
    {
        eglMakeCurrent(g_EglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        eglDestroySurface(g_EglDisplay, g_EglSurface);
        g_EglSurface = EGL_NO_SURFACE;
    }
}

static void PlatformShutdown()
{
    if (!g_Initialized)
        return;

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplAndroid_Shutdown();
    EditorShutdown();
    ImGui::DestroyContext();

    if (g_EglDisplay != EGL_NO_DISPLAY)
    {
        eglMakeCurrent(g_EglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (g_EglContext != EGL_NO_CONTEXT)
            eglDestroyContext(g_EglDisplay, g_EglContext);
        if (g_EglSurface != EGL_NO_SURFACE)
            eglDestroySurface(g_EglDisplay, g_EglSurface);
        eglTerminate(g_EglDisplay);
    }
    g_EglDisplay = EGL_NO_DISPLAY;
    g_EglContext = EGL_NO_CONTEXT;
    g_EglSurface = EGL_NO_SURFACE;

    if (g_javaEnv && g_App && g_App->activity)
    {
        if (g_nativeActivityClazz)
            g_javaEnv->DeleteGlobalRef(g_nativeActivityClazz);
        g_App->activity->vm->DetachCurrentThread();
    }
    g_nativeActivityClazz = nullptr;
    g_javaEnv = nullptr;

    if (g_App && g_App->window)
        ANativeWindow_release(g_App->window);

    g_Initialized = false;
}

static void MainLoopStep()
{
    if (g_EglDisplay == EGL_NO_DISPLAY || g_EglSurface == EGL_NO_SURFACE)
        return;

    // Handle the back button: close the topmost popup first, then quit.
    if (g_backPressed)
    {
        g_backPressed = false;
        if (ImGui::GetTopMostAndVisiblePopupModal())
            ImGui::CloseCurrentPopup();
        else
            EditorRequestShutdown();
    }

    EditorBeginFrame();

    // Soft keyboard and haptics are driven by the editor's ImRad user data.
    if (ImRad::GetUserData().imeType != g_ImeType) {
        g_ImeType = ImRad::GetUserData().imeType;
        ShowSoftKeyboardInput(g_ImeType);
    }
    if (ImRad::GetUserData().longPressID != g_longPressID) {
        g_longPressID = ImRad::GetUserData().longPressID;
        if (g_longPressID)
            PerformHapticFeedback(0);
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame();
    ImGui::NewFrame();

    EditorFrame(true);

    const ImVec4 clear_color(0.19f, 0.23f, 0.26f, 1.00f);
    ImGui::Render();
    glViewport(0, 0, (int)ImGui::GetIO().DisplaySize.x, (int)ImGui::GetIO().DisplaySize.y);
    glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w,
                 clear_color.z * clear_color.w, clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    eglSwapBuffers(g_EglDisplay, g_EglSurface);
}

// ---------------------------------------------------------------------------
// Native activity glue
// ---------------------------------------------------------------------------

static void handleAppCmd(struct android_app* app, int32_t appCmd)
{
    switch (appCmd)
    {
    case APP_CMD_INIT_WINDOW:
        PlatformInit(app);
        break;
    case APP_CMD_TERM_WINDOW:
        FreeMem();
        break;
    case APP_CMD_WINDOW_RESIZED:
    case APP_CMD_CONFIG_CHANGED:
        // Rotation and window size changes are reported by the activity; the
        // ImGui backend picks up the new surface size on the next frame.
        break;
    case APP_CMD_GAINED_FOCUS:
        // The editor reloads files changed on disk when it regains focus; this
        // is handled inside EditorFrame(). Nothing to do here.
        break;
    default:
        break;
    }
}

static int32_t handleInputEvent(struct android_app* app, AInputEvent* inputEvent)
{
    return ImGui_ImplAndroid_HandleInputEvent(inputEvent);
}

void android_main(struct android_app* app)
{
    app->onAppCmd = handleAppCmd;
    app->onInputEvent = handleInputEvent;
    SetAndroidApp(app);

    while (true)
    {
        int out_events;
        struct android_poll_source* out_data;

        // Block while the app is not visible, poll otherwise.
        while (ALooper_pollOnce(g_Initialized ? 0 : -1, nullptr, &out_events,
                                (void**)&out_data) >= 0)
        {
            if (out_data != nullptr)
                out_data->process(app, out_data);

            if (app->destroyRequested != 0)
            {
                if (g_Initialized)
                    PlatformShutdown();
                return;
            }
        }

        MainLoopStep();
    }
}
