#include "node_container.h"
#include "node_window.h"
#include "stx.h"
#include "imrad.h"
#include "cppgen.h"
#include "binding_input.h"
#include "binding_eval.h"
#include "ui_table_cols.h"
#include "ui_message_box.h"
#include <algorithm>
#include <array>

Table::ColumnData::ColumnData()
{
    sizingPolicy.add$(ImGuiTableColumnFlags_None);
    sizingPolicy.add$(ImGuiTableColumnFlags_WidthFixed);
    sizingPolicy.add$(ImGuiTableColumnFlags_WidthStretch);

    flags.add$(ImGuiTableColumnFlags_AngledHeader);
    flags.add$(ImGuiTableColumnFlags_DefaultHide);
    flags.add$(ImGuiTableColumnFlags_DefaultSort);
    //flags.add$(ImGuiTableColumnFlags_Disabled);
    flags.add$(ImGuiTableColumnFlags_NoClip);
    flags.add$(ImGuiTableColumnFlags_NoHeaderLabel);
    flags.add$(ImGuiTableColumnFlags_NoHeaderWidth);
    flags.add$(ImGuiTableColumnFlags_NoHide);
    flags.add$(ImGuiTableColumnFlags_NoResize);
    flags.add$(ImGuiTableColumnFlags_NoSort);
    flags.add$(ImGuiTableColumnFlags_NoSortAscending);
    flags.add$(ImGuiTableColumnFlags_NoSortDescending);
}

Table::ColumnData::ColumnData(const std::string& l, ImGuiTableColumnFlags_ policy, float w)
    : ColumnData()
{
    label = l;
    sizingPolicy = policy;
    width = w;
}

std::string
Table::ColumnData::SizingPolicyString()
{
    if (sizingPolicy & ImGuiTableColumnFlags_WidthFixed)
        return "(Fixed)";
    else if (sizingPolicy & ImGuiTableColumnFlags_WidthStretch)
        return "(Stretch)";
    else
        return "";
}

std::vector<UINode::Prop>
Table::ColumnData::Properties()
{
    std::vector<UINode::Prop> props;
    InsertProps(props, PropCat::Behavior, {
        { "flags", &flags },
        { "label", &label },
        { "sizingPolicy", &sizingPolicy },
        { "width", &width },
        { "visible", &visible },
    });
    return props;
}

bool Table::ColumnData::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    int fl;
    if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
            changed = InputDirectValFlags("flags", &flags, Defaults().flags, ctx);
            break;
        case 1:
            ImGui::Text("label");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&label, InputBindable_Modified, ctx);
            break;
        case 2:
            ImGui::Text("sizingPolicy");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = sizingPolicy != Defaults().sizingPolicy ? InputDirectVal_Modified : 0;
            changed = InputDirectValEnum(&sizingPolicy, fl, ctx);
            break;
        case 3:
            ImGui::Text("width");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = width - Defaults().width ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&width, fl, ctx);
            break;
        case 4:
            ImGui::Text("visible");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = visible != Defaults().visible ? InputBindable_Modified : 0;
            changed = InputBindable(&visible, InputBindable_Modified, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("visible", &visible, ctx);
            break;
        }
    }
    return changed;
}

Table::Table(UIContext& ctx)
{
    size_x = -1; //here 0 has the same effect as -1 but -1 works with our sizing visualization
    size_y = DEFAULT_ITEM_WIDTH / 2;

    flags.add$(ImGuiTableFlags_Resizable);
    flags.add$(ImGuiTableFlags_Reorderable);
    flags.add$(ImGuiTableFlags_Hideable);
    flags.add$(ImGuiTableFlags_Sortable);
    flags.add$(ImGuiTableFlags_ContextMenuInBody);
    flags.separator();
    flags.add$(ImGuiTableFlags_RowBg);
    flags.add$(ImGuiTableFlags_BordersInnerH);
    flags.add$(ImGuiTableFlags_BordersInnerV);
    flags.add$(ImGuiTableFlags_BordersOuterH);
    flags.add$(ImGuiTableFlags_BordersOuterV);
    //flags.add$(ImGuiTableFlags_NoBordersInBody);
    //flags.add$(ImGuiTableFlags_NoBordersInBodyUntilResize);
    flags.separator();
    flags.add$(ImGuiTableFlags_SizingFixedFit);
    flags.add$(ImGuiTableFlags_SizingFixedSame);
    //flags.add$(ImGuiTableFlags_SizingStretchProp); combined flag, looks confusing
    flags.add$(ImGuiTableFlags_SizingStretchSame);
    flags.separator();
    flags.add$(ImGuiTableFlags_PadOuterX);
    flags.add$(ImGuiTableFlags_NoPadOuterX);
    flags.add$(ImGuiTableFlags_NoPadInnerX);
    flags.add$(ImGuiTableFlags_ScrollX);
    flags.add$(ImGuiTableFlags_ScrollY);
    flags.add$(ImGuiTableFlags_HighlightHoveredColumn);

    scrollRefreshButton.add$(ImGuiDir_None);
    scrollRefreshButton.add$(ImGuiDir_Up);
    scrollRefreshButton.add$(ImGuiDir_Down);

    columnData.resize(3);
    for (size_t i = 0; i < columnData.size(); ++i)
        columnData[i].label = std::string(1, (char)('A' + i));
}

std::unique_ptr<Widget> Table::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<Table>(*this);
    //rowCount can be shared
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* Table::DoDraw(UIContext& ctx)
{
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    if (style_cellPadding.has_value())
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, style_cellPadding.eval_px(ctx));
    if (style_rounding.has_value())
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, style_rounding.eval_px(ctx));
    if (!style_headerBg.empty())
        ImGui::PushStyleColor(ImGuiCol_TableHeaderBg, style_headerBg.eval(ImGuiCol_TableHeaderBg, ctx));
    if (!style_rowBg.empty())
        ImGui::PushStyleColor(ImGuiCol_TableRowBg, style_rowBg.eval(ImGuiCol_TableRowBg, ctx));
    if (!style_rowBgAlt.empty())
        ImGui::PushStyleColor(ImGuiCol_TableRowBgAlt, style_rowBgAlt.eval(ImGuiCol_TableRowBgAlt, ctx));
    if (!style_childBg.empty())
        ImGui::PushStyleColor(ImGuiCol_ChildBg, style_childBg.eval(ImGuiCol_ChildBg, ctx));
    if (!style_borderLight.empty())
        ImGui::PushStyleColor(ImGuiCol_TableBorderLight, style_borderLight.eval(ImGuiCol_TableBorderLight, ctx));
    if (!style_borderStrong.empty())
        ImGui::PushStyleColor(ImGuiCol_TableBorderStrong, style_borderStrong.eval(ImGuiCol_TableBorderStrong, ctx));
    if (scrollWhenDragging)
        ImRad::PushInvisibleScrollbar();

    int n = std::max(1, (int)columnData.size());
    ImVec2 size{ size_x.eval_px(ImGuiAxis_X, ctx), size_y.eval_px(ImGuiAxis_Y, ctx) };
    if (!size.x)
        size.x = 30;
    if (!size.y)
        size.y = 30;
    float rh = rowHeight.eval_px(ImGuiAxis_Y, ctx);
    int fl = flags;
    if (stx::count(ctx.selected, this)) //force columns at design time
        fl |= ImGuiTableFlags_BordersInner;
    std::string name = "table" + std::to_string((uint64_t)this);
    if (ImGui::BeginTable(name.c_str(), n, fl, size))
    {
        //need to override drawList because when table is in a Child mode its drawList will be drawn on top
        drawList = ImGui::GetWindowDrawList();

        for (const auto& cd : columnData) {
            float width = cd.width;
            if (cd.sizingPolicy & ImGuiTableColumnFlags_WidthFixed)
                width *= ImRad::GetUserData().dpiScale;
            ImGui::TableSetupColumn(cd.label.display_string().c_str(), cd.sizingPolicy | cd.flags, width);
            /*if (!cd.visible.empty())
                ImGui::TableSetColumnEnabled(i, cd.visible.eval(ctx));*/
        }
        if (header)
        {
            if (!style_headerFontName.empty() || !style_headerFontSize.empty())
                ImGui::PushFont(style_headerFontName.eval(ctx), style_headerFontSize.eval(ctx));

            ImGui::TableHeadersRow();

            if (!style_headerFontName.empty() || !style_headerFontSize.empty())
                ImGui::PopFont();
        }

        if (child_iterator(children, false))
        {
            ImGui::TableNextRow(0, rh);
            ImGui::TableSetColumnIndex(0);

            for (const auto& child : child_iterator(children, false))
            {
                child->Draw(ctx);
            }
        }

        int n = itemCount.limit.value();
        for (int r = ImGui::TableGetRowIndex() + 1; r < header + n; ++r)
            ImGui::TableNextRow(0, rh);

        if (child_iterator(children, true))
        {
            auto cpos = ImRad::GetCursorData();
            ImGui::PushClipRect(ImGui::GetCurrentTable()->InnerRect.Min, ImGui::GetCurrentTable()->InnerClipRect.Max, false);
            ImRad::SetWindowSkipItems(false);
            for (const auto& child : child_iterator(children, true))
            {
                child->Draw(ctx);
            }
            ImGui::PopClipRect();
            ImRad::SetCursorData(cpos);
        }

        ImGui::EndTable();
    }

    if (!style_childBg.empty())
        ImGui::PopStyleColor();
    if (!style_headerBg.empty())
        ImGui::PopStyleColor();
    if (!style_rowBg.empty())
        ImGui::PopStyleColor();
    if (!style_rowBgAlt.empty())
        ImGui::PopStyleColor();
    if (!style_borderLight.empty())
        ImGui::PopStyleColor();
    if (!style_borderStrong.empty())
        ImGui::PopStyleColor();
    if (style_cellPadding.has_value())
        ImGui::PopStyleVar();
    if (style_rounding.has_value())
        ImGui::PopStyleVar();
    if (scrollWhenDragging)
        ImRad::PopInvisibleScrollbar();

    return drawList;
}

std::vector<UINode::Prop>
Table::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Appearance, {
        { "headerBg", &style_headerBg },
        { "rowBg", &style_rowBg },
        { "rowBgAlt", &style_rowBgAlt },
        { "childBg", &style_childBg },
        { "borderLight", &style_borderLight },
        { "borderStrong", &style_borderStrong },
        { "cellPadding", &style_cellPadding },
        { "rounding", &style_rounding },
        { "rowHeight##table", &rowHeight },
        { "font.summary", nullptr },
        { "font.name", &style_fontName },
        { "font.size", &style_fontSize },
        { "hfont.summary", nullptr },
        { "hfont.name", &style_headerFontName },
        { "hfont.size", &style_headerFontSize },
        });
    InsertProps(props, PropCat::Behavior, {
        { "flags##table", &flags },
        { "multiSelFlags", &msflags },
        { "columns##table", nullptr },
        { "rowCount.limit##table", &itemCount.limit },
        { "rowCount.reversed##table", &itemCount.reversed },
        { "rowFilter##table", &rowFilter },
        { "header##table", &header },
        { "scrollFreeze.frz##table", nullptr },
        { "scrollFreeze.x##table", &scrollFreeze_x },
        { "scrollFreeze.y##table", &scrollFreeze_y },
        { "scrollWhenDragging.value", &scrollWhenDragging },
        { "scrollWhenDragging.refresh", &scrollRefreshButton },
        });
    InsertProps(props, PropCat::Bindings, {
        { "rowIndex##1", &itemCount.index },
        { "multiSelection##1", &mssel },
        });
    return props;
}

bool Table::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    int fl;
    if (cat == PropCat::Appearance) {
        switch (i) {
        case 0:
            ImGui::Text("headerBg");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_headerBg, ImGuiCol_TableHeaderBg, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("headerBg", &style_headerBg, ctx);
            break;
        case 1:
            ImGui::Text("rowBg");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_rowBg, ImGuiCol_TableRowBg, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("rowBg", &style_rowBg, ctx);
            break;
        case 2:
            ImGui::Text("rowBgAlt");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_rowBgAlt, ImGuiCol_TableRowBgAlt, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("rowBgAlt", &style_rowBgAlt, ctx);
            break;
        case 3:
            ImGui::Text("childBg");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_childBg, ImGuiCol_ChildBg, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("childBg", &style_childBg, ctx);
            break;
        case 4:
            ImGui::Text("borderLight");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_borderLight, ImGuiCol_TableBorderLight, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("borderLight", &style_borderLight, ctx);
            break;
        case 5:
            ImGui::Text("borderStrong");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_borderStrong, ImGuiCol_TableBorderStrong, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("borderStrong", &style_borderStrong, ctx);
            break;
        case 6:
            ImGui::Text("cellPadding");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_cellPadding, ctx);
            break;
        case 7:
            ImGui::Text("rounding");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_rounding, ctx);
            break;
        case 8:
            ImGui::Text("rowHeight");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = rowHeight != Defaults().rowHeight ? InputBindable_Modified : 0;
            changed = InputBindable(&rowHeight, fl, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("rowHeight", &rowHeight, ctx);
            break;
        case 9:
            ImGui::Text("font");
            ImGui::TableNextColumn();
            TextFontInfo(ctx);
            break;
        case 10:
            ImGui::Text("name");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontName, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font", &style_fontName, ctx);
            break;
        case 11:
            ImGui::Text("size");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontSize, InputBindable_ParentStr, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font_size", &style_fontSize, ctx);
            break;
        case 12:
        {
            ImGui::Text("headerFont");
            ImGui::TableNextColumn();
            bool changed = style_headerFontName != Defaults().style_headerFontName ||
                style_headerFontSize != Defaults().style_headerFontSize;
            ::TextFontInfo(style_headerFontName, style_headerFontSize, changed, ctx);
            break;
        }
        case 13:
            ImGui::Text("name");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_headerFontName, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("header_font_name", &style_headerFontName, ctx);
            break;
        case 14:
            ImGui::Text("size");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_headerFontSize, InputBindable_ParentStr, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("header_font_size", &style_headerFontSize, ctx);
            break;
        }
    }
    else if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
            changed = InputDirectValFlags("flags", &flags, Defaults().flags, ctx);
            break;
        case 1:
            ImGui::BeginDisabled(mssel.empty());
            changed = InputDirectValFlags("multiSelFlags", &msflags, Defaults().msflags, ctx);
            ImGui::EndDisabled();
            break;
        case 2:
        {
            ImGui::Text("columns");
            ImGui::TableNextColumn();
            ImGui::PushFont(ctx.pgbFont);
            std::string label = "[" + std::to_string(columnData.size()) + "]";
            /*ImGui::Text(label.c_str());
            ImGui::PopFont();
            ImGui::SameLine(0, 0);
            ImGui::Dummy(ImGui::CalcItemSize({ -2 * ImGui::GetFrameHeight(), ImGui::GetFrameHeight() }, 0, 0));
            ImGui::SameLine(0, 0);*/
            if (ImRad::Selectable((label + "##columns").c_str(), false, 0, { -ImGui::GetFrameHeight(), 0 }))
            {
                changed = true;
                tableCols.ctx = &ctx;
                tableCols.columns = columnData;
                tableCols.OpenPopup([this](ImRad::ModalResult mr) {
                    columnData = tableCols.columns;
                    });
            }
            ImGui::PopFont();
            break;
        }
        case 3:
            ImGui::Text("rowCount");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDataSize(&itemCount.limit, true, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("rowCount", &itemCount.limit, ctx);
            break;
        case 4:
            ImGui::Text("reversed");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = itemCount.reversed != Defaults().itemCount.reversed ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&itemCount.reversed, fl, ctx);
            break;
        case 5:
            ImGui::BeginDisabled(itemCount.empty());
            ImGui::Text("rowFilter");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = rowFilter != Defaults().rowFilter ? InputBindable_Modified : 0;
            changed = InputBindable(&rowFilter, fl, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("rowFilter", &rowFilter, ctx);
            ImGui::EndDisabled();
            break;
        case 6:
            ImGui::Text("showHeader");
            ImGui::TableNextColumn();
            fl = header != Defaults().header ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&header, fl, ctx);
            break;
        case 7:
        {
            ImGui::Text("scrollFreeze");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            std::string tmp = std::to_string(scrollFreeze_x) + ", " +
                std::to_string(scrollFreeze_y);
            fl = scrollFreeze_x != Defaults().scrollFreeze_x || scrollFreeze_y != Defaults().scrollFreeze_y;
            ImGui::PushFont(fl ? ctx.pgbFont : ctx.pgFont);
            ImGui::TextUnformatted(tmp.c_str());
            ImGui::PopFont();
            break;
        }
        case 8:
            ImGui::Text("columns");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = scrollFreeze_x ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&scrollFreeze_x, fl, ctx);
            break;
        case 9:
            ImGui::Text("rows");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = scrollFreeze_y ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&scrollFreeze_y, fl, ctx);
            break;
        case 10:
            ImGui::Text("scrollWhenDragging");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = scrollWhenDragging != Defaults().scrollWhenDragging ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&scrollWhenDragging, fl, ctx);
            break;
        case 11:
            ImGui::Text("refreshButton");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = scrollRefreshButton != Defaults().scrollRefreshButton ? InputDirectVal_Modified : 0;
            changed = InputDirectValEnum(&scrollRefreshButton, fl, ctx);
            break;
        }
    }
    else if (cat == PropCat::Bindings) {
        switch (i) {
        case 0:
            ImGui::BeginDisabled(itemCount.empty());
            ImGui::Text("rowIndex");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputFieldRef(&itemCount.index, true, ctx);
            ImGui::EndDisabled();
            break;
        case 1:
            ImGui::Text("multiSelection");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputFieldRef(&mssel, true, ctx);
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

std::vector<UINode::Prop>
Table::Events()
{
    auto props = Widget::Events();
    InsertProps(props, PropCat::ItemEx, {
        { "table.setup", &onSetup },
        { "table.beginRow", &onBeginRow },
        { "table.endRow", &onEndRow },
        { "table.refreshButton", &onRefreshButton }
        });
    return props;
}

bool Table::EventUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    if (cat == PropCat::ItemEx) {
        switch (i) {
        case 0:
            ImGui::Text("Setup");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-1);
            changed = InputEvent(GetTypeName() + "_Setup", &onSetup, 0, ctx);
            break;
        case 1:
            ImGui::BeginDisabled(itemCount.empty());
            ImGui::Text("BeginRow");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-1);
            changed = InputEvent(GetTypeName() + "_BeginRow", &onBeginRow, 0, ctx);
            ImGui::EndDisabled();
            break;
        case 2:
            ImGui::BeginDisabled(itemCount.empty());
            ImGui::Text("EndRow");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-1);
            changed = InputEvent(GetTypeName() + "_EndRow", &onEndRow, 0, ctx);
            ImGui::EndDisabled();
            break;
        case 3:
            ImGui::BeginDisabled(!scrollWhenDragging || !scrollRefreshButton);
            ImGui::Text("RefreshButton");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-1);
            changed = InputEvent(GetTypeName() + "_RefreshButton", &onRefreshButton, 0, ctx);
            ImGui::EndDisabled();
            break;
        }
    }
    else {
        return Widget::EventUI(cat, i, ctx);
    }
    return changed;
}

void Table::DoExport(std::ostream& os, UIContext& ctx)
{
    if (style_cellPadding.has_value())
    {
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, "
            << style_cellPadding.to_arg(ctx.unit) << ");\n";
    }
    if (style_rounding.has_value())
    {
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, "
            << style_rounding.to_arg(ctx.unit) << ");\n";
    }
    if (!style_headerBg.empty())
    {
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_TableHeaderBg, "
            << style_headerBg.to_arg() << ");\n";
    }
    if (!style_rowBg.empty())
    {
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_TableRowBg, "
            << style_rowBg.to_arg() << ");\n";
    }
    if (!style_rowBgAlt.empty())
    {
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_TableRowBgAlt, "
            << style_rowBgAlt.to_arg() << ");\n";
    }
    if (!style_childBg.empty())
    {
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_ChildBg, "
            << style_childBg.to_arg() << ");\n";
    }
    if (!style_borderLight.empty())
    {
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_TableBorderLight, "
            << style_borderLight.to_arg() << ");\n";
    }
    if (!style_borderStrong.empty())
    {
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_TableBorderStrong, "
            << style_borderStrong.to_arg() << ");\n";
    }
    if (scrollWhenDragging)
    {
        os << ctx.ind << "ImRad::PushInvisibleScrollbar();\n";
    }

    os << ctx.ind << "if (ImGui::BeginTable("
        << "\"table" << ctx.varCounter << "\", "
        << columnData.size() << ", "
        << flags.to_arg() << ", "
        << "{ " << size_x.to_arg(ctx.unit, ctx.stretchSizeExpr[0]) << ", " << size_y.to_arg(ctx.unit, ctx.stretchSizeExpr[1]) << " }"
        << "))\n"
        << ctx.ind << "{\n";
    ctx.ind_up();

    int hasNoPolicy = 0;
    for (const auto& cd : columnData)
    {
        std::string fl;
        if (!cd.sizingPolicy)
            ++hasNoPolicy;
        else
            fl += cd.sizingPolicy.to_arg() + " | ";
        if (cd.flags)
            fl += cd.flags.to_arg() + " | ";
        if (!cd.visible.empty())
            fl += "(" + cd.visible.to_arg() + " ? 0 : ImGuiTableColumnFlags_Disabled) | ";
        if (fl != "")
            fl.resize(fl.size() - 3);
        else
            fl = "0";

        os << ctx.ind << "ImGui::TableSetupColumn(" << cd.label.to_arg() << ", "
            << fl << ", ";
        if (cd.sizingPolicy == ImGuiTableColumnFlags_WidthFixed) {
            direct_val<dimension_t> dim(cd.width);
            os << dim.to_arg(ctx.unit);
        }
        else
            os << cd.width;
        os << ");\n";
    }
    /* used by ui_configuration_dlg - not relevant anymore
    if (hasNoPolicy && hasNoPolicy != columnData.size())
        PushError(ctx, "either specify sizingPolicy for all columns or none");
    */

    os << ctx.ind << "ImGui::TableSetupScrollFreeze(" << scrollFreeze_x.to_arg() << ", "
        << scrollFreeze_y.to_arg() << ");\n";

    if (!onSetup.empty())
        os << ctx.ind << onSetup.to_arg() << "();\n";

    if (header)
    {
        if (!style_headerFontName.empty() || !style_headerFontSize.empty())
            os << ctx.ind << "ImGui::PushFont(" << style_headerFontName.to_arg()
            << ", " << style_headerFontSize.to_arg() << ");\n";

        //keyboard navigation through column names is annoying
        os << ctx.ind << "ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);\n";
        os << ctx.ind << "ImGui::TableHeadersRow();\n";
        os << ctx.ind << "ImGui::PopItemFlag();\n";

        if (!style_headerFontName.empty() || !style_headerFontSize.empty())
            os << ctx.ind << "ImGui::PopFont();\n";
    }

    if (child_iterator(children, false))
    {
        if (!itemCount.empty())
        {
            std::string contVar = itemCount.container_expr();
            std::string idxVar = itemCount.index_name_or(ctx.codeGen->FOR_VAR_NAME);

            if (!mssel.empty())
            {
                ctx.varSelection = mssel.to_arg();
                os << ctx.ind << mssel.to_arg() << ".ApplyRequests(ImGui::BeginMultiSelect(";
                os << msflags.to_arg() << ", " << mssel.to_arg() << ".Size, "
                    << "(int)" << itemCount.limit.to_arg() << "));\n";
            }

            os << "\n" << ctx.ind << itemCount.to_arg(ctx.codeGen->FOR_VAR_NAME) << "\n" << ctx.ind << "{\n";
            ctx.ind_up();

            if (contVar != "")
            {
                os << ctx.ind << "auto& " << ctx.codeGen->CUR_ITEM_VAR_NAME << " = "
                    << contVar << "[" << idxVar << "];\n";
            }
            if (!rowFilter.empty())
            {
                os << ctx.ind << "if (!(" << rowFilter.to_arg() << "))\n";
                ctx.ind_up();
                os << ctx.ind << "continue;\n";
                ctx.ind_down();
            }

            os << ctx.ind << "ImGui::PushID(" << idxVar << ");\n";
        }

        os << ctx.ind << "ImGui::TableNextRow(0, ";
        if (!rowHeight.empty())
            os << rowHeight.to_arg(ctx.unit);
        else
            os << "0";
        os << ");\n";
        os << ctx.ind << "ImGui::TableSetColumnIndex(0);\n";

        if (!onBeginRow.empty() && !itemCount.empty())
            os << ctx.ind << onBeginRow.to_arg() << "(); //beginRow\n";

        os << ctx.ind << "/// @separator\n\n";

        for (auto& child : child_iterator(children, false))
            child->Export(os, ctx);

        os << ctx.ind << "/// @separator\n";

        if (!onEndRow.empty() && !itemCount.empty())
            os << ctx.ind << onEndRow.to_arg() << "(); //endRow\n";

        if (!itemCount.empty())
        {
            os << ctx.ind << "ImGui::PopID();\n";
            ctx.ind_down();
            os << ctx.ind << "}\n";

            if (!mssel.empty())
                os << ctx.ind << mssel.to_arg() << ".ApplyRequests(ImGui::EndMultiSelect());\n";
        }
    }

    if (child_iterator(children, true))
    {
        //draw overlay children at the end so they are visible,
        //inside table's child because ItemOverlap works only between items in same window
        os << "\n";
        os << ctx.ind << "auto tmpCursor" << ctx.varCounter << " = ImRad::GetCursorData();\n";
        os << ctx.ind << "ImGui::PushClipRect(ImRad::GetParentInnerRect().Min, ImRad::GetParentInnerRect().Max, false);\n";
        //SkipItems is normally reset by TableSetColumnIndex but in case there are no rows...
        os << ctx.ind << "ImRad::SetWindowSkipItems(false);\n";
        os << ctx.ind << "/// @separator\n\n";

        for (auto& child : child_iterator(children, true))
            child->Export(os, ctx);

        os << ctx.ind << "/// @separator\n";
        os << ctx.ind << "ImGui::PopClipRect();\n";
        os << ctx.ind << "ImRad::SetCursorData(tmpCursor" << ctx.varCounter << ");\n";
    }

    if (scrollWhenDragging)
    {
        //last when all items are processed/drawn
        os << ctx.ind;
        if (scrollRefreshButton != ImGuiDir_None)
            os << "if (";

        os << "ImRad::ScrollWhenDragging(true, " << scrollRefreshButton.to_arg() << ")";

        if (scrollRefreshButton != ImGuiDir_None) {
            if (onRefreshButton.empty())
                PushError(ctx, "OnRefreshButton is unassigned");
            os << " == 3)\n";
            ctx.ind_up();
            os << ctx.ind << onRefreshButton.to_arg() << ";\n";
            ctx.ind_down();
        }
        else
            os << ";\n";
    }

    os << ctx.ind << "ImGui::EndTable();\n";
    ctx.ind_down();
    os << ctx.ind << "}\n";

    if (!style_rowBg.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_rowBgAlt.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_childBg.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_headerBg.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_borderLight.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_borderStrong.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (style_cellPadding.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";
    if (style_rounding.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";
    if (scrollWhenDragging)
        os << ctx.ind << "ImRad::PopInvisibleScrollbar();\n";

    ++ctx.varCounter;
}

void Table::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushStyleVar")
    {
        if (sit->params.size() && sit->params[0] == "ImGuiStyleVar_CellPadding")
            style_cellPadding.set_from_arg(sit->params[1]);
        else if (sit->params.size() == 2 && sit->params[0] == "ImGuiStyleVar_ChildRounding")
            style_rounding.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushStyleColor")
    {
        if (sit->params.size() && sit->params[0] == "ImGuiCol_TableHeaderBg")
            style_headerBg.set_from_arg(sit->params[1]);
        if (sit->params.size() && sit->params[0] == "ImGuiCol_TableRowBg")
            style_rowBg.set_from_arg(sit->params[1]);
        if (sit->params.size() && sit->params[0] == "ImGuiCol_TableRowBgAlt")
            style_rowBgAlt.set_from_arg(sit->params[1]);
        if (sit->params.size() && sit->params[0] == "ImGuiCol_ChildBg")
            style_childBg.set_from_arg(sit->params[1]);
        if (sit->params.size() && sit->params[0] == "ImGuiCol_TableBorderLight")
            style_borderLight.set_from_arg(sit->params[1]);
        if (sit->params.size() && sit->params[0] == "ImGuiCol_TableBorderStrong")
            style_borderStrong.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::IfCallBlock && sit->callee == "ImGui::BeginTable")
    {
        header = false;
        columnData.clear();
        ctx.importLevel = sit->level;

        /*if (sit->params.size() >= 2) {
            std::istringstream is(sit->params[1]);
            size_t n = 3;
            is >> n;
        }*/

        if (sit->params.size() >= 3) {
            if (!flags.set_from_arg(sit->params[2]))
                PushError(ctx, "unrecognized flag in \"" + sit->params[2] + "\"", sit.get_line());
        }

        if (sit->params.size() >= 4) {
            auto size = cpp::parse_size(sit->params[3]);
            size_x.set_from_arg(size.first);
            size_y.set_from_arg(size.second);
        }
    }
    else if ((sit->kind == cpp::CallExpr || sit->kind == cpp::IfCallThenCall) &&
        sit->callee == "ImRad::ScrollWhenDragging")
    {
        scrollWhenDragging = true;

        if (sit->params.size() >= 2)
            scrollRefreshButton.set_from_arg(sit->params[1]);
        if (sit->kind == cpp::IfCallThenCall)
            onRefreshButton.set_from_arg(sit->callee2);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::TableSetupColumn")
    {
        ColumnData cd;
        cd.label.set_from_arg(sit->params[0]);

        if (sit->params.size() >= 2) {
            cd.sizingPolicy.set_from_arg(sit->params[1]);
            cd.flags.set_from_arg(sit->params[1]);

            size_t i = sit->params[1].find("(");
            if (i != std::string::npos) {
                size_t j = sit->params[1].find("? 0 :", i);
                std::string expr = sit->params[1].substr(i + 1, j - i - 1);
                cd.visible.set_from_arg(Trim(expr));
            }
        }

        if (sit->params.size() >= 3) {
            if (cd.sizingPolicy == ImGuiTableColumnFlags_WidthFixed) {
                direct_val<dimension_t> dim = 0;
                dim.set_from_arg(sit->params[2]);
                cd.width = (float)dim;
            }
            else {
                cd.width.set_from_arg(sit->params[2]);
            }
        }

        columnData.push_back(std::move(cd));
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::TableSetupScrollFreeze")
    {
        if (sit->params.size() >= 1)
            scrollFreeze_x.set_from_arg(sit->params[0]);
        if (sit->params.size() >= 2)
            scrollFreeze_y.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee.find(".ApplyRequests") != std::string::npos &&
        sit->params.size() >= 1)
    {
        std::istringstream is(sit->params[0]);
        cpp::token_iterator tok(is);
        cpp::stmt_iterator cit(tok);
        if (cit->kind == cpp::CallExpr && cit->callee == "ImGui::BeginMultiSelect")
        {
            if (cit->params.size() >= 1)
                msflags.set_from_arg(cit->params[0]);
            if (cit->params.size() >= 2) {
                std::string sel = cit->params[1];
                if (sel.size() > 5 && !sel.compare(sel.size() - 5, 5, ".Size"))
                    mssel.set_from_arg(sel.substr(0, sel.size() - 5));
            }
        }
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushFont")
    {
        if (sit->params.size())
            style_headerFontName.set_from_arg(sit->params[0]);
        if (sit->params.size() >= 2)
            style_headerFontSize.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::TableHeadersRow")
    {
        header = true;
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::TableNextRow")
    {
        if (sit->params.size() >= 2)
            rowHeight.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::ForBlock)
    {
        itemCount.set_from_arg(sit->line);
    }
    else if (sit->kind == cpp::CallExpr &&
        ctx.importLevel >= 0 && sit->level == ctx.importLevel + 1 &&
        sit->callee.compare(0, 7, "ImGui::") &&
        sit->callee.compare(0, 7, "ImRad::"))
    {
        onSetup.set_from_arg(sit->callee);
    }
    else if (sit->kind == cpp::CallExpr &&
        ctx.importLevel >= 0 && sit->level == ctx.importLevel + 2 &&
        sit->callee.compare(0, 7, "ImGui::") &&
        sit->callee.compare(0, 7, "ImRad::"))
    {
        if (!onBeginRow.empty() || children.size()) //todo
            onEndRow.set_from_arg(sit->callee);
        else
            onBeginRow.set_from_arg(sit->callee);
    }
    else if (sit->kind == cpp::IfStmt &&
        ctx.importLevel >= 0 && sit->level == ctx.importLevel + 2 &&
        !sit->cond.compare(0, 2, "!(") && sit->cond.back() == ')')
    {
        rowFilter.set_from_arg(sit->cond.substr(2, sit->cond.size() - 3));
    }
}

bool Table::IsTranslated()
{
    if (header) {
        for (const auto& cd : columnData)
            if (!cd.label.has_tr() && !cd.label.has_single_variable())
                return false;
    };
    return true;
}

//---------------------------------------------------------

Child::Child(UIContext& ctx)
{
    //zero size will be rendered wrongly?
    //it seems 0 is equivalent to -1 but only if children exist which is confusing
    size_x = size_y = DEFAULT_MIN_WIDTH;

    flags.add$(ImGuiChildFlags_Borders);
    flags.add$(ImGuiChildFlags_AlwaysUseWindowPadding);
    flags.add$(ImGuiChildFlags_AlwaysAutoResize);
    flags.add$(ImGuiChildFlags_AutoResizeX);
    flags.add$(ImGuiChildFlags_AutoResizeY);
    flags.add$(ImGuiChildFlags_FrameStyle);
    flags.add$(ImGuiChildFlags_NavFlattened);
    flags.add$(ImGuiChildFlags_ResizeX);
    flags.add$(ImGuiChildFlags_ResizeY);

    wflags.add$(ImGuiWindowFlags_AlwaysHorizontalScrollbar);
    wflags.add$(ImGuiWindowFlags_AlwaysVerticalScrollbar);
    wflags.add$(ImGuiWindowFlags_NoBackground);
    wflags.add$(ImGuiWindowFlags_NoNavFocus);
    wflags.add$(ImGuiWindowFlags_NoNavInputs);
    wflags.add$(ImGuiWindowFlags_NoSavedSettings);
    wflags.add$(ImGuiWindowFlags_NoScrollbar);
}

std::unique_ptr<Widget> Child::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<Child>(*this);
    //itemCount is shared
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

int Child::Behavior()
{
    int fl = Widget::Behavior() | SnapInterior | SizerOwner;
    if (!(flags & ImGuiWindowFlags_AlwaysAutoResize) || !(flags & ImGuiChildFlags_AutoResizeX))
        fl |= HasSizeX;
    if (!(flags & ImGuiWindowFlags_AlwaysAutoResize) || !(flags & ImGuiChildFlags_AutoResizeY))
        fl |= HasSizeY;
    return fl;
}

ImDrawList* Child::DoDraw(UIContext& ctx)
{
    if (flags & ImGuiWindowFlags_AlwaysAutoResize)
    {
        ctx.isAutoSize = true;
        HashCombineData(ctx.layoutHash, true);
    }

    if (style_padding.has_value())
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, style_padding.eval_px(ctx));
    if (style_rounding.has_value())
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, style_rounding.eval_px(ctx));
    if (style_borderSize.has_value())
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, style_borderSize.eval_px(ctx));
    if (!style_bg.empty())
        ImGui::PushStyleColor(ImGuiCol_ChildBg, style_bg.eval(ImGuiCol_ChildBg, ctx));

    ImVec2 sz;
    sz.x = size_x.eval_px(ImGuiAxis_X, ctx);
    sz.y = size_y.eval_px(ImGuiAxis_Y, ctx);
    if (!sz.x && children.empty())
        sz.x = 30;
    if (!sz.y && children.empty())
        sz.y = 30;

    ImRad::IgnoreWindowPaddingData paddingData;
    if (!style_outerPadding)
        ImRad::PushIgnoreWindowPadding(&sz, &paddingData);

    //after calling BeginChild, win->ContentSize and scrollbars are updated and drawn
    //only way how to disable scrollbars when using !style_outer_padding is to use
    //ImGuiWindowFlags_NoScrollbar

    int wfl = wflags | ImGuiWindowFlags_NoSavedSettings;
    ImGui::SetNextWindowScroll({ 0, 0 }); //click on a child of child causes scrolling which doesn't go back
    if (ImGui::BeginChild("", sz, flags, wfl))
    {
        if (style_spacing.has_value())
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, style_spacing);

        if (columnCount.has_value() && columnCount.value() >= 2)
            ImGui::Columns(columnCount.value(), "columns", columnBorder);

        for (const auto& child : child_iterator(children, false))
        {
            child->Draw(ctx);
        }

        auto cpos = ImRad::GetCursorData();
        ImGui::PushClipRect(ImGui::GetCurrentWindow()->InnerRect.Min, ImGui::GetCurrentWindow()->InnerRect.Max, false); //cancels column clip

    //todo: set ContentRegionRect so CalcItemSize(-1) aligns to InnerRect
        for (const auto& child : child_iterator(children, true))
        {
            child->Draw(ctx);
        }
        ImGui::PopClipRect();
        ImRad::SetCursorData(cpos);

        if (style_spacing.has_value())
            ImGui::PopStyleVar();
    }
    ImGui::EndChild();

    if (!style_outerPadding)
        ImRad::PopIgnoreWindowPadding(paddingData);

    if (!style_bg.empty())
        ImGui::PopStyleColor();
    if (style_rounding.has_value())
        ImGui::PopStyleVar();
    if (style_padding.has_value())
        ImGui::PopStyleVar();
    if (style_borderSize.has_value())
        ImGui::PopStyleVar();

    return ImGui::GetWindowDrawList();
}

void Child::CalcSizeEx(ImVec2 p1, UIContext& ctx)
{
    cached_pos = ImGui::GetItemRectMin();
    cached_size = ImGui::GetItemRectSize();
}

void Child::DoExport(std::ostream& os, UIContext& ctx)
{
    std::string datavar, szvar;
    if (!style_outerPadding)
    {
        datavar = "tmpPadding" + std::to_string(ctx.varCounter);
        szvar = "tmpSize" + std::to_string(ctx.varCounter);
        os << ctx.ind << "ImVec2 " << szvar << "{ "
            << size_x.to_arg(ctx.unit, ctx.stretchSizeExpr[0]) << ", "
            << size_y.to_arg(ctx.unit, ctx.stretchSizeExpr[1]) << " };\n";
        os << ctx.ind << "ImRad::IgnoreWindowPaddingData " << datavar << ";\n";
        os << ctx.ind << "ImRad::PushIgnoreWindowPadding(&" << szvar << ", &" << datavar << ");\n";
    }

    if (style_padding.has_value())
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, " << style_padding.to_arg(ctx.unit) << ");\n";
    if (style_rounding.has_value())
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, " << style_rounding.to_arg(ctx.unit) << ");\n";
    if (style_borderSize.has_value())
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, " << style_borderSize.to_arg(ctx.unit) << ");\n";
    if (!style_bg.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_ChildBg, " << style_bg.to_arg() << ");\n";

    os << ctx.ind << "if (ImGui::BeginChild(\"child" << ctx.varCounter << "\", ";
    if (szvar != "")
        os << szvar << ", ";
    else {
        os << "{ " << size_x.to_arg(ctx.unit, ctx.stretchSizeExpr[0]) << ", "
            << size_y.to_arg(ctx.unit, ctx.stretchSizeExpr[1]) << " }, ";
    }
    os << flags.to_arg() << ", " << wflags.to_arg() << "))\n";
    os << ctx.ind << "{\n";
    ctx.ind_up();

    if (style_spacing.has_value())
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, " << style_spacing.to_arg(ctx.unit) << ");\n";

    bool hasColumns = !columnCount.has_value() || columnCount.value() >= 2;
    if (hasColumns)
    {
        os << ctx.ind << "ImGui::Columns(" << columnCount.to_arg() << ", \"\", "
            << columnBorder.to_arg() << ");\n";
        //for (size_t i = 0; i < columnsWidths.size(); ++i)
            //os << ctx.ind << "ImGui::SetColumnWidth(" << i << ", " << columnsWidths[i].c_str() << ");\n";
    }

    if (!itemCount.empty())
    {
        if (!mssel.empty())
        {
            ctx.varSelection = mssel.to_arg();
            os << ctx.ind << mssel.to_arg() << ".ApplyRequests(ImGui::BeginMultiSelect(";
            os << msflags.to_arg() << ", " << mssel.to_arg() << ".Size, "
                << "(int)" << itemCount.limit.to_arg() << "));\n";
        }

        os << ctx.ind << itemCount.to_arg(ctx.codeGen->FOR_VAR_NAME) << "\n" << ctx.ind << "{\n";
        ctx.ind_up();

        std::string contVar = itemCount.container_expr();
        std::string idxVar = itemCount.index_name_or(ctx.codeGen->FOR_VAR_NAME);
        if (contVar != "")
        {
            os << ctx.ind << "auto& " << ctx.codeGen->CUR_ITEM_VAR_NAME << " = "
                << contVar << "[" << idxVar << "];\n";
        }

        os << ctx.ind << "ImGui::PushID(" << idxVar << ");\n";
    }

    os << ctx.ind << "/// @separator\n\n";

    for (auto& child : child_iterator(children, false))
        child->Export(os, ctx);

    os << ctx.ind << "/// @separator\n";

    if (!itemCount.empty())
    {
        os << ctx.ind << "ImGui::PopID();\n";
        if (hasColumns)
            os << ctx.ind << "ImGui::NextColumn();\n";
        ctx.ind_down();
        os << ctx.ind << "}\n";
        if (!mssel.empty())
            os << ctx.ind << mssel.to_arg() << ".ApplyRequests(ImGui::EndMultiSelect());\n";
    }

    if (style_spacing.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";

    if (child_iterator(children, true))
    {
        os << ctx.ind << "auto cpos" << ctx.varCounter << " = ImRad::GetCursorData();\n";
        os << ctx.ind << "ImGui::PushClipRect(ImRad::GetParentInnerRect().Min, ImRad::GetParentInnerRect().Max, false);\n";
        os << ctx.ind << "/// @separator\n";

        for (auto& child : child_iterator(children, true))
            child->Export(os, ctx);

        os << ctx.ind << "/// @separator\n";
        os << ctx.ind << "ImGui::PopClipRect();\n";
        os << ctx.ind << "ImRad::SetCursorData(cpos" << ctx.varCounter << ");\n";
    }

    if (scrollWhenDragging)
    {
        //last when all items are processed/drawn
        os << ctx.ind << "ImRad::ScrollWhenDragging(false);\n";
    }

    ctx.ind_down();
    os << ctx.ind << "}\n";
    os << ctx.ind << "ImGui::EndChild();\n"; // outside of the block

    if (!style_bg.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (style_rounding.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";
    if (style_padding.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";
    if (style_borderSize.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";

    if (!style_outerPadding)
        os << ctx.ind << "ImRad::PopIgnoreWindowPadding(" << datavar << ");\n";

    ++ctx.varCounter;
}

void Child::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushStyleColor")
    {
        if (sit->params.size() == 2 && sit->params[0] == "ImGuiCol_ChildBg")
            style_bg.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushStyleVar")
    {
        if (sit->params.size() == 2 && sit->params[0] == "ImGuiStyleVar_WindowPadding")
            style_padding.set_from_arg(sit->params[1]);
        else if (sit->params.size() == 2 && sit->params[0] == "ImGuiStyleVar_ItemSpacing")
            style_spacing.set_from_arg(sit->params[1]);
        else if (sit->params.size() == 2 && sit->params[0] == "ImGuiStyleVar_ChildRounding")
            style_rounding.set_from_arg(sit->params[1]);
        else if (sit->params.size() == 2 && sit->params[0] == "ImGuiStyleVar_ChildBorderSize")
            style_borderSize.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::Other &&
        !sit->line.compare(0, 6, "ImVec2"))
        //(!sit->line.compare(0, 10, "ImVec2 _sz") || !sit->line.compare(0, 9, "ImVec2 sz"))) //sz for compatibility
    {
        style_outerPadding = false;
        size_t i = sit->line.find('{');
        if (i != std::string::npos) {
            auto size = cpp::parse_size(sit->line.substr(i));
            size_x.set_from_arg(size.first);
            size_y.set_from_arg(size.second);
        }
    }
    else if ((sit->kind == cpp::CallExpr || sit->kind == cpp::IfCallBlock) &&
        sit->callee == "ImGui::BeginChild")
    {
        if (sit->params.size() >= 2) {
            auto size = cpp::parse_size(sit->params[1]);
            if (size.first != "" && size.second != "") { // empty if pushIgnoreWindowPadding
                size_x.set_from_arg(size.first);
                size_y.set_from_arg(size.second);
            }
        }

        if (sit->params.size() >= 3) {
            if (!flags.set_from_arg(sit->params[2]))
                PushError(ctx, "unrecognized flag in \"" + sit->params[2] + "\"", sit.get_line());
        }
        if (sit->params.size() >= 4) {
            if (!wflags.set_from_arg(sit->params[3]))
                PushError(ctx, "unrecognized flag in \"" + sit->params[3] + "\"", sit.get_line());
        }
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::Columns")
    {
        if (sit->params.size())
            *columnCount.access() = sit->params[0];

        if (sit->params.size() >= 3)
            columnBorder = sit->params[2] == "true";
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImRad::ScrollWhenDragging")
    {
        scrollWhenDragging = true;
    }
    else if (sit->kind == cpp::CallExpr && sit->callee.find(".ApplyRequests") != std::string::npos &&
        sit->params.size() >= 1)
    {
        std::istringstream is(sit->params[0]);
        cpp::token_iterator tok(is);
        cpp::stmt_iterator cit(tok);
        if (cit->kind == cpp::CallExpr && cit->callee == "ImGui::BeginMultiSelect")
        {
            if (cit->params.size() >= 1)
                msflags.set_from_arg(cit->params[0]);
            if (cit->params.size() >= 2) {
                std::string sel = cit->params[1];
                if (sel.size() > 5 && !sel.compare(sel.size() - 5, 5, ".Size"))
                    mssel.set_from_arg(sel.substr(0, sel.size() - 5));
            }
        }
    }
    else if (sit->kind == cpp::ForBlock)
    {
        itemCount.set_from_arg(sit->line);
    }
}


std::vector<UINode::Prop>
Child::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Appearance, {
        { "appearance.color", &style_bg },
        { "appearance.border", &style_border },
        { "appearance.padding", &style_padding },
        { "appearance.spacing", &style_spacing },
        { "appearance.rounding", &style_rounding },
        { "appearance.borderSize", &style_borderSize },
        { "appearance.font.summary", nullptr },
        { "appearance.font.name", &style_fontName },
        { "appearance.font.size", &style_fontSize },
        { "appearance.outer_padding", &style_outerPadding },
        { "appearance.column_border##child", &columnBorder },
        });
    InsertProps(props, PropCat::Behavior, {
        { "behavior.childFlags", &flags },
        { "behavior.windowFlags", &wflags },
        { "behavior.multiSelFlags", &msflags },
        { "behavior.columnCount##child", &columnCount },
        { "behavior.itemCount##child", &itemCount.limit },
        { "behavior.scrollWhenDragging", &scrollWhenDragging },
        });
    InsertProps(props, PropCat::Bindings, {
        { "bindings.itemIndex##1", &itemCount.index },
        { "bindings.multiSelection##1", &mssel },
        });
    return props;
}

bool Child::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    int fl;
    if (cat == PropCat::Appearance) {
        switch (i) {
        case 0:
            ImGui::Text("color");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_bg, ImGuiCol_ChildBg, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("color", &style_bg, ctx);
            break;
        case 1:
            ImGui::Text("border");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_border, ImGuiCol_Border, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("border", &style_border, ctx);
            break;
        case 2:
            ImGui::Text("padding");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_padding, ctx);
            break;
        case 3:
            ImGui::Text("spacing");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_spacing, ctx);
            break;
        case 4:
            ImGui::Text("rounding");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_rounding, ctx);
            break;
        case 5:
            ImGui::Text("borderSize");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_borderSize, ctx);
            break;
        case 6:
            ImGui::Text("font");
            ImGui::TableNextColumn();
            TextFontInfo(ctx);
            break;
        case 7:
            ImGui::Text("name");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontName, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font", &style_fontName, ctx);
            break;
        case 8:
            ImGui::Text("size");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontSize, InputBindable_ParentStr, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font_size", &style_fontSize, ctx);
            break;
        case 9:
            ImGui::Text("outerPadding");
            ImGui::TableNextColumn();
            fl = style_outerPadding != Defaults().style_outerPadding ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&style_outerPadding, fl, ctx);
            break;
        case 10:
            ImGui::Text("columnBorder");
            ImGui::TableNextColumn();
            fl = columnBorder != Defaults().columnBorder ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&columnBorder, fl, ctx);
            break;
        }
    }
    else if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
        {
            int ch = InputDirectValFlags("childFlags", &flags, Defaults().flags, ctx);
            if (ch) {
                changed = true;
                //these flags are difficult to get right and there are asserts so fix it here
                if (ch == ImGuiChildFlags_AutoResizeX || ch == ImGuiChildFlags_AutoResizeY) {
                    if (!(flags & (ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY)))
                        flags &= ~ImGuiChildFlags_AlwaysAutoResize;
                }
                if (ch == ImGuiChildFlags_AlwaysAutoResize) {
                    if (flags & ImGuiChildFlags_AlwaysAutoResize) {
                        if (!(flags & (ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY)))
                            flags |= ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY;
                    }
                }
                //
                if (flags & ImGuiChildFlags_AutoResizeX)
                    size_x = 0;
                if (flags & ImGuiChildFlags_AutoResizeY)
                    size_y = 0;
            }
            break;
        }
        case 1:
            changed = InputDirectValFlags("windowFlags", &wflags, Defaults().wflags, ctx);
            break;
        case 2:
            ImGui::BeginDisabled(mssel.empty());
            changed = InputDirectValFlags("multiSelFlags", &msflags, Defaults().msflags, ctx);
            ImGui::EndDisabled();
            break;
        case 3:
            ImGui::Text("columnCount");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = columnCount != Defaults().columnCount ? InputBindable_Modified : 0;
            changed = InputBindable(&columnCount, fl, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("columnCount", &columnCount, ctx);
            break;
        case 4:
            ImGui::Text("itemCount");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDataSize(&itemCount.limit, true, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("itemCount", &itemCount.limit, ctx);
            break;
        case 5:
            ImGui::Text("scrollWhenDragging");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = scrollWhenDragging != Defaults().scrollWhenDragging ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&scrollWhenDragging, fl, ctx);
            break;
        }
    }
    else if (cat == PropCat::Bindings) {
        switch (i) {
        case 0:
            ImGui::BeginDisabled(itemCount.empty());
            ImGui::Text("itemIndex");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputFieldRef(&itemCount.index, true, ctx);
            ImGui::EndDisabled();
            break;
        case 1:
            ImGui::Text("multiSelection");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputFieldRef(&mssel, true, ctx);
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

//---------------------------------------------------------

Splitter::Splitter(UIContext& ctx)
{
    size_x = size_y = -1;

    if (ctx.createVars)
        position.set_from_arg(ctx.codeGen->CreateVar("float", "100", CppGen::Var::Impl));
}

std::unique_ptr<Widget> Splitter::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<Splitter>(*this);
    if (!position.empty() && ctx.createVars) {
        sel->position.set_from_arg(ctx.codeGen->CreateVar("float", "100", CppGen::Var::Impl));
    }
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* Splitter::DoDraw(UIContext& ctx)
{
    ImVec2 size;
    size.x = size_x.eval_px(ImGuiAxis_X, ctx);
    size.y = size_y.eval_px(ImGuiAxis_Y, ctx);

    if (!style_bg.empty())
        ImGui::PushStyleColor(ImGuiCol_ChildBg, style_bg.eval(ImGuiCol_ChildBg, ctx));
    ImGui::BeginChild("splitter", size);

    ImGuiAxis axis = ImGuiAxis_X;
    float th = 0, pos = 0;
    if (children.size() == 2) {
        axis = children[1]->sameLine ? ImGuiAxis_X : ImGuiAxis_Y;
        pos = children[0]->cached_pos[axis] + children[0]->cached_size[axis];
        th = children[1]->cached_pos[axis] - children[0]->cached_pos[axis] - children[0]->cached_size[axis];
    }

    ImGui::PushStyleColor(ImGuiCol_Separator, 0x00000000);
    ImRad::Splitter(axis == ImGuiAxis_X, th, &pos, min_size1, min_size2);
    ImGui::PopStyleColor();

    for (size_t i = 0; i < children.size(); ++i)
        children[i]->Draw(ctx);

    ImGui::EndChild();
    if (!style_bg.empty())
        ImGui::PopStyleColor();

    return ImGui::GetWindowDrawList();
}

void Splitter::DoExport(std::ostream& os, UIContext& ctx)
{
    if (children.size() != 2)
        PushError(ctx, "need exactly 2 children");
    if (position.empty())
        PushError(ctx, "position is unassigned");
    if (children.empty() || position.empty() ||
        (!stx::count(children[0]->size_x.used_variables(), position.display_string()) &&
        !stx::count(children[0]->size_y.used_variables(), position.display_string())))
        PushError(ctx, "first child doesn't reference \"" + position.display_string() + "\" in its size");

    if (!style_bg.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_ChildBg, " << style_bg.to_arg() << ");\n";

    os << ctx.ind << "ImGui::BeginChild(\"splitter" << ctx.varCounter << "\", { "
        << size_x.to_arg(ctx.unit, ctx.stretchSizeExpr[0]) << ", "
        << size_y.to_arg(ctx.unit, ctx.stretchSizeExpr[1])
        << " });\n" << ctx.ind << "{\n";
    ctx.ind_up();
    ++ctx.varCounter;

    os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_Separator, 0x00000000);\n";
    os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_SeparatorHovered, 0x00000000);\n";
    if (!style_active.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_SeparatorActive, " << style_active.to_arg() << ");\n";

    bool axisX = true;
    direct_val<dimension_t> th = ImGui::GetStyle().ItemSpacing.x;
    if (children.size() == 2) {
        axisX = children[1]->sameLine;
        th = children[1]->cached_pos[!axisX] - children[0]->cached_pos[!axisX] - children[0]->cached_size[!axisX];
    }

    os << ctx.ind << "ImRad::Splitter("
        << std::boolalpha << axisX
        << ", " << th.to_arg(ctx.unit)
        << ", &" << position.to_arg()
        << ", " << min_size1.to_arg(ctx.unit)
        << ", " << min_size2.to_arg(ctx.unit)
        << ");\n";

    os << ctx.ind << "ImGui::PopStyleColor();\n";
    os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_active.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";

    os << ctx.ind << "/// @separator\n\n";

    for (const auto& child : children)
        child->Export(os, ctx);

    os << ctx.ind << "/// @separator\n";
    os << ctx.ind << "ImGui::EndChild();\n";
    ctx.ind_down();
    os << ctx.ind << "}\n";

    if (!style_bg.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
}

void Splitter::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::BeginChild")
    {
        if (sit->params.size() >= 2) {
            auto sz = cpp::parse_size(sit->params[1]);
            size_x.set_from_arg(sz.first);
            size_y.set_from_arg(sz.second);
        }
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImRad::Splitter")
    {
        if (sit->params.size() >= 3 && !sit->params[2].compare(0, 1, "&"))
            position.set_from_arg(sit->params[2].substr(1));
        if (sit->params.size() >= 4)
            min_size1.set_from_arg(sit->params[3]);
        if (sit->params.size() >= 5)
            min_size2.set_from_arg(sit->params[4]);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushStyleColor")
    {
        if (sit->params.size() >= 2 && sit->params[0] == "ImGuiCol_ChildBg")
            style_bg.set_from_arg(sit->params[1]);
        if (sit->params.size() >= 2 && sit->params[0] == "ImGuiCol_SeparatorActive")
            style_active.set_from_arg(sit->params[1]);
    }
}


std::vector<UINode::Prop>
Splitter::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Appearance, {
        { "bg", &style_bg },
        { "active", &style_active },
        });
    InsertProps(props, PropCat::Behavior, {
        { "min1##splitter", &min_size1 },
        { "min2##splitter", &min_size2 },
        });
    InsertProps(props, PropCat::Bindings, {
        { "sashPos##1", &position },
        });
    return props;
}

bool Splitter::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    int fl;
    if (cat == PropCat::Appearance) {
        switch (i) {
        case 0:
            ImGui::Text("bg");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_bg, ImGuiCol_ChildBg, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("bg", &style_bg, ctx);
            break;
        case 1:
            ImGui::Text("active");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_active, ImGuiCol_SeparatorActive, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("active", &style_active, ctx);
            break;
        }
    }
    else if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
            ImGui::Text("minSize1");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = min_size1 != Defaults().min_size1 ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&min_size1, fl, ctx);
            break;
        case 1:
            ImGui::Text("minSize2");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = min_size2 != Defaults().min_size2 ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&min_size2, fl, ctx);
            break;
        }
    }
    else if (cat == PropCat::Bindings) {
        switch (i) {
        case 0:
            ImGui::Text("sashPos");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputFieldRef(&position, false, ctx);
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

//---------------------------------------------------------

CollapsingHeader::CollapsingHeader(UIContext& ctx)
{
    flags.add$(ImGuiTreeNodeFlags_Bullet);
    flags.add$(ImGuiTreeNodeFlags_DefaultOpen);
    //flags.add$(ImGuiTreeNodeFlags_Framed);
    flags.add$(ImGuiTreeNodeFlags_FramePadding);
    //flags.add$(ImGuiTreeNodeFlags_Leaf);
    //flags.add$(ImGuiTreeNodeFlags_NoTreePushOnOpen);
    flags.add$(ImGuiTreeNodeFlags_OpenOnArrow);
    flags.add$(ImGuiTreeNodeFlags_OpenOnDoubleClick);
    flags.add$(ImGuiTreeNodeFlags_SpanAllColumns);
    flags.add$(ImGuiTreeNodeFlags_SpanAvailWidth);
    flags.add$(ImGuiTreeNodeFlags_SpanFullWidth);
    flags.add$(ImGuiTreeNodeFlags_SpanTextWidth);
}

std::unique_ptr<Widget> CollapsingHeader::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<CollapsingHeader>(*this);
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* CollapsingHeader::DoDraw(UIContext& ctx)
{
    if (ctx.showUntranslated && !IsTranslated())
        ImGui::PushStyleColor(ImGuiCol_Text, ctx.colors[UIContext::Color::DrawArgs]);
    if (!style_header.empty())
        ImGui::PushStyleColor(ImGuiCol_Header, style_header.eval(ImGuiCol_Header, ctx));
    if (!style_hovered.empty())
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, style_hovered.eval(ImGuiCol_HeaderHovered, ctx));
    if (!style_active.empty())
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, style_active.eval(ImGuiCol_HeaderActive, ctx));

    //automatically expand to show selected child and collapse to save space
    //in the window and avoid potential scrolling
    if (ctx.selected.size() == 1)
    {
        ImGui::SetNextItemOpen((bool)FindChild(ctx.selected[0]));
    }
    bool open = ImGui::CollapsingHeader(DRAW_STR(label), flags);

    if (ctx.showUntranslated && !IsTranslated())
        ImGui::PopStyleColor();

    //CustomSizerAdd
    Layout l = GetLayout(ctx);
    if (l.flags & Layout::VLayout)
    {
        auto& vbox = l.parent->vbox[l.colId];
        float sp = (int)spacing * ImGui::GetStyle().ItemSpacing.y;
        if (l.flags & Layout::Leftmost)
            vbox.AddSize(sp, ImRad::VBox::ItemSize);
        else
            vbox.UpdateSize(0, ImRad::VBox::ItemSize);
    }
    if (l.flags & Layout::HLayout)
    {
        auto& hbox = l.parent->hbox[l.rowId];
        float sp = (int)spacing * ImGui::GetStyle().ItemSpacing.x;
        if (l.flags & Layout::Leftmost)
            hbox.AddSize(0, ImRad::HBox::ItemSize);
        else
            hbox.AddSize(sp, ImRad::HBox::ItemSize);
    }

    if (open)
    {
        for (size_t i = 0; i < children.size(); ++i)
            children[i]->Draw(ctx);
    }

    if (!style_header.empty())
        ImGui::PopStyleColor();
    if (!style_hovered.empty())
        ImGui::PopStyleColor();
    if (!style_active.empty())
        ImGui::PopStyleColor();

    return ImGui::GetWindowDrawList();
}

void CollapsingHeader::CalcSizeEx(ImVec2 p1, UIContext& ctx)
{
    cached_pos = p1;
    ImVec2 pad = ImGui::GetStyle().FramePadding;
    cached_pos.x -= pad.x;
    cached_size.x = ImGui::GetContentRegionAvail().x + 2 * pad.x;
    cached_size.y = ImGui::GetCursorScreenPos().y - p1.y - pad.y;
}

void CollapsingHeader::DoExport(std::ostream& os, UIContext& ctx)
{
    if (!style_header.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_Header, " << style_header.to_arg() << ");\n";
    if (!style_hovered.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_HeaderHovered, " << style_hovered.to_arg() << ");\n";
    if (!style_active.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_HeaderActive, " << style_active.to_arg() << ");\n";

    if (!open.empty())
        os << ctx.ind << "ImGui::SetNextItemOpen(" << open.to_arg() << ");\n";

    std::string varOpen = "tmpOpen" + std::to_string(ctx.varCounter++);
    os << ctx.ind << "bool " << varOpen << " = ImGui::CollapsingHeader("
        << label.to_arg() << ", "
        << flags.to_arg() << ");\n";

    //CustomSizerAdd
    Layout l = GetLayout(ctx);
    if (l.flags & Layout::VLayout)
    {
        std::string vbName = ctx.codeGen->VBOX_NAME + GetLayoutPrefix(ctx) + std::to_string(l.colId + 1);
        if (l.flags & Layout::Leftmost)
            os << ctx.ind << vbName << ".AddSize(" << spacing << " * ImGui::GetStyle().ItemSpacing.y, "
            << "ImRad::VBox::ItemSize);\n";
        else
            os << ctx.ind << vbName << ".UpdateSize(0, ImRad::VBox::ItemSize);\n";
    }
    if (l.flags & Layout::HLayout)
    {
        std::string hbName = ctx.codeGen->HBOX_NAME + GetLayoutPrefix(ctx) + std::to_string(l.rowId + 1);
        if (l.flags & Layout::Leftmost)
            os << ctx.ind << hbName << ".AddSize(0, ImRad::HBox::ItemSize);\n";
        else
            os << ctx.ind << hbName << ".AddSize(" << spacing << " * ImGui::GetStyle().ItemSpacing.y, "
            << "ImRad::HBox::ItemSize);\n";
    }

    os << ctx.ind << "if (" << varOpen << ")\n" << ctx.ind << "{\n";
    ctx.ind_up();

    os << ctx.ind << "/// @separator\n\n";

    for (auto& child : children)
        child->Export(os, ctx);

    os << ctx.ind << "/// @separator\n";

    ctx.ind_down();
    os << ctx.ind << "}\n";

    if (!style_header.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_hovered.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_active.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
}

void CollapsingHeader::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushStyleColor")
    {
        if (sit->params.size() == 2 && sit->params[1] == "ImGuiCol_Header")
            style_header.set_from_arg(sit->params[1]);
        if (sit->params.size() == 2 && sit->params[1] == "ImGuiCol_HeaderHovered")
            style_hovered.set_from_arg(sit->params[1]);
        if (sit->params.size() == 2 && sit->params[1] == "ImGuiCol_HeaderActive")
            style_active.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::SetNextItemOpen")
    {
        if (sit->params.size() >= 1)
            open.set_from_arg(sit->params[0]);
    }
    else if ((sit->kind == cpp::IfCallBlock || sit->kind == cpp::CallExpr) &&
        sit->callee == "ImGui::CollapsingHeader")
    {
        if (sit->params.size() >= 1)
            label.set_from_arg(sit->params[0]);
        if (sit->params.size() >= 2) {
            if (!flags.set_from_arg(sit->params[1]))
                PushError(ctx, "unrecognized flag in \"" + sit->params[1] + "\"", sit.get_line());
        }
    }
}

std::vector<UINode::Prop>
CollapsingHeader::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Appearance, {
        { "text", &style_text },
        { "header", &style_header },
        { "hovered", &style_hovered },
        { "active", &style_active },
        { "font.summary", nullptr },
        { "font.name", &style_fontName },
        { "font.size", &style_fontSize },
        });
    InsertProps(props, PropCat::Behavior, {
        { "flags##coh", &flags },
        { "label", &label },
        { "open", &open }
        });
    return props;
}

bool CollapsingHeader::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    int fl;
    if (cat == PropCat::Appearance) {
        switch (i) {
        case 0:
            ImGui::Text("text");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_text, ImGuiCol_Text, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("color", &style_text, ctx);
            break;
        case 1:
            ImGui::Text("header");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_header, ImGuiCol_Header, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("header", &style_header, ctx);
            break;
        case 2:
            ImGui::Text("hovered");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_hovered, ImGuiCol_HeaderHovered, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("hovered", &style_hovered, ctx);
            break;
        case 3:
            ImGui::Text("active");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_active, ImGuiCol_HeaderActive, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("active", &style_active, ctx);
            break;
        case 4:
            ImGui::Text("font");
            ImGui::TableNextColumn();
            TextFontInfo(ctx);
            break;
        case 5:
            ImGui::Text("name");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontName, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font", &style_fontName, ctx);
            break;
        case 6:
            ImGui::Text("size");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontSize, InputBindable_ParentStr, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font_size", &style_fontSize, ctx);
            break;
        }
    }
    else if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
            changed = InputDirectValFlags("flags", &flags, Defaults().flags, ctx);
            break;
        case 1:
            ImGui::Text("label");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&label, 0, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("label", &label, ctx);
            break;
        case 2:
            ImGui::Text("open");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = open != Defaults().open ? InputBindable_Modified : 0;
            changed = InputBindable(&open, fl, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("open", &open, ctx);
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

//---------------------------------------------------------

TreeNode::TreeNode(UIContext& ctx)
{
    flags.add$(ImGuiTreeNodeFlags_Bullet);
    flags.add$(ImGuiTreeNodeFlags_DefaultOpen);
    flags.add$(ImGuiTreeNodeFlags_DrawLinesNone);
    flags.add$(ImGuiTreeNodeFlags_DrawLinesFull);
    flags.add$(ImGuiTreeNodeFlags_DrawLinesToNodes);
    //flags.add$(ImGuiTreeNodeFlags_Framed);
    flags.add$(ImGuiTreeNodeFlags_FramePadding);
    flags.add$(ImGuiTreeNodeFlags_Leaf);
    flags.add$(ImGuiTreeNodeFlags_NavLeftJumpsToParent);
    flags.add$(ImGuiTreeNodeFlags_NoTreePushOnOpen);
    flags.add$(ImGuiTreeNodeFlags_OpenOnArrow);
    flags.add$(ImGuiTreeNodeFlags_OpenOnDoubleClick);
    flags.add$(ImGuiTreeNodeFlags_SpanAllColumns);
    flags.add$(ImGuiTreeNodeFlags_SpanAvailWidth);
    flags.add$(ImGuiTreeNodeFlags_SpanFullWidth);
    flags.add$(ImGuiTreeNodeFlags_SpanTextWidth);
}

std::unique_ptr<Widget> TreeNode::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<TreeNode>(*this);
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* TreeNode::DoDraw(UIContext& ctx)
{
    if (ctx.selected.size() == 1)
    {
        //automatically expand to show selection and collapse to save space
        //in the window and avoid potential scrolling
        ImGui::SetNextItemOpen((bool)FindChild(ctx.selected[0]));
    }
    lastOpen = false;
    auto ps = PrepareString(label.display_string());
    bool open = ImGui::TreeNodeEx(ps.label.c_str(), flags);

    //CustomSizerAdd
    Layout l = GetLayout(ctx);
    if (l.flags & Layout::VLayout)
    {
        auto& vbox = l.parent->vbox[l.colId];
        float sp = (int)spacing * ImGui::GetStyle().ItemSpacing.y;
        if (l.flags & Layout::Leftmost)
            vbox.AddSize(sp, ImRad::VBox::ItemSize);
        else
            vbox.UpdateSize(0, ImRad::VBox::ItemSize);
    }
    if (l.flags & Layout::HLayout)
    {
        auto& hbox = l.parent->hbox[l.rowId];
        float sp = (int)spacing * ImGui::GetStyle().ItemSpacing.x;
        if (l.flags & Layout::Leftmost)
            hbox.AddSize(0, ImRad::HBox::ItemSize);
        else
            hbox.AddSize(sp, ImRad::HBox::ItemSize);
    }

    if (open)
    {
        lastOpen = true;
        for (const auto& child : children)
            child->Draw(ctx);

        ImGui::TreePop();
    }
    ImVec2 offset{
        ImGui::GetFontSize() + ImGui::GetStyle().FramePadding.x * 2,
        flags & ImGuiTreeNodeFlags_FramePadding ? ImGui::GetStyle().FramePadding.y : 0
    };
    DrawTextArgs(ps, ctx, offset);

    return ImGui::GetWindowDrawList();
}

void TreeNode::CalcSizeEx(ImVec2 p1, UIContext& ctx)
{
    cached_pos = p1;
    cached_size = ImGui::GetItemRectSize();
    ImVec2 sp = ImGui::GetStyle().ItemSpacing;

    if (flags & (ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_SpanFullWidth))
    {
        //todo cached_size.x = ImGui::GetContentRegionAvail().x - p1.x + sp.x;
    }
    else
    {
        cached_size.x = ImGui::CalcTextSize(label.display_string().c_str(), 0, true).x + 4 * sp.x;
    }

    if (lastOpen)
    {
        for (const auto& child : children)
        {
            auto p2 = child->cached_pos + child->cached_size;
            cached_size.x = std::max(cached_size.x, p2.x - cached_pos.x);
            cached_size.y = std::max(cached_size.y, p2.y - cached_pos.y);
        }
    }
}

void TreeNode::DoExport(std::ostream& os, UIContext& ctx)
{
    if (!open.empty())
        os << ctx.ind << "ImGui::SetNextItemOpen(" << open.to_arg() << ");\n";

    if (PrepareString(label.display_string()).error)
        PushError(ctx, "label is formatted wrongly");

    std::string varOpen = "tmpOpen" + std::to_string(ctx.varCounter++);
    os << ctx.ind << "bool " << varOpen << " = ImGui::TreeNodeEx("
        << label.to_arg() << ", "
        << flags.to_arg() << ");\n";

    //CustomSizerAdd
    Layout l = GetLayout(ctx);
    if (l.flags & Layout::VLayout)
    {
        std::string vbName = ctx.codeGen->VBOX_NAME + GetLayoutPrefix(ctx) + std::to_string(l.colId + 1);
        if (l.flags & Layout::Leftmost)
            os << ctx.ind << vbName << ".AddSize(" << spacing << " * ImGui::GetStyle().ItemSpacing.y, "
            << "ImRad::VBox::ItemSize);\n";
        else
            os << ctx.ind << vbName << ".UpdateSize(0, ImRad::VBox::ItemSize);\n";
    }
    if (l.flags & Layout::HLayout)
    {
        std::string hbName = ctx.codeGen->HBOX_NAME + GetLayoutPrefix(ctx) + std::to_string(l.rowId + 1);
        if (l.flags & Layout::Leftmost)
            os << ctx.ind << hbName << ".AddSize(0, ImRad::HBox::ItemSize);\n";
        else
            os << ctx.ind << hbName << ".AddSize(" << spacing << " * ImGui::GetStyle().ItemSpacing.y, "
            << "ImRad::HBox::ItemSize);\n";
    }

    os << ctx.ind << "if (" << varOpen << ")\n" << ctx.ind << "{\n";
    ctx.ind_up();
    os << ctx.ind << "/// @separator\n\n";

    for (const auto& child : children)
    {
        child->Export(os, ctx);
    }

    os << ctx.ind << "/// @separator\n";
    os << ctx.ind << "ImGui::TreePop();\n";
    ctx.ind_down();
    os << ctx.ind << "}\n";
}

void TreeNode::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if ((sit->kind == cpp::IfCallBlock || sit->kind == cpp::CallExpr) &&
        sit->callee == "ImGui::TreeNodeEx")
    {
        if (sit->params.size() >= 1)
            label.set_from_arg(sit->params[0]);

        if (sit->params.size() >= 2) {
            if (!flags.set_from_arg(sit->params[1]))
                PushError(ctx, "unrecognized flag in \"" + sit->params[1] + "\"", sit.get_line());
        }
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::SetNextItemOpen")
    {
        if (sit->params.size())
            open.set_from_arg(sit->params[0]);
    }
}

std::vector<UINode::Prop>
TreeNode::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Appearance, {
        { "text", &style_text },
        { "font.summary", nullptr },
        { "font.name", &style_fontName },
        { "font.size", &style_fontSize },
        });
    InsertProps(props, PropCat::Behavior, {
        { "flags", &flags },
        { "label", &label },
        { "open", &open },
        });
    return props;
}

bool TreeNode::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    int fl;
    if (cat == PropCat::Appearance) {
        switch (i) {
        case 0:
            ImGui::Text("text");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_text, ImGuiCol_Text, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("color", &style_text, ctx);
            break;
        case 1:
            ImGui::Text("font");
            ImGui::TableNextColumn();
            TextFontInfo(ctx);
            break;
        case 2:
            ImGui::Text("name");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontName, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font", &style_fontName, ctx);
            break;
        case 3:
            ImGui::Text("size");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontSize, InputBindable_ParentStr, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font_size", &style_fontSize, ctx);
            break;
        }
    }
    else if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
            changed = InputDirectValFlags("flags", &flags, Defaults().flags, ctx);
            break;
        case 1:
            ImGui::Text("label");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&label, 0, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("label", &label, ctx);
            break;
        case 2:
            ImGui::Text("open");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = open != Defaults().open ? InputBindable_Modified : 0;
            changed = InputBindable(&open, fl, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("open", &open, ctx);
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

//--------------------------------------------------------------

TabBar::TabBar(UIContext& ctx)
{
    flags.add$(ImGuiTabBarFlags_DrawSelectedOverline);
    flags.add$(ImGuiTabBarFlags_FittingPolicyResizeDown);
    flags.add$(ImGuiTabBarFlags_FittingPolicyScroll);
    flags.add$(ImGuiTabBarFlags_NoTabListScrollingButtons);
    flags.add$(ImGuiTabBarFlags_Reorderable);
    flags.add$(ImGuiTabBarFlags_TabListPopupButton);

    if (ctx.createVars)
        children.push_back(std::make_unique<TabItem>(ctx));
}

std::unique_ptr<Widget> TabBar::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<TabBar>(*this);
    //itemCount can be shared
    if (!activeTab.empty() && ctx.createVars) {
        sel->activeTab.set_from_arg(ctx.codeGen->CreateVar("int", "", CppGen::Var::Interface));
    }
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* TabBar::DoDraw(UIContext& ctx)
{
    Layout l = GetLayout(ctx);

    if (!style_tab.empty())
        ImGui::PushStyleColor(ImGuiCol_Tab, style_tab.eval(ImGuiCol_Tab, ctx));
    if (!style_hovered.empty())
        ImGui::PushStyleColor(ImGuiCol_TabHovered, style_hovered.eval(ImGuiCol_TabHovered, ctx));
    if (!style_selected.empty())
        ImGui::PushStyleColor(ImGuiCol_TabSelected, style_selected.eval(ImGuiCol_TabSelected, ctx));
    if (!style_tabDimmed.empty())
        ImGui::PushStyleColor(ImGuiCol_TabDimmed, style_tab.eval(ImGuiCol_TabDimmed, ctx));
    if (!style_dimmedSelected.empty())
        ImGui::PushStyleColor(ImGuiCol_TabDimmedSelected, style_dimmedSelected.eval(ImGuiCol_TabDimmedSelected, ctx));
    if (!style_overline.empty())
        ImGui::PushStyleColor(ImGuiCol_TabSelectedOverline, style_overline.eval(ImGuiCol_TabSelectedOverline, ctx));
    if (!style_framePadding.empty())
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, style_framePadding.eval_px(ctx));

    std::string id = "##" + std::to_string((uintptr_t)this);
    //add tab names in order so that when tab order changes in designer we get a
    //different id which will force ImGui to recalculate tab positions and
    //render tabs correctly
    for (const auto& child : children)
        id += std::to_string(uintptr_t(child.get()) & 0xffff);

    if (ImGui::BeginTabBar(id.c_str(), flags))
    {
        //CustomSizerAdd
        if (l.flags & Layout::VLayout)
        {
            auto& vbox = l.parent->vbox[l.colId];
            float sp = (int)spacing * ImGui::GetStyle().ItemSpacing.y;
            if (l.flags & Layout::Leftmost)
                vbox.AddSize(sp, ImRad::VBox::ItemSize);
            else
                vbox.UpdateSize(0, ImRad::VBox::ItemSize);
        }
        if (l.flags & Layout::HLayout)
        {
            auto& hbox = l.parent->hbox[l.rowId];
            float sp = (int)spacing * ImGui::GetStyle().ItemSpacing.x;
            if (l.flags & Layout::Leftmost)
                hbox.AddSize(0, ImRad::HBox::ItemSize);
            else
                hbox.AddSize(sp, ImRad::HBox::ItemSize);
        }

        for (const auto& child : children)
            child->Draw(ctx);

        ImGui::EndTabBar();
    }

    if (!style_framePadding.empty())
        ImGui::PopStyleVar();
    if (!style_tab.empty())
        ImGui::PopStyleColor();
    if (!style_hovered.empty())
        ImGui::PopStyleColor();
    if (!style_selected.empty())
        ImGui::PopStyleColor();
    if (!style_tabDimmed.empty())
        ImGui::PopStyleColor();
    if (!style_dimmedSelected.empty())
        ImGui::PopStyleColor();
    if (!style_overline.empty())
        ImGui::PopStyleColor();

    return ImGui::GetWindowDrawList();
}

void TabBar::CalcSizeEx(ImVec2 p1, UIContext& ctx)
{
    cached_pos = p1;
    ImVec2 pad = ImGui::GetStyle().FramePadding;
    cached_pos.x -= pad.x;
    cached_size.x = ImGui::GetContentRegionAvail().x + 2 * pad.x;
    cached_size.y = ImGui::GetCursorScreenPos().y - p1.y;
}

void TabBar::DoExport(std::ostream& os, UIContext& ctx)
{
    if (!style_tab.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_Tab, " << style_tab.to_arg() << ");\n";
    if (!style_hovered.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_TabHovered, " << style_hovered.to_arg() << ");\n";
    if (!style_selected.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_TabSelected, " << style_selected.to_arg() << ");\n";
    if (!style_overline.empty())
        os << ctx.ind << "ImGui::PushStyleColor(ImGuiCol_TabSelectedOverline, " << style_overline.to_arg() << ");\n";

    os << ctx.ind << "if (ImGui::BeginTabBar(\"tabBar" << ctx.varCounter << "\", "
        << flags.to_arg() << "))\n";
    os << ctx.ind << "{\n";
    ++ctx.varCounter;
    ctx.ind_up();

    //CustomSizerAdd
    Layout l = GetLayout(ctx);
    if (l.flags & Layout::VLayout)
    {
        std::string vbName = ctx.codeGen->VBOX_NAME + GetLayoutPrefix(ctx) + std::to_string(l.colId + 1);
        if (l.flags & Layout::Leftmost)
            os << ctx.ind << vbName << ".AddSize(" << spacing << " * ImGui::GetStyle().ItemSpacing.y, "
                << "ImRad::VBox::ItemSize);\n";
        else
            os << ctx.ind << vbName << ".UpdateSize(0, ImRad::VBox::ItemSize);\n";
    }
    if (l.flags & Layout::HLayout)
    {
        std::string hbName = ctx.codeGen->HBOX_NAME + GetLayoutPrefix(ctx) + std::to_string(l.rowId + 1);
        if (l.flags & Layout::Leftmost)
            os << ctx.ind << hbName << ".AddSize(0, ImRad::HBox::ItemSize);\n";
        else
            os << ctx.ind << hbName << ".AddSize(" << spacing << " * ImGui::GetStyle().ItemSpacing.y, "
            << "ImRad::HBox::ItemSize);\n";
    }

    if (style_regularWidth)
    {
        os << ctx.ind << "int _nTabs = std::max(1, ImGui::GetCurrentTabBar()->ActiveTabs);\n"; //respects hidden tabs
        os << ctx.ind << "float _tabWidth = (ImGui::GetContentRegionAvail().x - (_nTabs - 1) * ImGui::GetStyle().ItemInnerSpacing.x) / _nTabs - 1;\n";
    }

    if (!itemCount.empty())
    {
        std::string idxVar = itemCount.index_name_or(ctx.codeGen->FOR_VAR_NAME);
        std::string contVar = itemCount.container_expr();

        os << ctx.ind << itemCount.to_arg(ctx.codeGen->FOR_VAR_NAME) << "\n";
        os << ctx.ind << "{\n";
        ctx.ind_up();

        if (contVar != "")
        {
            os << ctx.ind << "auto& " << ctx.codeGen->CUR_ITEM_VAR_NAME << " = "
                << contVar << "[" << idxVar << "];\n";
        }
        //BeginTabBar does this
        //os << ctx.ind << "ImGui::PushID(" << itemCount.index_name_or(ctx.codeGen->DefaultForVarName()) << ");\n";
    }
    os << ctx.ind << "/// @separator\n\n";

    for (const auto& child : children)
        child->Export(os, ctx);

    os << ctx.ind << "/// @separator\n";
    if (!itemCount.empty())
    {
        //os << ctx.ind << "ImGui::PopID();\n"; EndTabBar does this
        ctx.ind_down();
        os << ctx.ind << "}\n";
    }

    os << ctx.ind << "ImGui::EndTabBar();\n";
    ctx.ind_down();
    os << ctx.ind << "}\n";

    if (!style_tab.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_hovered.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_selected.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
    if (!style_overline.empty())
        os << ctx.ind << "ImGui::PopStyleColor();\n";
}

void TabBar::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushStyleColor")
    {
        if (sit->params.size() == 2 && sit->params[1] == "ImGuiCol_Tab")
            style_tab.set_from_arg(sit->params[1]);
        if (sit->params.size() == 2 && sit->params[1] == "ImGuiCol_TabHovered")
            style_hovered.set_from_arg(sit->params[1]);
        if (sit->params.size() == 2 && sit->params[1] == "ImGuiCol_TabSelected")
            style_selected.set_from_arg(sit->params[1]);
        if (sit->params.size() == 2 && sit->params[1] == "ImGuiCol_TabSelectedOverline")
            style_overline.set_from_arg(sit->params[1]);
    }
    else if (sit->kind == cpp::IfCallBlock && sit->callee == "ImGui::BeginTabBar")
    {
        ctx.importLevel = sit->level;

        if (sit->params.size() >= 2) {
            if (!flags.set_from_arg(sit->params[1]))
                PushError(ctx, "unrecognized flag in \"" + sit->params[1] + "\"", sit.get_line());
        }
    }
    else if (sit->kind == cpp::ForBlock && sit->level == ctx.importLevel + 1)
    {
        itemCount.set_from_arg(sit->line);
    }
}

std::vector<UINode::Prop>
TabBar::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Appearance, {
        { "text", &style_text },
        { "tab", &style_tab },
        { "hovered", &style_hovered },
        { "selected", &style_selected },
        { "overline", &style_overline },
        { "regularWidth", &style_regularWidth },
        { "padding", &style_framePadding },
        { "font.summary", nullptr },
        { "font.name", &style_fontName },
        { "font.size", &style_fontSize },
        });
    InsertProps(props, PropCat::Behavior, {
        { "flags", &flags },
        { "tabCount", &itemCount.limit },
        });
    InsertProps(props, PropCat::Bindings, {
        { "tabIndex##1", &itemCount.index },
        { "activeTab##1", &activeTab },
        });
    return props;
}

bool TabBar::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    if (cat == PropCat::Appearance) {
        switch (i) {
        case 0:
            ImGui::Text("text");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_text, ImGuiCol_Text, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("color", &style_text, ctx);
            break;
        case 1:
            ImGui::Text("tab");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_tab, ImGuiCol_Tab, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("bg", &style_tab, ctx);
            break;
        case 2:
            ImGui::Text("hovered");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_hovered, ImGuiCol_TabHovered, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("hovered", &style_hovered, ctx);
            break;
        case 3:
            ImGui::Text("selected");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_selected, ImGuiCol_TabSelected, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("selected", &style_selected, ctx);
            break;
        case 4:
            ImGui::Text("overline");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_overline, ImGuiCol_TabSelectedOverline, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("overline", &style_overline, ctx);
            break;
        case 5:
            ImGui::Text("regularWidth");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_regularWidth, 0, ctx);
            break;
        case 6:
            ImGui::Text("padding");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_framePadding, ctx);
            break;
        case 7:
            ImGui::Text("font");
            ImGui::TableNextColumn();
            TextFontInfo(ctx);
            break;
        case 8:
            ImGui::Text("name");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontName, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font", &style_fontName, ctx);
            break;
        case 9:
            ImGui::Text("size");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&style_fontSize, InputBindable_ParentStr, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("font_size", &style_fontSize, ctx);
            break;
        }
    }
    else if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
            changed = InputDirectValFlags("flags", &flags, Defaults().flags, ctx);
            break;
        case 1:
            ImGui::Text("tabCount");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDataSize(&itemCount.limit, true, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("tabCount", &itemCount.limit, ctx);
            break;
        }
    }
    else if (cat == PropCat::Bindings) {
        switch (i) {
        case 0:
            ImGui::BeginDisabled(itemCount.empty());
            ImGui::Text("tabIndex");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputFieldRef(&itemCount.index, true, ctx);
            ImGui::EndDisabled();
            break;
        case 1:
            ImGui::Text("activeTab");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputFieldRef(&activeTab, true, ctx);
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

//---------------------------------------------------------

TabItem::TabItem(UIContext& ctx)
{
}

std::unique_ptr<Widget> TabItem::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<TabItem>(*this);
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* TabItem::DoDraw(UIContext& ctx)
{
    auto* tb = dynamic_cast<TabBar*>(ctx.parents[ctx.parents.size() - 2]);
    float tabw = 0;
    if (tb && tb->style_regularWidth) {
        tabw = (ImGui::GetContentRegionAvail().x - (tb->children.size() - 1) * ImGui::GetStyle().ItemInnerSpacing.x) / tb->children.size() - 1;
        ImGui::SetNextItemWidth(tabw);
    }
    /*float padx = ImGui::GetCurrentTabBar()->FramePadding.x;
    if (tabw) {
        float w = ImGui::CalcTextSize(DRAW_STR(label)).x;
        //hack: ImGui::GetCurrentTabBar()->FramePadding.x = std::max(0.f, (tabw - w) / 2);
    }*/

    if (ctx.showUntranslated && !IsTranslated())
        ImGui::PushStyleColor(ImGuiCol_Text, ctx.colors[UIContext::Color::DrawArgs]);

    bool sel = ctx.selected.size() == 1 && FindChild(ctx.selected[0]);
    bool tmp = true;
    bool open = ImGui::BeginTabItem(DRAW_STR(label), closeButton ? &tmp : nullptr, sel ? ImGuiTabItemFlags_SetSelected : 0);

    if (ctx.showUntranslated && !IsTranslated())
        ImGui::PopStyleColor();

    //ImGui::GetCurrentTabBar()->FramePadding.x = padx;

    if (open) {
        for (const auto& child : children)
            child->Draw(ctx);

        ImGui::EndTabItem();
    }

    return ImGui::GetWindowDrawList();
}

void TabItem::DoDrawTools(UIContext& ctx)
{
    if (ctx.parents.empty())
        return;
    assert(ctx.parents.back() == this);
    auto* parent = ctx.parents[ctx.parents.size() - 2];
    size_t idx = stx::find_if(parent->children, [this](const auto& ch) { return ch.get() == this; })
        - parent->children.begin();

    ImGui::SetNextWindowPos(cached_pos, 0, { 0, 1.f });
    ImGui::Begin("extra", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoNavInputs | ImGuiWindowFlags_NoSavedSettings);

    ImGui::BeginDisabled(!idx);
    if (ImGui::Button(ICON_FA_ANGLE_LEFT)) {
        auto ptr = std::move(parent->children[idx]);
        parent->children.erase(parent->children.begin() + idx);
        parent->children.insert(parent->children.begin() + idx - 1, std::move(ptr));
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    if (ImGui::Button(ICON_FA_FOLDER_PLUS)) {
        parent->children.insert(parent->children.begin() + idx + 1, std::make_unique<TabItem>(ctx));
        if (ctx.selected.size() == 1 && ctx.selected[0] == this)
            ctx.selected[0] = (parent->children.begin() + idx + 1)->get();
    }

    ImGui::SameLine();
    ImGui::BeginDisabled(idx + 1 == parent->children.size());
    if (ImGui::Button(ICON_FA_ANGLE_RIGHT)) {
        auto ptr = std::move(parent->children[idx]);
        parent->children.erase(parent->children.begin() + idx);
        parent->children.insert(parent->children.begin() + idx + 1, std::move(ptr));
    }
    ImGui::EndDisabled();

    ImGui::End();
}

void TabItem::CalcSizeEx(ImVec2 p1, UIContext& ctx)
{
    const ImGuiTabBar* tabBar = ImGui::GetCurrentTabBar();
    cached_pos = tabBar->BarRect.GetTL();
    cached_size.x = tabBar->BarRect.GetWidth();
    cached_size.y = tabBar->BarRect.GetHeight();
    int idx = tabBar->LastTabItemIdx;
    if (idx >= 0) {
        const ImGuiTabItem& tab = tabBar->Tabs[idx];
        cached_pos.x += tab.Offset;
        cached_size.x = tab.Width;
    }
}

void TabItem::DoExport(std::ostream& os, UIContext& ctx)
{
    assert(ctx.parents.back() == this);
    const auto* tb = dynamic_cast<TabBar*>(ctx.parents[ctx.parents.size() - 2]);

    if (tb->style_regularWidth) {
        os << ctx.ind << "ImGui::SetNextItemWidth(_tabWidth);\n";
    }

    std::string var = "_open" + std::to_string(ctx.varCounter);
    if (closeButton) {
        os << ctx.ind << "bool " << var << " = true;\n";
        ++ctx.varCounter;
    }

    os << ctx.ind << "if (ImGui::BeginTabItem(" << label.to_arg() << ", ";
    if (closeButton)
        os << "&" << var << ", ";
    else
        os << "nullptr, ";
    std::string idx;
    if (tb && !tb->activeTab.empty())
    {
        if (!tb->itemCount.empty())
        {
            idx = tb->itemCount.index_name_or(ctx.codeGen->FOR_VAR_NAME);
        }
        else
        {
            size_t n = stx::find_if(tb->children, [this](const auto& ch) {
                return ch.get() == this; }) - tb->children.begin();
            idx = std::to_string(n);
        }
        //ImGuiTabItemFlags_SetSelected only queues focus for the next frame so without
        //CurrentTabBarHasFocusQueued check, tab body is not entered and activeTab is
        //not updated leading to reselecting previous tab again
        os << tb->activeTab.to_arg() << " == " << idx << " && !ImRad::CurrentTabBarHasFocusQueued() ? ImGuiTabItemFlags_SetSelected : 0";
    }
    else
    {
        os << "ImGuiTabItemFlags_None";
    }
    os << "))\n";
    os << ctx.ind << "{\n";

    ctx.ind_up();
    if (tb && !tb->activeTab.empty())
    {
        //when appearing first tab is activated automatically even when activeTab differs
        os << ctx.ind << "if (!ImGui::IsWindowAppearing())\n";
        ctx.ind_up();
        os << ctx.ind << tb->activeTab.to_arg() << " = " << idx << ";\n";
        ctx.ind_down();
    }
    os << ctx.ind << "/// @separator\n\n";

    for (const auto& child : children)
    {
        child->Export(os, ctx);
    }

    os << ctx.ind << "/// @separator\n";
    os << ctx.ind << "ImGui::EndTabItem();\n";
    ctx.ind_down();
    os << ctx.ind << "}\n";

    if (closeButton && !onClose.empty())
    {
        os << ctx.ind << "if (!" << var << ")\n";
        ctx.ind_up();
        /*if (idx != "") no need to activate, user can check itemCount.index
            os << ctx.ind << tb->activeTab.to_arg() << " = " << idx << ";\n";*/
        os << ctx.ind << onClose.to_arg() << ";\n";
        ctx.ind_down();
    }
}

void TabItem::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    assert(ctx.parents.back() == this);
    auto* tb = dynamic_cast<TabBar*>(ctx.parents[ctx.parents.size() - 2]);

    if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::SetNextItemWidth")
    {
        tb->style_regularWidth = true;
    }
    else if (sit->kind == cpp::IfCallBlock && sit->callee == "ImGui::BeginTabItem")
    {
        if (sit->params.size() >= 1)
            label.set_from_arg(sit->params[0]);

        if (sit->params.size() >= 2 && !sit->params[1].compare(0, 1, "&"))
            closeButton = true;

        if (tb && sit->params.size() >= 3 && sit->params[2].size() > 32)
        {
            const auto& p = sit->params[2];
            size_t i = p.find("==");
            if (i != std::string::npos && p.substr(p.size() - 32, 32) == "?ImGuiTabItemFlags_SetSelected:0")
            {
                std::string var = p.substr(0, i); // i + 2, p.size() - 32 - i - 2);
                tb->activeTab.set_from_arg(var);
            }
        }
    }
    else if (sit->kind == cpp::IfBlock && !sit->cond.compare(0, 5, "!tmpOpen"))
    {
        ctx.importLevel = sit->level;
    }
    else if (sit->kind == cpp::CallExpr && sit->level == ctx.importLevel)
    {
        onClose.set_from_arg(sit->callee);
    }
}

std::vector<UINode::Prop>
TabItem::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Behavior, {
        { "label", &label },
        { "closeButton", &closeButton }
        });
    return props;
}

bool TabItem::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    int fl;
    if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
            ImGui::Text("label");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&label, 0, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("label", &label, ctx);
            break;
        case 1:
            ImGui::Text("closeButton");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = closeButton != Defaults().closeButton ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&closeButton, fl, ctx);
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

std::vector<UINode::Prop>
TabItem::Events()
{
    auto props = Widget::Events();
    InsertProps(props, PropCat::ItemEx, {
        { "tabItem.close", &onClose },
        });
    return props;
}

bool TabItem::EventUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    if (cat == PropCat::ItemEx) {
        switch (i) {
        case 0:
            ImGui::BeginDisabled(!closeButton);
            ImGui::Text("Closed");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-1);
            changed = InputEvent(GetTypeName() + "_Closed", &onClose, 0, ctx);
            ImGui::EndDisabled();
            break;
        }
    }
    else {
        return Widget::EventUI(cat, i, ctx);
    }
    return changed;
}

//---------------------------------------------------------

MenuBar::MenuBar(UIContext& ctx)
{
    if (ctx.createVars)
        children.push_back(std::make_unique<MenuIt>(ctx));
}

std::unique_ptr<Widget> MenuBar::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<MenuBar>(*this);
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* MenuBar::DoDraw(UIContext& ctx)
{
    if (ImGui::BeginMenuBar())
    {
        //for (const auto& child : children) defend against insertion within the loop
        for (size_t i = 0; i < children.size(); ++i)
            children[i]->Draw(ctx);

        ImGui::EndMenuBar();
    }

    //menuBar is drawn from Begin anyways
    return ImGui::GetWindowDrawList();
}

void MenuBar::CalcSizeEx(ImVec2 x1, UIContext& ctx)
{
    cached_pos = ImGui::GetCurrentWindow()->MenuBarRect().GetTL();
    cached_size = ImGui::GetCurrentWindow()->MenuBarRect().GetSize();
}

void MenuBar::DoExport(std::ostream& os, UIContext& ctx)
{
    os << ctx.ind << "if (ImGui::BeginMenuBar())\n";
    os << ctx.ind << "{\n";
    ctx.ind_up();

    if (ctx.root->accEnable) {
        os << ctx.ind << CppGen::ACCESS_KIT << ".BeginMenuBar("
            << accLabel.to_arg() << ", " << accDescription.to_arg() << ");\n";
    }

    for (const auto& child : children) {
        MenuIt* it = dynamic_cast<MenuIt*>(child.get());
        if (it) it->ExportAllShortcuts(os, ctx);
    }

    os << ctx.ind << "/// @separator\n\n";

    for (const auto& child : children)
        child->Export(os, ctx);

    os << ctx.ind << "/// @separator\n";

    if (ctx.root->accEnable)
        os << ctx.ind << CppGen::ACCESS_KIT << ".EndMenuBar();\n";

    os << ctx.ind << "ImGui::EndMenuBar();\n";
    ctx.ind_down();
    os << ctx.ind << "}\n";
}

void MenuBar::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if (ctx.root)
        ctx.root->flags |= ImGuiWindowFlags_MenuBar;

    if (sit->kind == cpp::CallExpr && starts_with(sit->callee, CppGen::ACCESS_KIT) &&
        ends_with(sit->callee, ".BeginMenuBar"))
    {
        if (sit->params.size())
            accLabel.set_from_arg(sit->params[0]);
        if (sit->params.size() >= 2)
            accDescription.set_from_arg(sit->params[1]);
    }
}

std::vector<UINode::Prop>
MenuBar::Properties()
{
    return Widget::Properties();
}

bool MenuBar::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    return Widget::PropertyUI(cat, i, ctx);
}

std::vector<UINode::Prop>
MenuBar::Events()
{
    return {};
}

bool MenuBar::EventUI(PropCat cat, int i, UIContext& ctx)
{
    return false;
}

//---------------------------------------------------------

ContextMenu::ContextMenu(UIContext& ctx)
{
}

std::unique_ptr<Widget> ContextMenu::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<ContextMenu>(*this);
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* ContextMenu::DoDraw(UIContext& ctx)
{
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, 1.f);

    ctx.contextMenus.push_back(label);
    bool open = ctx.selected.size() == 1 && FindChild(ctx.selected[0]);
    if (open)
    {
        ImGui::SetNextWindowPos(cached_pos);
        if (style_padding.has_value())
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, style_padding.eval_px(ctx));
        if (style_spacing.has_value())
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, style_spacing.eval_px(ctx));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,
            style_rounding.empty() ? ImGui::GetStyle().PopupRounding : style_rounding.eval_px(ctx));

        std::string id = label + "##" + std::to_string((uintptr_t)this);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1);
        bool sel = stx::count(ctx.selected, this);
        if (sel)
            ImGui::PushStyleColor(ImGuiCol_Border, ctx.colors[UIContext::Selected]);
        ImGui::Begin(id.c_str(), nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoSavedSettings);
        {
            if (sel)
                ImGui::PopStyleColor();
            ctx.activePopups.push_back(ImGui::GetCurrentWindow());
            //for (const auto& child : children) defend against insertions within the loop
            for (size_t i = 0; i < children.size(); ++i)
                children[i]->Draw(ctx);

            ImGui::End();
        }
        ImGui::PopStyleVar();

        ImGui::PopStyleVar();
        if (style_spacing.has_value())
            ImGui::PopStyleVar();
        if (style_padding.has_value())
            ImGui::PopStyleVar();
    }
    ImGui::PopStyleVar();
    return ImGui::GetWindowDrawList();
}

void ContextMenu::CalcSizeEx(ImVec2 p1, UIContext& ctx)
{
    cached_pos = ctx.rootWin->InnerRect.Min;
    cached_size = { 0, 0 }; //won't rect-select
}

void ContextMenu::DoExport(std::ostream& os, UIContext& ctx)
{
    assert(ctx.parents.back() == this);
    const UINode* par = ctx.parents[ctx.parents.size() - 2];

    ExportAllShortcuts(os, ctx);

    if (style_padding.has_value())
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, " << style_padding.to_arg(ctx.unit) << ");\n";
    if (style_rounding.has_value())
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, " << style_rounding.to_arg(ctx.unit) << ");\n";
    if (style_spacing.has_value())
        os << ctx.ind << "ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, " << style_spacing.to_arg(ctx.unit) << ");\n";

    os << ctx.ind << "if (ImGui::BeginPopup(" << label.to_arg() << ", "
        << "ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings"
        << "))\n";
    os << ctx.ind << "{\n";
    ctx.ind_up();

    os << ctx.ind << "/// @separator\n\n";

    for (const auto& child : children)
        child->Export(os, ctx);

    os << ctx.ind << "/// @separator\n";
    os << ctx.ind << "ImGui::EndPopup();\n";
    ctx.ind_down();
    os << ctx.ind << "}\n";

    if (style_spacing.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";
    if (style_rounding.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";
    if (style_padding.has_value())
        os << ctx.ind << "ImGui::PopStyleVar();\n";
}

void ContextMenu::ExportAllShortcuts(std::ostream& os, UIContext& ctx)
{
    for (const auto& child : children)
    {
        auto* it = dynamic_cast<MenuIt*>(child.get());
        if (it)
            it->ExportAllShortcuts(os, ctx);
    }
}

void ContextMenu::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if (sit->kind == cpp::IfCallBlock && sit->callee == "ImGui::BeginPopup")
    {
        if (sit->params.size())
            label.set_from_arg(sit->params[0]);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::PushStyleVar")
    {
        if (sit->params.size() == 2 && sit->params[0] == "ImGuiStyleVar_WindowPadding")
            style_padding.set_from_arg(sit->params[1]);
        else if (sit->params.size() == 2 && sit->params[0] == "ImGuiStyleVar_ItemSpacing")
            style_spacing.set_from_arg(sit->params[1]);
        else if (sit->params.size() == 2 && sit->params[0] == "ImGuiStyleVar_PopupRounding")
            style_rounding.set_from_arg(sit->params[1]);
    }
}

std::vector<UINode::Prop>
ContextMenu::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Appearance, {
        { "padding", &style_padding },
        { "spacing", &style_spacing },
        { "rounding", &style_rounding },
        });
    InsertProps(props, PropCat::Behavior, {
        { "label", &label },
        });
    return props;
}

bool ContextMenu::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    if (cat == PropCat::Appearance) {
        switch (i) {
        case 0:
            ImGui::Text("padding");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_padding, ctx);
            break;
        case 1:
            ImGui::Text("spacing");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_spacing, ctx);
            break;
        case 2:
            ImGui::Text("rounding");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&style_rounding, ctx);
            break;
        }
    }
    else if (cat == PropCat::Behavior) {
        switch (i) {
        case 3:
            ImGui::Text("label");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&label, InputDirectVal_Modified, ctx);
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

std::vector<UINode::Prop>
ContextMenu::Events()
{
    return {};
}

bool ContextMenu::EventUI(PropCat cat, int i, UIContext& ctx)
{
    return false;
}

//---------------------------------------------------------

MenuIt::MenuIt(UIContext& ctx)
{
    accRole = ACCESSKIT_ROLE_MENU_ITEM;
    //shortcut.set_global(true);
}

std::unique_ptr<Widget> MenuIt::Clone(UIContext& ctx)
{
    auto sel = std::make_unique<MenuIt>(*this);
    if (!checked.has_single_variable() && ctx.createVars) {
        sel->checked.set_from_arg(ctx.codeGen->CreateVar("bool", "false", CppGen::Var::Interface));
    }
    sel->CloneChildrenFrom(*this, ctx);
    return sel;
}

ImDrawList* MenuIt::DoDraw(UIContext& ctx)
{
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, 1.f);

    if (separator)
        ImGui::Separator();

    if (children.size()) //submenu
    {
        assert(ctx.parents.back() == this);
        const UINode* par = ctx.parents[ctx.parents.size() - 2];
        bool mbm = dynamic_cast<const MenuBar*>(par); //menu bar item

        ImGui::MenuItemEx(label.display_string().c_str(), icon.empty() ? nullptr : icon.display_string().c_str());

        if (!mbm)
        {
            ImGui::PushFont(ImGui::GetDefaultFont(), 0);
            float w = ImGui::CalcTextSize(ICON_FA_ANGLE_RIGHT).x;
            ImGui::SameLine(0, 0);
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() - w);
            ImGui::Text(ICON_FA_ANGLE_RIGHT);
            ImGui::PopFont();
        }
        bool open = ctx.selected.size() == 1 && FindChild(ctx.selected[0]);
        if (open)
        {
            ImVec2 pos = cached_pos;
            if (mbm)
                pos.y += ctx.rootWin->MenuBarHeight;
            else {
                ImVec2 sp = ImGui::GetStyle().ItemSpacing;
                ImVec2 pad = ImGui::GetStyle().WindowPadding;
                pos.x += ImGui::GetWindowSize().x - sp.x;
                pos.y -= pad.y;
            }
            ImGui::SetNextWindowPos(pos);
            std::string id = label.display_string() + "##" + std::to_string((uintptr_t)this);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1);
            ImGui::Begin(id.c_str(), nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoSavedSettings);
            {
                ctx.activePopups.push_back(ImGui::GetCurrentWindow());
                //for (const auto& child : children) defend against insertions within the loop
                for (size_t i = 0; i < children.size(); ++i)
                    children[i]->Draw(ctx);
                ImGui::End();
            }
            ImGui::PopStyleVar();
        }
    }
    else if (ownerDraw)
    {
        std::string s = onChange.to_arg();
        if (s.empty())
            s = "Draw event missing";
        ImGui::MenuItem(s.c_str(), nullptr, nullptr, false);
    }
    else //menuItem
    {
        bool check = !checked.empty();
        auto ps = PrepareString(label.display_string().c_str());
        ImGui::MenuItemEx(ps.label.c_str(), icon.empty() ? nullptr : icon.display_string().c_str(), shortcut.display_string().c_str(), check);
        DrawTextArgs(ps, ctx);
    }
    ImGui::PopStyleVar();
    return ImGui::GetWindowDrawList();
}

void MenuIt::DoDrawTools(UIContext& ctx)
{
    if (ctx.parents.empty())
        return;
    assert(ctx.parents.back() == this);
    auto* parent = ctx.parents[ctx.parents.size() - 2];
    bool vertical = !dynamic_cast<MenuBar*>(parent);
    size_t idx = stx::find_if(parent->children, [this](const auto& ch) { return ch.get() == this; })
        - parent->children.begin();
    //currently we always sit it on top of the menu so that it doesn't overlap with topmenus/submenus
    ImVec2 pos = ctx.rootWin->InnerRect.Min; //PopupMenu pos
    ImVec2 mbmpos = cached_pos; //MenuBar item pos
    for (int i = (int)ctx.parents.size() - 2; i >= 0; --i) {
        if (dynamic_cast<MenuBar*>(ctx.parents[i])) {
            pos = mbmpos;
            break;
        }
        mbmpos = ctx.parents[i]->cached_pos;
    }

    //draw toolbox
    //no WindowFlags_StayOnTop
    const ImVec2 bsize{ 30, 0 };
    ImGui::SetNextWindowPos(pos, 0, vertical ? ImVec2{ 0, 1.f } : ImVec2{ 0, 1.f });
    ImGui::Begin("extra", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoNavInputs | ImGuiWindowFlags_NoSavedSettings);

    ImGui::BeginDisabled(!idx);
    if (ImGui::Button(vertical ? ICON_FA_ANGLE_UP : ICON_FA_ANGLE_LEFT, bsize)) {
        auto ptr = std::move(parent->children[idx]);
        parent->children.erase(parent->children.begin() + idx);
        parent->children.insert(parent->children.begin() + idx - 1, std::move(ptr));
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    if (ImGui::Button(vertical ? ICON_FA_PLUS ICON_FA_ANGLE_DOWN : ICON_FA_PLUS ICON_FA_ANGLE_RIGHT, bsize)) {
        parent->children.insert(parent->children.begin() + idx + 1, std::make_unique<MenuIt>(ctx));
        if (ctx.selected.size() == 1 && ctx.selected[0] == this)
            ctx.selected[0] = parent->children[idx + 1].get();
    }

    ImGui::SameLine();
    ImGui::BeginDisabled(children.size());
    if (ImGui::Button(vertical ? ICON_FA_PLUS ICON_FA_ANGLE_RIGHT : ICON_FA_PLUS ICON_FA_ANGLE_DOWN, bsize)) {
        children.push_back(std::make_unique<MenuIt>(ctx));
        if (ctx.selected.size() == 1 && ctx.selected[0] == this)
            ctx.selected[0] = children[0].get();
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    ImGui::BeginDisabled(idx + 1 == parent->children.size());
    if (ImGui::Button(vertical ? ICON_FA_ANGLE_DOWN : ICON_FA_ANGLE_RIGHT, bsize)) {
        auto ptr = std::move(parent->children[idx]);
        parent->children.erase(parent->children.begin() + idx);
        parent->children.insert(parent->children.begin() + idx + 1, std::move(ptr));
    }
    ImGui::EndDisabled();

    ImGui::End();
}

void MenuIt::CalcSizeEx(ImVec2 p1, UIContext& ctx)
{
    assert(ctx.parents.back() == this);
    const UINode* par = ctx.parents[ctx.parents.size() - 2];
    bool mbm = dynamic_cast<const MenuBar*>(par);
    ImVec2 sp = ImGui::GetStyle().ItemSpacing;
    cached_pos = p1;
    const ImGuiMenuColumns* mc = &ImGui::GetCurrentWindow()->DC.MenuColumns;
    cached_pos.x += mc->OffsetLabel;
    cached_size = ImGui::CalcTextSize(label.display_string().c_str(), nullptr, true);
    cached_size.x += sp.x;
    if (mbm)
    {
        ++cached_pos.y;
        cached_size.y = ctx.rootWin->MenuBarHeight - 2;
    }
    else
    {
        if (separator)
            cached_pos.y += sp.y;
    }
}

void MenuIt::DoExport(std::ostream& os, UIContext& ctx)
{
    assert(ctx.parents.back() == this);
    const UINode* par = ctx.parents[ctx.parents.size() - 2];

    if (separator)
        os << ctx.ind << "ImGui::Separator();\n";

    if (children.size())
    {
        os << ctx.ind << "if (";
        if (icon.empty())
            os << "ImGui::BeginMenu(" << label.to_arg();
        else
            os << "ImGui::BeginMenuEx(" << label.to_arg() << ", " << icon.to_arg();
        os << "))\n" << ctx.ind << "{\n";
        ctx.ind_up();

        if (ctx.root->accEnable) {
            os << ctx.ind << CppGen::ACCESS_KIT << ".BeginMenu("
                << accLabel.to_arg() << ", " << accDescription.to_arg() << ");\n";
        }
        os << ctx.ind << "/// @separator\n\n";

        for (const auto& child : children)
            child->Export(os, ctx);

        os << ctx.ind << "/// @separator\n";
        if (ctx.root->accEnable)
            os << ctx.ind << CppGen::ACCESS_KIT << ".EndMenu();\n";
        os << ctx.ind << "ImGui::EndMenu();\n";
        ctx.ind_down();
        os << ctx.ind << "}\n";
    }
    else if (ownerDraw)
    {
        if (onChange.empty())
            PushError(ctx, "ownerDraw is set but Draw event is not assigned!");
        os << ctx.ind << onChange.to_arg() << ";\n";
    }
    else
    {
        bool ifstmt = !onChange.empty();
        os << ctx.ind;
        if (ifstmt)
            os << "if (";
        if (icon.empty())
            os << "ImGui::MenuItem(" << label.to_arg();
        else
            os << "ImGui::MenuItemEx(" << label.to_arg() << ", " << icon.to_arg();
        os << ", \"" << shortcut.display_string() << "\", ";
        if (checked.is_reference())
            os << "&" << checked.to_arg();
        else if (!checked.empty())
            os << checked.to_arg();
        else
            os << "false";
        os << ")";
        //ImGui::Shortcut is exported in ExportShortcut pass

        if (ifstmt) {
            os << ")\n";
            ctx.ind_up();
            os << ctx.ind << onChange.to_arg() << ";\n";
            ctx.ind_down();
        }
        else
            os << ";\n";

        if (ctx.root->accEnable) {
            os << ctx.ind << CppGen::ACCESS_KIT << ".SetItem(" << accRole.to_arg() << ", "
                << GetAccLabel().to_arg() << ", " << accDescription.to_arg();
            if (!checked.empty())
                os << ", " << checked.to_arg();
            os << ");\n";
        }
    }
}

//As of now ImGui still doesn't process shortcuts in unopened menus so
//separate Shortcut pass is needed
void MenuIt::ExportShortcut(std::ostream& os, UIContext& ctx)
{
    if (shortcut.empty() || ownerDraw)
        return;

    os << ctx.ind << "if (";
    if (!disabled.empty())
        os << "!(" << disabled.to_arg() << ") && ";
    //force RouteGlobal otherwise it won't get fired when menu popup is open
    os << "ImGui::Shortcut(" << shortcut.to_arg() << "))\n";
    ctx.ind_up();
    if (!onChange.empty())
        os << ctx.ind << onChange.to_arg() << "();\n";
    else
        os << ctx.ind << ";\n";
    ctx.ind_down();
}

void MenuIt::ExportAllShortcuts(std::ostream& os, UIContext& ctx)
{
    ExportShortcut(os, ctx);

    for (const auto& child : children)
    {
        auto* it = dynamic_cast<MenuIt*>(child.get());
        if (it)
            it->ExportAllShortcuts(os, ctx);
    }
}

void MenuIt::DoImport(const cpp::stmt_iterator& sit, UIContext& ctx)
{
    if (sit->kind == cpp::IfCallBlock && sit->callee == "ImGui::BeginPopup")
    {
        PushError(ctx, "ContextMenu protocol changed. Please replace top level \"@ MenuIt\" tags with \"@ ContextMenu\" tags manually", sit.get_line());
    }
    else if ((sit->kind == cpp::CallExpr || sit->kind == cpp::IfCallThenCall) &&
        (sit->callee == "ImGui::MenuItem" || sit->callee == "ImGui::MenuItemEx"))
    {
        bool ex = sit->callee == "ImGui::MenuItemEx";
        if (sit->params.size())
            label.set_from_arg(sit->params[0]);
        if (sit->params.size() >= 2 && ex)
            icon.set_from_arg(sit->params[1]);
        if (sit->params.size() >= 2+ex && cpp::is_cstr(sit->params[1+ex]))
            *shortcut.access() = sit->params[1+ex].substr(1, sit->params[1+ex].size() - 2);
        if (sit->params.size() >= 3+ex) {
            bool amp = !sit->params[2+ex].compare(0, 1, "&");
            checked.set_from_arg(sit->params[2+ex].substr(amp));
            if (checked.has_value() && !checked.value())
                checked.set_from_arg("");
        }

        if (sit->kind == cpp::IfCallThenCall)
            onChange.set_from_arg(sit->callee2);
    }
    else if (sit->kind == cpp::IfCallBlock && sit->callee == "ImGui::BeginMenu")
    {
        if (sit->params.size())
            label.set_from_arg(sit->params[0]);
    }
    else if (sit->kind == cpp::CallExpr && sit->callee == "ImGui::Separator")
    {
        separator = true;
    }
    else if (sit->kind == cpp::CallExpr && sit->callee.compare(0, 7, "ImGui::"))
    {
        ownerDraw = true;
        onChange.set_from_arg(sit->callee);
    }
}

std::vector<UINode::Prop>
MenuIt::Properties()
{
    auto props = Widget::Properties();
    InsertProps(props, PropCat::Behavior, {
        { "ownerDraw", &ownerDraw },
        { "label", &label },
        { "icon", &icon },
        { "shortcut", &shortcut },
        { "separator", &separator },
        });
    InsertProps(props, PropCat::Bindings, {
        { "checked##1", &checked },
        });
    return props;
}

bool MenuIt::PropertyUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    int fl;
    if (cat == PropCat::Behavior) {
        switch (i) {
        case 0:
            ImGui::Text("ownerDraw");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = ownerDraw != Defaults().ownerDraw ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&ownerDraw, fl, ctx);
            break;
        case 1:
            ImGui::BeginDisabled(ownerDraw);
            ImGui::Text("label");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputBindable(&label, InputBindable_Modified, ctx);
            ImGui::EndDisabled();
            break;
        case 2:
            ImGui::BeginDisabled(ownerDraw);
            ImGui::Text("icon");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            changed = InputDirectVal(&icon, InputDirectVal_Modified, ctx);
            ImGui::EndDisabled();
            break;
        case 3:
            ImGui::BeginDisabled(ownerDraw || children.size());
            ImGui::Text("shortcut");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = shortcut.empty() ? 0 : InputDirectVal_Modified;
            changed = InputDirectVal(&shortcut, fl, ctx);
            ImGui::EndDisabled();
            break;
        case 4:
            ImGui::Text("separator");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = separator != Defaults().separator ? InputDirectVal_Modified : 0;
            changed = InputDirectVal(&separator, fl, ctx);
            break;
        }
    }
    else if (cat == PropCat::Bindings) {
        switch (i) {
        case 0:
            ImGui::BeginDisabled(ownerDraw || children.size());
            ImGui::Text("checked");
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-ImGui::GetFrameHeight());
            fl = checked != Defaults().checked ? InputBindable_Modified : 0;
            changed = InputBindable(&checked, InputBindable_ShowVariables | InputBindable_ShowNone | fl, ctx);
            ImGui::SameLine(0, 0);
            changed |= BindingButton("checked", &checked, ctx);
            ImGui::EndDisabled();
            break;
        }
    }
    else {
        return Widget::PropertyUI(cat, i, ctx);
    }
    return changed;
}

std::vector<UINode::Prop>
MenuIt::Events()
{
    auto props = Widget::Events();
    InsertProps(props, PropCat::ItemEx, {
        { "change", &onChange },
        });
    return props;
}

bool MenuIt::EventUI(PropCat cat, int i, UIContext& ctx)
{
    bool changed = false;
    if (cat == PropCat::ItemEx) {
        switch (i) {
        case 0: {
            ImGui::BeginDisabled(children.size());
            std::string name = ownerDraw ? "Draw" : "Change";
            ImGui::Text("%s", name.c_str());
            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-1);
            changed = InputEvent(GetTypeName() + "_" + name, &onChange, 0, ctx);
            ImGui::EndDisabled();
            break;
        }}
    }
    else {
        return Widget::EventUI(cat, i, ctx);
    }
    return changed;
}
