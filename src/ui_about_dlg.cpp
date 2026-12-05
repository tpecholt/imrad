// Generated with ImRAD 0.10-WIP
// visit https://github.com/tpecholt/imrad

#include "ui_about_dlg.h"
#include "utils.h"

AboutDlg aboutDlg;

void AboutDlg::OpenPopup(std::function<void(ImRad::ModalResult)> clb)
{
    // NOTE: This method is auto-generated
    _callback = clb;
    _modalResult = ImRad::None;
    ImRad::GetUserData().dimBgRatio = 1.f;
    IM_ASSERT(_ID && "Call Draw at least once to get ID assigned");
    ImGui::OpenPopup(_ID);
    Init();
}

void AboutDlg::ClosePopup(ImRad::ModalResult mr)
{
    // NOTE: This method is auto-generated
    _modalResult = mr;
    ImRad::GetUserData().dimBgRatio = 0.f;
}


void AboutDlg::Init()
{
    // TODO: Add your code here
}

void AboutDlg::Draw()
{
    /// @dpi-info 141.357,1.25
    /// @style imrad
    /// @unit dp
    /// @begin TopWindow
    const float dp = ImRad::GetUserData().dpiScale;
    _ID = ImGui::GetID("###AboutDlg");
    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImGui::GetStyleColorVec4(ImGuiCol_TitleBgActive));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 40*dp, 12*dp });
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 10*dp, 7*dp });
    ImGui::SetNextWindowPos(ImRad::GetUserData().WorkRect().GetCenter(), 0, { 0.5f, 0.5f }); //Center
    ImGui::SetNextWindowSize({ 350*dp, 325*dp }, ImGuiCond_FirstUseEver); //{ 350*dp, 325*dp }
    ImGui::SetNextWindowSizeConstraints({ 0, 0 }, { FLT_MAX, FLT_MAX });
    bool tmpOpen = true;
    if (ImGui::BeginPopupModal("About###AboutDlg", &tmpOpen, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize))
    {
        if (ImRad::GetUserData().activeActivity != "")
            ImRad::RenderDimmedBackground(ImRad::GetUserData().WorkRect(), ImRad::GetUserData().dimBgRatio);
        if (_modalResult != ImRad::None)
        {
            ImGui::CloseCurrentPopup();
            if (_modalResult != ImRad::Cancel)
                _callback(_modalResult);
        }
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(1);
        DrawPopups();
        ImGui::PushStyleColor(ImGuiCol_PopupBg, ImGui::GetStyleColorVec4(ImGuiCol_TitleBgActive));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 40*dp, 12*dp });
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 10*dp, 7*dp });
        /// @separator

        /// @begin Image
        if (!value1)
            value1 = ImRad::LoadTextureFromFile("style/icon-40.png");
        ImGui::Image(value1.id, { (float)value1.w, (float)value1.h }, { 0, 0 }, { 1, 1 }); //StretchPolicy::Scale
        /// @end Image

        // TODO: Add Draw calls of dependent popup windows here

        /// @begin Text
        ImGui::SameLine(0, 2 * ImGui::GetStyle().ItemSpacing.x);
        ImGui::PushFont(nullptr, uiFontSize*1.5f);
        ImGui::TextUnformatted(ImRad::Format("{}", VER_STR).c_str());
        ImGui::PopFont();
        /// @end Text

        /// @begin Child
        ImRad::Spacing(1);
        ImVec2 tmpSize1{ -1, -1 };
        ImRad::IgnoreWindowPaddingData tmpPadding1;
        ImRad::PushIgnoreWindowPadding(&tmpSize1, &tmpPadding1);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, 0xffc0c0c0);
        if (ImGui::BeginChild("child1", tmpSize1, ImGuiChildFlags_AlwaysUseWindowPadding | ImGuiChildFlags_NavFlattened, ImGuiWindowFlags_NoSavedSettings))
        {
            /// @separator

            /// @begin Text
            ImGui::TextUnformatted(ImRad::Format("built with ImGui {}", IMGUI_VERSION).c_str());
            /// @end Text

            /// @begin Text
            ImGui::TextUnformatted("Tomas Pecholt");
            /// @end Text

            /// @begin Text
            ImRad::Spacing(2);
            ImGui::PushFont(nullptr, uiFontSize*1.1f);
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextUnformatted("Interesting links");
            ImGui::PopStyleColor();
            ImGui::PopFont();
            /// @end Text

            /// @begin Table
            if (ImGui::BeginTable("table1", 2, 0, { -1, 0 }))
            {
                ImGui::TableSetupColumn("A", ImGuiTableColumnFlags_WidthFixed, 0*dp);
                ImGui::TableSetupColumn("B", ImGuiTableColumnFlags_WidthStretch, 0);
                ImGui::TableSetupScrollFreeze(0, 0);
                ImGui::TableNextRow(0, 0);
                ImGui::TableSetColumnIndex(0);
                /// @separator

                /// @begin Text
                ImGui::PushStyleColor(ImGuiCol_Text, 0xff003398);
                ImGui::TextUnformatted("Project page");
                ImGui::PopStyleColor();
                if (ImGui::IsItemHovered())
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                if (ImGui::IsItemHovered())
                    HoverURL();
                if (ImGui::IsItemClicked())
                    OpenURL();
                /// @end Text

                /// @begin Text
                ImRad::TableNextColumn(2);
                ImRad::Spacing(1);
                ImGui::PushStyleColor(ImGuiCol_Text, 0xff003398);
                ImGui::TextUnformatted("Tutorials & How To");
                ImGui::PopStyleColor();
                if (ImGui::IsItemHovered())
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                if (ImGui::IsItemHovered())
                    HoverURL();
                if (ImGui::IsItemClicked())
                    OpenURL();
                /// @end Text

                /// @begin Text
                ImRad::TableNextColumn(2);
                ImRad::Spacing(1);
                ImGui::PushStyleColor(ImGuiCol_Text, 0xff003398);
                ImGui::TextUnformatted("Report a bug");
                ImGui::PopStyleColor();
                if (ImGui::IsItemHovered())
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                if (ImGui::IsItemHovered())
                    HoverURL();
                if (ImGui::IsItemClicked())
                    OpenURL();
                /// @end Text

                /// @begin Text
                ImRad::TableNextColumn(2);
                ImRad::Spacing(1);
                ImGui::PushStyleColor(ImGuiCol_Text, 0xff003398);
                ImGui::TextUnformatted("Releases");
                ImGui::PopStyleColor();
                if (ImGui::IsItemHovered())
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                if (ImGui::IsItemHovered())
                    HoverURL();
                if (ImGui::IsItemClicked())
                    OpenURL();
                /// @end Text

                /// @separator
                ImGui::EndTable();
            }
            /// @end Table

            /// @begin Table
            ImRad::Spacing(2);
            if (ImGui::BeginTable("table2", 2, ImGuiTableFlags_NoPadOuterX | ImGuiTableFlags_NoPadInnerX, { -1, 0 }))
            {
                ImGui::TableSetupColumn("left-stretch", ImGuiTableColumnFlags_WidthStretch, 0);
                ImGui::TableSetupColumn("content", ImGuiTableColumnFlags_WidthFixed, 0*dp);
                ImGui::TableSetupScrollFreeze(0, 0);
                ImGui::TableNextRow(0, 0);
                ImGui::TableSetColumnIndex(0);
                /// @separator

                /// @begin Button
                ImRad::TableNextColumn(1);
                if (ImGui::Button("OK", { 80*dp, 25*dp }) ||
                    ImGui::Shortcut(ImGuiKey_Escape))
                {
                    ClosePopup(ImRad::Ok);
                }
                /// @end Button

                /// @separator
                ImGui::EndTable();
            }
            /// @end Table

            /// @separator
        }
        ImGui::EndChild();
        ImGui::PopStyleColor();
        ImRad::PopIgnoreWindowPadding(tmpPadding1);
        /// @end Child

        /// @separator
        ImGui::EndPopup();
    }
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(1);
    /// @end TopWindow
}


void AboutDlg::OpenURL()
{
    switch (ImGui::TableGetRowIndex())
    {
    case 0:
        ShellExec(GITHUB_URL);
        break;
    case 1:
        ShellExec(GITHUB_URL + "/wiki");
        break;
    case 2:
        ShellExec(GITHUB_URL + "/issues");
        break;
    case 3:
        ShellExec(GITHUB_URL + "/releases");
        break;
    }
}

void AboutDlg::HoverURL()
{
    ImVec2 p1 = ImGui::GetItemRectMin();
    ImVec2 p2 = ImGui::GetItemRectMax();
    auto* dl = ImGui::GetWindowDrawList();
    float dp = ImRad::GetUserData().dpiScale;
    dl->AddLine({ p1.x, p2.y }, { p2.x, p2.y }, 0xff003399, 1*dp);
}

void AboutDlg::DrawPopups()
{
    // TODO: Draw dependent popups here
}
