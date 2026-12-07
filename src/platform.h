#pragma once

#include <string>
#include <vector>
#include <functional>

// Platform services used by the editor.
//
// Desktop implementations live in platform.cpp, the Android ones in
// app/platform_android.cpp. Keeping the whole platform dependency surface in
// this one header is what makes the rest of the editor portable: everything
// else only talks to these functions.

///\param filter "Headers|h,hpp"
std::string OpenFileDialog(const std::vector<const char*>& filters);
std::string SaveFileDialog(const char* defaultName, const std::vector<const char*>& filters);

/// True when the platform has real file dialogs. When false the editor falls
/// back to its built-in file browser (Android).
bool HasNativeFileDialogs();

std::string GetRootPath();

/// Directory the editor is allowed to read/write user projects from.
/// On desktop this is unrestricted (empty means "no restriction").
std::string GetUserPath();

/// Called on startup, before the ImGui context is used. Android uses it to
/// unpack assets/template and assets/style into the writable root.
void InitPlatform();

/// Watch the style folder for changes and call `fun` when something changes.
/// Android has no cheap recursive watcher (inotify on /data is fine but the
/// folder is re-read on focus anyway), so it may be a no-op there.
void InitStylesWatcher(std::function<void()>);

/// Open a URL or file with the system handler.
bool OpenInShell(const std::string& path);

/// Called from the main loop every frame on Android only; used to apply
/// changes coming from the Java activity (rotation, insets, back button).
void PlatformFrame();

/// Content scale (device pixel ratio) of the main window. 1.0 on desktop
/// without HiDPI, ~2..3 on phones.
float GetContentScale();

/// Physical DPI of the main monitor plus its content scale, used when saving
/// a project (the generated code stores the design DPI).
void GetMonitorDpi(float* dpi, float* contentScale);
