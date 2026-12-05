#pragma once
#include "node_standard.h"

struct TopWindow : UINode
{
    enum Kind { MainWindow_GLFW, Window, Popup, ModalPopup, Activity };
    enum Placement { None, Left, Right, Top, Bottom, Center, Maximize };
    enum Animation { NoAnimation, SlideFromLeft, SlideFromRight, SlideFromTop, SlideFromBottom, SlideHoriz, SlideVert, FadeIn };

    struct StyleCounters { int nvars = 0, ncolors = 0, nfonts = 0, invscroll = 0; };

    direct_val<ImGuiWindowFlags_> flags = 0;
    direct_val<Kind> kind = Window;
    bindable<std::string> title = "title";
    direct_val<bool> scrollWhenDragging = false;
    bindable<dimension_t> size_x = 640.f;
    bindable<dimension_t> size_y = 480.f;
    bindable<dimension_t> minSize_x = 0;
    bindable<dimension_t> minSize_y = 0;
    bindable<font_name_t> style_fontName;
    bindable<float> style_fontSize; //scaled by style.FontScaleDpi
    direct_val<pzdimension2_t> style_padding;
    direct_val<pzdimension2_t> style_spacing;
    direct_val<pzdimension2_t> style_innerSpacing;
    direct_val<pzdimension_t> style_borderSize;
    direct_val<pzdimension_t> style_rounding;
    direct_val<pzdimension_t> style_scrollbarSize;
    direct_val<pzdimension2_t> style_titlePadding;
    direct_val<pzdimension2_t> style_placementGap;
    bindable<color_t> style_bg;
    bindable<color_t> style_menuBg;
    direct_val<Placement> placement = None;
    direct_val<bool> closeOnEscape = false;
    direct_val<Animation> animation = None;
    direct_val<int> animOrder = 0;
    direct_val<bool> animAllowDragging = false;
    direct_val<bool> initialActivity = false;
    direct_val<bool> accEnable = false;
    bindable<std::string> accDescription;
    direct_val<accesskit_role> accRole = ACCESSKIT_ROLE_UNKNOWN;

    event<> onBackButton;
    event<> onWindowAppearing;

    std::string userCodeBefore, userCodeAfter, userCodeMid;

    TopWindow(UIContext& ctx);
    auto Clone(UIContext& ctx) -> std::unique_ptr<TopWindow>;
    void Draw(UIContext& ctx);
    void DrawTools(UIContext& ctx) {}
    void TreeUI(UIContext& ctx);
    bool EventUI(PropCat, int, UIContext& ctx);
    auto Properties() ->std::vector<Prop>;
    auto Events() ->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    void Export(std::ostream& os, UIContext& ctx);
    auto ExportStyle(std::ostream& os, bool body, UIContext& ctx) -> StyleCounters;
    void Import(cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior() { return SnapInterior | SizerOwner; }
    int ColumnCount(UIContext& ctx) { return 0; }
    std::string GetTypeName() { return "Window"; }
    bool IsTranslated();
    std::string GetAccLabel();
    bool HasVLayout();
    const TopWindow& Defaults() { static TopWindow node(UIContext::Defaults()); return node; }
};

