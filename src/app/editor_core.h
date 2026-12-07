#pragma once

#include <string>

// Interface between the portable editor core (src/imrad.cpp) and the front
// ends that own the window, the GL context and the input pumping:
//
//   desktop -> src/imrad.cpp (main + GLFW)
//   android -> src/app/main_android.cpp (android_native_app_glue + EGL)
//
// Declaring the core here keeps the Android entry point free of the editor's
// internal types.

void InitEditorCore();

/// Draws one editor frame. Call between ImGui::NewFrame() and ImGui::Render().
void EditorFrame(bool focused);

/// Advances the Init/Run state machine; call once per iteration.
void EditorBeginFrame();

/// True when all tabs are closed and shutdown can proceed.
bool EditorWantsShutdown();

/// Asks the editor to close (back button / window close).
void EditorRequestShutdown();

/// Releases per-platform resources owned by the core. Call before destroying
/// the ImGui context.
void EditorShutdown();

// Shared editor state that the front ends need.
extern std::string rootPath;
extern bool reloadStyle;
