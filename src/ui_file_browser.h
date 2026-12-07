#pragma once

#include <string>
#include <vector>
#include <functional>

// Built-in file browser.
//
// Desktop uses the system dialogs (nativefiledialog); Android has no such
// thing and no permission-free access to arbitrary storage, so the editor
// browses its own writable directory instead (GetUserPath()). The dialog is
// purpose-built for the editor: it understands the two file kinds it ever
// asks for (headers and image/zip resources) and can create folders.
//
// Usage:
//   fileBrowser.Open(FileBrowser::Kind::Header, FileBrowser::Mode::Open,
//                    "", [](const std::string& path) { ...; });
//   fileBrowser.Draw();            // once per frame, next to the other dialogs

class FileBrowser
{
public:
    enum class Kind
    {
        Header,   // .h / .hpp
        Source,   // .cpp
        Image,    // .png .jpg .tga .bmp .gif or .res/.zip
        Any,
    };

    enum class Mode
    {
        Open,
        Save,
    };

    void Open(Kind kind, Mode mode, const std::string& defaultName,
              std::function<void(const std::string&)> callback);

    bool IsOpen() const { return isOpen; }
    void Close();

    /// Call every frame from the editor's main UI pass.
    void Draw();

    /// Directory currently shown; defaults to the writable user root.
    void SetDirectory(const std::string& dir);

private:
    void Refresh();
    bool IsAllowed(const std::string& filename) const;
    void Confirm();

    bool isOpen = false;
    Kind kind = Kind::Header;
    Mode mode = Mode::Open;
    std::string dir;
    std::string nameBuffer;
    std::string error;
    std::vector<std::string> dirs;
    std::vector<std::string> files;
    std::function<void(const std::string&)> callback;
};

extern FileBrowser fileBrowser;
