#include "ui_file_browser.h"
#include "platform.h"
#include "utils.h"
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>
#include <IconsFontAwesome6.h>
#include <algorithm>

FileBrowser fileBrowser;

namespace {

std::string extensionOf(const std::string& name)
{
    auto i = name.find_last_of('.');
    if (i == std::string::npos)
        return "";
    std::string ext = name.substr(i);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return ext;
}

// Human readable filter hint shown in the dialog header.
const char* FilterLabel(FileBrowser::Kind) { return ""; }

} // namespace

void FileBrowser::Open(Kind k, Mode m, const std::string& defaultName,
                       std::function<void(const std::string&)> clb)
{
    kind = k;
    mode = m;
    callback = std::move(clb);
    nameBuffer = defaultName;
    error.clear();
    if (dir.empty())
        dir = GetUserPath();
    // Opening an image from a project should start next to that project.
    if (mode == Mode::Open && !defaultName.empty())
    {
        std::string d = u8string(u8path(defaultName).parent_path());
        if (!d.empty() && fs::exists(u8path(d)))
            dir = d;
    }
    Refresh();
    isOpen = true;
}

void FileBrowser::Close()
{
    isOpen = false;
    callback = nullptr;
    error.clear();
}

void FileBrowser::SetDirectory(const std::string& d)
{
    dir = d;
    Refresh();
}

bool FileBrowser::IsAllowed(const std::string& filename) const
{
    std::string ext = extensionOf(filename);
    switch (kind)
    {
    case Kind::Header:
        return ext == ".h" || ext == ".hpp";
    case Kind::Source:
        return ext == ".cpp" || ext == ".cc";
    case Kind::Image:
        return ext == ".png" || ext == ".jpg" || ext == ".jpeg" ||
               ext == ".tga" || ext == ".bmp" || ext == ".gif" ||
               ext == ".res" || ext == ".zip";
    case Kind::Any:
    default:
        return true;
    }
}

void FileBrowser::Refresh()
{
    dirs.clear();
    files.clear();
    error.clear();

    if (dir.empty() || !fs::exists(u8path(dir)))
    {
        dir = GetUserPath();
        if (dir.empty() || !fs::exists(u8path(dir)))
        {
            error = "Storage directory is not available";
            return;
        }
    }

    std::error_code ec;
    fs::directory_iterator it(u8path(dir), ec);
    if (ec)
    {
        error = ec.message();
        return;
    }
    for (; it != fs::directory_iterator(); it.increment(ec))
    {
        if (ec)
            break;
        std::string name = u8string(it->path().filename());
        if (name.empty() || name[0] == '.')
            continue;
        std::error_code derr;
        if (it->is_directory(derr))
            dirs.push_back(name);
        else if (IsAllowed(name))
            files.push_back(name);
    }
    std::sort(dirs.begin(), dirs.end());
    std::sort(files.begin(), files.end());
}

void FileBrowser::Confirm()
{
    if (nameBuffer.empty())
    {
        error = "Enter a file name";
        return;
    }
    std::string name = nameBuffer;
    std::string ext = extensionOf(name);
    if (ext.empty())
    {
        switch (kind)
        {
        case Kind::Header: name += ".h"; break;
        case Kind::Source: name += ".cpp"; break;
        default: break;
        }
    }
    fs::path p = u8path(dir) / u8path(name);

    if (mode == Mode::Open && !fs::exists(p))
    {
        error = "File does not exist";
        return;
    }
    if (mode == Mode::Save && fs::exists(p))
    {
        error = "File already exists, choose another name";
        return;
    }

    std::string result = u8string(p);
    auto clb = callback;
    Close();
    if (clb)
        clb(result);
}

void FileBrowser::Draw()
{
    if (!isOpen)
        return;

    ImGui::SetNextWindowSize({ 520, 620 }, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints({ 320, 320 }, { FLT_MAX, FLT_MAX });
    bool open = true;
    std::string title = mode == Mode::Open ? "Open###FileBrowser" : "Save as###FileBrowser";
    if (!ImGui::Begin(title.c_str(), &open, ImGuiWindowFlags_NoSavedSettings))
    {
        ImGui::End();
        if (!open)
            Close();
        return;
    }
    if (!open)
    {
        ImGui::End();
        Close();
        return;
    }

    // Current directory, with an "up" button.
    if (ImGui::Button(ICON_FA_ARROW_UP " Up"))
    {
        std::string parent = u8string(u8path(dir).parent_path());
        std::string root = GetUserPath();
        if (!parent.empty() && parent.size() >= root.size())
        {
            dir = parent;
            Refresh();
        }
    }
    ImGui::SameLine();
    ImGui::TextDisabled("%s", dir.c_str());
    ImGui::Separator();

    float footer = ImGui::GetFrameHeightWithSpacing() * (mode == Mode::Save ? 2.5f : 1.5f);
    if (ImGui::BeginChild("browser", { -1, -footer }, ImGuiChildFlags_Borders))
    {
        for (const auto& d : dirs)
        {
            std::string label = std::string(ICON_FA_FOLDER " ") + d;
            if (ImGui::Selectable(label.c_str(), false, ImGuiSelectableFlags_AllowDoubleClick))
            {
                dir = u8string(u8path(dir) / u8path(d));
                Refresh();
                ImGui::EndChild();
                ImGui::End();
                return;
            }
        }
        for (const auto& f : files)
        {
            bool selected = f == nameBuffer;
            std::string label = std::string(ICON_FA_FILE " ") + f;
            if (ImGui::Selectable(label.c_str(), selected, ImGuiSelectableFlags_AllowDoubleClick))
            {
                nameBuffer = f;
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                {
                    std::string full = u8string(u8path(dir) / u8path(f));
                    auto clb = callback;
                    Close();
                    if (clb)
                        clb(full);
                    ImGui::EndChild();
                    ImGui::End();
                    return;
                }
            }
        }
        if (dirs.empty() && files.empty() && error.empty())
            ImGui::TextDisabled("(empty)");
    }
    ImGui::EndChild();

    if (mode == Mode::Save)
    {
        if (ImGui::Button(ICON_FA_FOLDER_PLUS " New folder"))
            ImGui::OpenPopup("new-folder");
        if (ImGui::BeginPopup("new-folder"))
        {
            static char buf[128] = "";
            ImGui::InputTextWithHint("##name", "folder name", buf, sizeof(buf));
            if (ImGui::Button("Create") && buf[0])
            {
                std::error_code ec;
                fs::create_directories(u8path(dir) / u8path(buf), ec);
                if (ec)
                    error = ec.message();
                else
                {
                    Refresh();
                    buf[0] = 0;
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::EndPopup();
        }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##fname", "file name", &nameBuffer);
    }

    if (error != "")
        ImGui::TextColored({ 1, 0.4f, 0.4f, 1 }, "%s", error.c_str());

    float bw = 120;
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - bw * 2 - ImGui::GetStyle().ItemSpacing.x
                         - ImGui::GetStyle().WindowPadding.x);
    if (ImGui::Button("Cancel", { bw, 0 }))
        Close();
    ImGui::SameLine();
    bool enabled = (mode == Mode::Save) || !nameBuffer.empty();
    ImGui::BeginDisabled(!enabled);
    if (ImGui::Button(mode == Mode::Open ? "Open" : "Save", { bw, 0 }))
        Confirm();
    ImGui::EndDisabled();

    ImGui::End();
}
