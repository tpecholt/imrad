// Android implementation of the platform services declared in platform.h.
//
// Design note: everything the editor needs at runtime (templates, styles,
// fonts, icons) lives in the APK's assets/. ImGui's file loading and the
// editor's project I/O both work on real paths, so on first start we unpack
// assets/ into the app's private, writable directory and from then on treat
// that directory exactly like the desktop "rootPath". This keeps the portable
// part of the editor completely unaware that it runs on Android.

#include "platform.h"
#include "utils.h"
#include "version_android.h" // IMRAD_ASSETS_VERSION

#include <imgui.h> // IM_ALLOC / IM_FREE

#include <android/log.h>
#include <android/asset_manager.h>
#include <android_native_app_glue.h>

#include <cerrno>
#include <cstring>
#include <fstream>
#include <sstream>

#define LOG_TAG "ImRAD"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Set by the native activity glue in app/main_android.cpp before anything
// else touches the platform layer.
static android_app* g_App = nullptr;
static std::string g_RootPath;
static std::string g_UserPath;

void SetAndroidApp(android_app* app)
{
    g_App = app;
}

static AAssetManager* Assets()
{
    return g_App && g_App->activity ? g_App->activity->assetManager : nullptr;
}

// Reads a whole asset into memory. Returns false when the asset is missing.
static bool ReadAsset(const std::string& name, std::string* out)
{
    AAssetManager* mgr = Assets();
    if (!mgr)
        return false;
    AAsset* asset = AAssetManager_open(mgr, name.c_str(), AASSET_MODE_BUFFER);
    if (!asset)
        return false;
    off64_t size = AAsset_getLength64(asset);
    out->resize((size_t)size);
    if (size > 0)
    {
        int64_t read = AAsset_read(asset, &(*out)[0], (size_t)size);
        if (read != size)
        {
            AAsset_close(asset);
            return false;
        }
    }
    AAsset_close(asset);
    return true;
}

// Recursively unpacks one asset directory into `dstDir`.
static void UnpackAssetDir(AAssetManager* mgr, const std::string& assetDir, const std::string& dstDir)
{
    AAssetDir* dir = AAssetManager_openDir(mgr, assetDir.c_str());
    if (!dir)
        return;

    fs::create_directories(u8path(dstDir));

    const char* name = nullptr;
    while ((name = AAssetDir_getNextFileName(dir)) != nullptr)
    {
        std::string assetName = assetDir.empty() ? name : assetDir + "/" + name;
        std::string dstName = dstDir + "/" + name;

        std::string data;
        if (!ReadAsset(assetName, &data))
        {
            // Not a file: recurse into the subdirectory. AAssetDir cannot tell
            // files and directories apart, so a failed file read means "try
            // the directory case".
            UnpackAssetDir(mgr, assetName, dstName);
            continue;
        }

        std::ofstream fo(u8path(dstName), std::ios::binary | std::ios::trunc);
        if (!fo)
        {
            LOGE("cannot write %s", dstName.c_str());
            continue;
        }
        fo.write(data.data(), (std::streamsize)data.size());
    }
    AAssetDir_close(dir);
}

// Unpacks only when the destination is missing or older than the manifest.
// A version marker file keeps start-up fast on subsequent launches and lets a
// new APK (new version code / new unpacker) refresh the content.
static void UnpackAssetsOnce(const std::string& root, const char* versionTag)
{
    AAssetManager* mgr = Assets();
    if (!mgr)
        return;

    std::string markerPath = root + "/.assets-version";
    std::string current;
    {
        std::ifstream fi(u8path(markerPath));
        if (fi)
            std::getline(fi, current);
    }
    if (current == versionTag && fs::exists(u8path(root + "/style/Roboto-Regular.ttf")))
        return;

    LOGI("unpacking assets to %s", root.c_str());
    for (const char* sub : { "style", "template", "doc" })
    {
        std::string probe = std::string(sub) + "/";
        UnpackAssetDir(mgr, sub, root + "/" + sub);
        (void)probe;
    }

    std::ofstream fo(u8path(markerPath), std::ios::trunc);
    fo << versionTag << "\n";
}

// Required by imrad.h: the library asks the platform for a file that is
// bundled in assets/ rather than present on disk. The caller owns the buffer
// (IM_ALLOC, freed by ImGui's allocator).
std::pair<void*, int> GetAndroidAsset(const char* filename)
{
    std::pair<void*, int> ret(nullptr, 0);
    AAssetManager* mgr = Assets();
    if (!mgr)
        return ret;
    AAsset* asset = AAssetManager_open(mgr, filename, AASSET_MODE_BUFFER);
    if (!asset)
        return ret;
    off64_t length = AAsset_getLength64(asset);
    void* data = IM_ALLOC((size_t)length);
    int64_t read = AAsset_read(asset, data, (size_t)length);
    AAsset_close(asset);
    if (read != length)
    {
        IM_FREE(data);
        return ret;
    }
    ret.first = data;
    ret.second = (int)length;
    return ret;
}

std::string GetRootPath()
{
    return g_RootPath;
}

std::string GetUserPath()
{
    return g_UserPath;
}

void InitPlatform()
{
    if (!g_App || !g_App->activity)
        return;

    // Files dir is private to the app and does not need any permission on any
    // Android version (12..16 included). This is where projects are stored.
    g_UserPath = g_App->activity->internalDataPath;

    // The rest of the editor expects a flat "root" containing style/,
    // template/ and the user's projects. Use a dedicated subdirectory so the
    // ImGui ini file and the unpacked assets do not mix with projects.
    g_RootPath = g_UserPath;

    // ASSETS_VERSION is bumped by the build when asset content changes, so an
    // app update refreshes style/template without wiping user projects.
    UnpackAssetsOnce(g_RootPath, IMRAD_ASSETS_VERSION);

    LOGI("root path: %s", g_RootPath.c_str());
}

std::string OpenFileDialog(const std::vector<const char*>& filters)
{
    // No native file dialogs on Android; the editor opens its built-in
    // browser instead whenever HasNativeFileDialogs() is false.
    return "";
}

std::string SaveFileDialog(const char* defaultName, const std::vector<const char*>& filters)
{
    return "";
}

bool HasNativeFileDialogs()
{
    return false;
}

void InitStylesWatcher(std::function<void()>)
{
    // The style folder is unpacked from assets and not user-editable on
    // Android; nothing to watch.
}

bool OpenInShell(const std::string& path)
{
    if (!g_App || !g_App->activity)
        return false;

    JNIEnv* env = nullptr;
    JavaVM* vm = g_App->activity->vm;
    bool attached = false;
    if (vm->GetEnv((void**)&env, JNI_VERSION_1_6) != JNI_OK)
    {
        if (vm->AttachCurrentThread(&env, nullptr) != JNI_OK)
            return false;
        attached = true;
    }

    jclass clazz = env->GetObjectClass(g_App->activity->clazz);
    jmethodID method = env->GetMethodID(clazz, "openInShell", "(Ljava/lang/String;)V");
    bool ok = false;
    if (method)
    {
        jstring jpath = env->NewStringUTF(path.c_str());
        env->CallVoidMethod(g_App->activity->clazz, method, jpath);
        env->DeleteLocalRef(jpath);
        ok = true;
    }
    env->DeleteLocalRef(clazz);
    if (attached)
        vm->DetachCurrentThread();
    return ok;
}

float GetContentScale()
{
    // Filled in by the activity glue from the display's densityDpi.
    extern float g_AndroidContentScale;
    return g_AndroidContentScale;
}

void GetMonitorDpi(float* dpi, float* contentScale)
{
    // Android reports density in dots per inch (logical), which is what the
    // designer needs to place dp-sized widgets.
    extern float g_AndroidDpi;
    extern float g_AndroidContentScale;
    *dpi = g_AndroidDpi;
    *contentScale = g_AndroidContentScale;
}

void PlatformFrame()
{
    // Nothing to poll: rotation/insets/back arrive through JNI callbacks and
    // are applied by the activity glue.
}
