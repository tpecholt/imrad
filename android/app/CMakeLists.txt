# CMake build of the ImRAD editor for Android.
#
# Only the portable core of the editor is compiled here; the desktop-only
# pieces (GLFW, nativefiledialog, cpp-httplib, GTK) are excluded and replaced
# by src/app/platform_android.cpp.

cmake_minimum_required(VERSION 3.22.1)
project(imrad_android C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(IMRAD_ROOT ${CMAKE_CURRENT_LIST_DIR}/../..)
set(IMGUI_DIR ${IMRAD_ROOT}/3rdparty/imgui)
set(STB_DIR ${IMRAD_ROOT}/3rdparty/stb)
set(FA_DIR ${IMRAD_ROOT}/3rdparty/fa)
set(FREETYPE_DIR ${IMRAD_ROOT}/3rdparty/freetype)
set(GHC_FS_DIR ${IMRAD_ROOT}/3rdparty/ghc-filesystem)
set(SRC_DIR ${IMRAD_ROOT}/src)

# ---------------------------------------------------------------------------
# Third-party: freetype (ImGui font rasterizer)
# ---------------------------------------------------------------------------
set(FT_DISABLE_ZLIB TRUE CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 TRUE CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG TRUE CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ TRUE CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI TRUE CACHE BOOL "" FORCE)
set(FT_BUILD_SHARED_LIBS FALSE CACHE BOOL "" FORCE)
add_subdirectory(${FREETYPE_DIR} freetype EXCLUDE_FROM_ALL)

# ---------------------------------------------------------------------------
# Third-party: stb (image loading)
# ---------------------------------------------------------------------------
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE ${STB_DIR})

# ---------------------------------------------------------------------------
# Dear ImGui
# ---------------------------------------------------------------------------
add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp
    ${IMGUI_DIR}/misc/freetype/imgui_freetype.cpp
    ${IMGUI_DIR}/backends/imgui_impl_android.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
target_compile_definitions(imgui PUBLIC IMGUI_ENABLE_FREETYPE)
target_include_directories(imgui PUBLIC
    ${IMGUI_DIR}
    ${FREETYPE_DIR}/include
)
target_link_libraries(imgui PUBLIC freetype)

# ---------------------------------------------------------------------------
# Generated version header (the desktop build uses configure_file for this)
# ---------------------------------------------------------------------------
set(IMRAD_VERSION_STRING "0.10-WIP")
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/version.h
     "#define IMRAD_VERSION \"${IMRAD_VERSION_STRING}\"\n")

# ---------------------------------------------------------------------------
# Editor core (everything except the GLFW front end)
# ---------------------------------------------------------------------------
# src/imrad.cpp contains the editor logic and the desktop main(). main() is
# guarded by #ifndef ANDROID, so the same translation unit works here.
# src/*.cpp only: src/app/ is listed explicitly below.
file(GLOB IMRAD_CORE_SOURCES
    ${SRC_DIR}/*.cpp
)
list(APPEND IMRAD_CORE_SOURCES ${SRC_DIR}/app/platform_android.cpp)

add_library(imrad_core STATIC ${IMRAD_CORE_SOURCES})
target_include_directories(imrad_core PUBLIC
    ${CMAKE_CURRENT_BINARY_DIR}
    ${SRC_DIR}
    ${ANDROID_NDK}/sources/android/native_app_glue
    ${SRC_DIR}/app
    ${IMGUI_DIR}
    ${FA_DIR}
    ${STB_DIR}
    ${GHC_FS_DIR}/include
)
target_compile_definitions(imrad_core PUBLIC
    ANDROID
    GLFW_INCLUDE_NONE
    IMRAD_WITH_LOAD_TEXTURE
)
target_link_libraries(imrad_core PUBLIC
    imgui
    stb
    freetype
    GLESv3
    EGL
    log
    android
)
# ImGui symbols are used from imrad.h (implemented inside imrad.cpp)
target_compile_options(imrad_core PRIVATE -Wno-unused-parameter)

# ---------------------------------------------------------------------------
# Native activity
# ---------------------------------------------------------------------------
add_library(imrad SHARED
    ${SRC_DIR}/app/main_android.cpp
    # native_app_glue ships as a source file; prebuilt .a files were removed
    # from the NDK, so compile it together with the activity.
    ${ANDROID_NDK}/sources/android/native_app_glue/android_native_app_glue.c
)
target_include_directories(imrad PRIVATE
    ${SRC_DIR}
    ${SRC_DIR}/app
    ${IMGUI_DIR}
    ${ANDROID_NDK}/sources/android/native_app_glue
)
target_link_libraries(imrad PRIVATE
    imrad_core
    android
    log
    EGL
    GLESv3
)

# 16 KB page size support (Android 15+). NDK r28+ is aligned by default; for
# older toolchains pass the page size flags explicitly. The Gradle build sets
# ANDROID_SUPPORT_FLEXIBLE_PAGE_SIZES which normally covers this, but being
# explicit keeps the linker honest for every NDK.
if(CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a" OR CMAKE_ANDROID_ARCH_ABI STREQUAL "x86_64")
    target_link_options(imrad PRIVATE
        "-Wl,-z,max-page-size=16384"
    )
endif()

# Always build a symbol table so crashes can be symbolized from the APK.
target_link_options(imrad PRIVATE "-Wl,--build-id=sha1")
