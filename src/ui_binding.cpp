// Generated with ImRAD 0.10-WIP
// github.com/xyz

#include "ui_binding.h"
#include "ui_new_field.h"
#include "ui_message_box.h"
#include "utils.h"

BindingDlg bindingDlg;


void BindingDlg::OpenPopup(std::function<void(ImRad::ModalResult)> clb)
{
    callback = clb;
    modalResult = ImRad::None;
    ImRad::GetUserData().dimBgRatio = 1.f;
    IM_ASSERT(ID && "Call Draw at least once to get ID assigned");
    ImGui::OpenPopup(ID);
    Init();
}

void BindingDlg::ClosePopup(ImRad::ModalResult mr)
{
    modalResult = mr;
    ImRad::GetUserData().dimBgRatio = 0.f;
}

void BindingDlg::Draw()
{
    /// @dpi-info 141.357,1.5
    /// @style imrad
    /// @unit dp
    /// @begin TopWindow
    const float dp = ImRad::GetUserData().dpiScale;
    ID = ImGui::GetID("###BindingDlg");
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 8*dp, 8*dp });
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 5*dp, 5*dp });
    ImGui::SetNextWindowSize({ 450*dp, 350*dp }, ImGuiCond_FirstUseEver); //{ 450*dp, 350*dp }
    ImGui::SetNextWindowSizeConstraints({ 0, 0 }, { FLT_MAX, FLT_MAX });
    bool tmpOpen = true;
    if (ImGui::BeginPopupModal("Binding###BindingDlg", &tmpOpen, ImGuiWindowFlags_NoCollapse))
    {
        if (ImRad::GetUserData().activeActivity != "")
            ImRad::RenderDimmedBackground(ImRad::GetUserData().WorkRect(), ImRad::GetUserData().dimBgRatio);
        if (modalResult != ImRad::None)
        {
            ImGui::CloseCurrentPopup();
            if (modalResult != ImRad::Cancel)
                callback(modalResult);
        }
        ImGui::PopStyleVar(2);
        DrawPopups();
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 8*dp, 8*dp });
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 5*dp, 5*dp });
        /// @separator

        /// @begin Text
        hb1.BeginLayout();
        ImGui::PushStyleColor(ImGuiCol_Text, 0xff4d4dff);
        ImGui::TextUnformatted(ImRad::Format(" {}=", name).c_str());
        hb1.AddSize(0 * ImGui::GetStyle().ItemSpacing.x, ImRad::HBox::ItemSize);
        ImGui::PopStyleColor();
        /// @end Text

        /// @begin Spacer
        ImGui::SameLine(0, 1 * ImGui::GetStyle().ItemSpacing.x);
        ImRad::Dummy({ hb1.GetSize(), 0 });
        hb1.AddSize(1 * ImGui::GetStyle().ItemSpacing.x, ImRad::HBox::Stretch(1.0f));
        /// @end Spacer

        /// @begin Text
        ImGui::SameLine(0, 1 * ImGui::GetStyle().ItemSpacing.x);
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextUnformatted(ImRad::Format("{}{}", type, forceReference?" &":"").c_str());
        hb1.AddSize(1 * ImGui::GetStyle().ItemSpacing.x, ImRad::HBox::ItemSize);
        ImGui::PopStyleColor();
        /// @end Text

        auto ps = PrepareString(expr, false);
        /// @begin Input
        ImGui::PushFont(font, (0));
        ImGui::SetNextItemWidth(-1);
        ImGui::InputText("##expr", &expr, ImGuiInputTextFlags_CallbackCharFilter, IMRAD_INPUTTEXT_EVENT(BindingDlg, OnTextInputFilter));
        if (ImGui::IsItemActive())
            ImRad::GetUserData().imeType = ImRad::ImeText;
        ImGui::PopFont();
        if (ImGui::IsWindowAppearing())
            ImGui::SetKeyboardFocusHere(-1);
        if (focusExpr)
        {
            //forceFocus
            if (ImGui::IsItemFocused())
                focusExpr = false;
            ImGui::SetKeyboardFocusHere(-1);
        }
        /// @end Input

        DrawTextArgs(ps);

        /// @begin Text
        hb3.BeginLayout();
        ImRad::Spacing(1);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted("Available fields");
        hb3.AddSize(0 * ImGui::GetStyle().ItemSpacing.x, ImRad::HBox::ItemSize);
        /// @end Text

        /// @begin Spacer
        ImGui::SameLine(0, 1 * ImGui::GetStyle().ItemSpacing.x);
        ImRad::Dummy({ hb3.GetSize(), 0 });
        hb3.AddSize(1 * ImGui::GetStyle().ItemSpacing.x, ImRad::HBox::Stretch(1.0f));
        /// @end Spacer

        /// @begin CheckBox
        ImGui::SameLine(0, 1 * ImGui::GetStyle().ItemSpacing.x);
        if (ImGui::Checkbox("show all", &showAll))
            Refresh();
        hb3.AddSize(1 * ImGui::GetStyle().ItemSpacing.x, ImRad::HBox::ItemSize);
        /// @end CheckBox

        /// @begin Table
        ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, { 3*dp, 3*dp });
        if (ImGui::BeginTable("table1", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_BordersOuterH | ImGuiTableFlags_BordersOuterV | ImGuiTableFlags_ScrollY, { -1, -36*dp }))
        {
            ImGui::TableSetupColumn("Name", 0, 0);
            ImGui::TableSetupColumn("Type", 0, 0);
            ImGui::TableSetupScrollFreeze(0, 1);
            ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
            ImGui::TableHeadersRow();
            ImGui::PopItemFlag();

            for (int i = 0; i < vars.size(); ++i)
            {
                auto& _item = vars[i];
                ImGui::PushID(i);
                ImGui::TableNextRow(0, 0);
                ImGui::TableSetColumnIndex(0);
                /// @separator

                /// @begin Selectable
                ImGui::PushStyleVar(ImGuiStyleVar_SelectableTextAlign, { 0, 0 });
                if (ImRad::Selectable(vars[i].first.c_str(), false, ImGuiSelectableFlags_NoAutoClosePopups | ImGuiSelectableFlags_SpanAllColumns, { 0, 0 }))
                {
                    OnVarClicked();
                }
                ImGui::PopStyleVar();
                /// @end Selectable

                /// @begin Selectable
                ImRad::TableNextColumn(1);
                ImGui::BeginDisabled(true);
                ImGui::PushStyleVar(ImGuiStyleVar_SelectableTextAlign, { 0, 0 });
                ImRad::Selectable(vars[i].second.c_str(), false, ImGuiSelectableFlags_NoAutoClosePopups, { 0, 0 });
                ImGui::PopStyleVar();
                ImGui::EndDisabled();
                /// @end Selectable

                /// @separator
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
        ImGui::PopStyleVar();
        ImGui::PopItemFlag();
        /// @end Table

        /// @begin Button
        hb5.BeginLayout();
        ImRad::Spacing(1);
        if (ImGui::Button(" New Field... ", { 0, 25*dp }))
        {
            OnNewField();
        }
        hb5.AddSize(0 * ImGui::GetStyle().ItemSpacing.x, ImRad::HBox::ItemSize);
        /// @end Button

        /// @begin Spacer
        ImGui::SameLine(0, 1 * ImGui::GetStyle().ItemSpacing.x);
        ImRad::Dummy({ hb5.GetSize(), 0 });
        hb5.AddSize(1 * ImGui::GetStyle().ItemSpacing.x, ImRad::HBox::Stretch(1.0f));
        /// @end Spacer

            bool exprValid = true;
            /*if (type == "bool" || type == "float" || type == "int")
                exprValid = stx::count_if(expr, [](char c) { return !std::isspace(c); });*/
            //combo.items requires carefully embedded nulls so disable editing here
            if (type == "std::vector<std::string>" &&
                (expr.empty() || expr[0] != '{' || expr.find('{', 1) != std::string::npos || expr.back() != '}'))
                exprValid = false;
            if (forceReference && expr.empty())
                exprValid = false;

        /// @begin Button
        ImGui::SameLine(0, 1 * ImGui::GetStyle().ItemSpacing.x);
        ImGui::BeginDisabled(!exprValid);
        if (ImGui::Button("OK", { 80*dp, 25*dp }))
        {
            OkButton_Change();
        }
        hb5.AddSize(1 * ImGui::GetStyle().ItemSpacing.x, 80*dp);
        ImGui::EndDisabled();
        /// @end Button

        /// @begin Button
        ImGui::SameLine(0, 1 * ImGui::GetStyle().ItemSpacing.x);
        if (ImGui::Button("Cancel", { 80*dp, 25*dp }) ||
            ImGui::Shortcut(ImGuiKey_Escape))
        {
            ClosePopup(ImRad::Cancel);
        }
        hb5.AddSize(1 * ImGui::GetStyle().ItemSpacing.x, 80*dp);
        /// @end Button

        /// @separator
        ImGui::EndPopup();
    }
    ImGui::PopStyleVar(2);
    /// @end TopWindow
}

void BindingDlg::DrawTextArgs(const PreparedString& ps)
{
    if (ps.error)
        return;
    UIContext ctx;
    ctx.colors[UIContext::Color::DrawArgs] = 0xff6060ff;
    ::DrawTextArgs(ps, ctx, ImGui::GetStyle().FramePadding, ImGui::GetItemRectSize());
}

void BindingDlg::Refresh()
{
    vars = codeGen->GetVarExprs(showAll ? "" : type, forceReference, curArray);
}

void BindingDlg::OnNewField()
{
    newFieldPopup.mode = NewFieldPopup::NewField;
    newFieldPopup.varType = ""; //allow all types f.e. vector<string> for taking its .size()
    newFieldPopup.scope = "";
    newFieldPopup.codeGen = codeGen;
    newFieldPopup.OpenPopup([this] {
        Refresh();
        });
}

void BindingDlg::OnVarClicked()
{
    int idx = ImGui::TableGetRowIndex() - 1; //header row
    if (type == "std::string")
        expr += "{" + vars[idx].first + "}";
    else if (type == "std::vector<std::string>")
        expr = "{" + vars[idx].first + "}";
    else
        expr = vars[idx].first;
    focusExpr = true;
}

int BindingDlg::OnTextInputFilter(ImGuiInputTextCallbackData& data)
{
    return DefaultCharFilter(&data);
}

void BindingDlg::Init()
{
    showAll = type == "std::string";
    Refresh();
}

void BindingDlg::ResetLayout()
{
    // ImGui::GetCurrentWindow()->HiddenFramesCannotSkipItems = 2;
    hb1.Reset();
    hb3.Reset();
    hb5.Reset();
}

void BindingDlg::OkButton_Change()
{
    if (forceReference && !cpp::is_lvalue(expr)) {
        messageBox.title = "Expression";
        messageBox.message = "\"" + name + "\" field requires an l-value expression";
        messageBox.buttons = ImRad::Ok;
        messageBox.OpenPopup();
        return;
    }
    ClosePopup(ImRad::Ok);
}

void BindingDlg::DrawPopups()
{
    // TODO: Draw dependent popups here
    newFieldPopup.Draw();
    messageBox.Draw();
}
