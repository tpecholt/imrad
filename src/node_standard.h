#pragma once
#include <vector>
#include <memory>
#include <optional>
#include <imgui.h>
#include <IconsFontAwesome6.h>
#include "uicontext.h"
#include "binding_property.h"
#include "imrad.h"

extern const float DEFAULT_ITEM_WIDTH;
extern const float DEFAULT_MIN_WIDTH;

struct PreparedString
{
    ImGuiWindow* window = nullptr;
    std::string label;
    ImVec2 pos;
    float textBaseOffset = 0;
    std::vector<std::pair<size_t, size_t>> fmtArgs;
    bool error = false;
};
PreparedString PrepareString(std::string_view s, bool limitLength = true);

#define DRAW_STR(a) PrepareString(a.display_string()).label.c_str()

void DrawTextArgs(const PreparedString& ps, UIContext& ctx, const ImVec2& offset = { 0, 0 }, const ImVec2& size = { 0, 0 }, const ImVec2& align = { 0, 0 });

void TreeNodeProp(const char* name, ImFont* font, const std::string& label, std::function<void()> f);

void TextFontInfo(const bindable<font_name_t>& fontName, const bindable<float>& fontSize, bool changed, UIContext& ctx);

//----------------------------------------------------------

struct Widget;

enum class PropCat
{
    Accessibility, Appearance, Behavior, Bindings, Common, Layout,
    Window, Item, ItemEx, DragDrop
};

struct UINode
{
    struct Prop {
        std::string_view name;
        property_base* property;
        PropCat category;
        int index = -1;
    };
    enum SnapOptions {
        SnapSides = 0x1,
        SnapInterior = 0x2,
        SnapItemInterior = 0x4,
        SnapGrandparentClip = 0x8,
        NoAccessibility = 0x100,
        NoAccLabel = 0x200,
        NoAccRole = 0x400,
        NoCommon = 0x800,
        NoContextMenu = 0x1000,
        NoOverlayPos = 0x2000,
        HasSizeX = 0x4000,
        HasSizeY = 0x8000,
        SizerOwner = 0x10000,
        CustomSizerAdd = 0x20000,
    };

    UINode() {}
    UINode(const UINode&) {} //shallow copy
    virtual ~UINode() {}
    virtual void Draw(UIContext& ctx) = 0;
    virtual void DrawTools(UIContext& ctx) = 0;
    virtual void TreeUI(UIContext& ctx) = 0;
    virtual auto Properties()->std::vector<Prop> = 0;
    virtual auto Events()->std::vector<Prop> = 0;
    virtual bool PropertyUI(PropCat cat, int i, UIContext& ctx) = 0;
    virtual bool EventUI(PropCat cat, int i, UIContext& ctx) = 0;
    virtual void Export(std::ostream&, UIContext& ctx) = 0;
    virtual void Import(cpp::stmt_iterator& sit, UIContext& ctx) = 0;
    virtual int Behavior() = 0;
    virtual int ColumnCount(UIContext& ctx) = 0;
    virtual const UINode& Defaults() = 0;

    void DrawInteriorRect(UIContext& ctx);
    void DrawSnap(UIContext& ctx);
    auto UsedFieldVars() -> std::vector<std::string>;
    void RenameFieldVars(std::string_view oldn, std::string_view newn, const property_base* exclusion = {});
    auto FindChild(const UINode*) -> std::optional<std::pair<UINode*, int>>;
    auto FindInRect(const ImRad::Rect& r) -> std::vector<UINode*>;
    auto GetAllChildren() -> std::vector<UINode*>;
    void CloneChildrenFrom(const UINode& node, UIContext& ctx);
    void ResetLayout();
    virtual auto GetTypeName()->std::string;
    auto GetLayoutPrefix(UIContext& ctx)->std::string;
    void PushError(UIContext& ctx, const std::string& err, int line = -1);
    static void InsertProps(std::vector<UINode::Prop>& props, PropCat cat, std::initializer_list<std::pair<const char*, property_base*>> data);

    struct child_iterator;

    ImVec2 cached_pos;
    ImVec2 cached_size;
    std::vector<std::unique_ptr<Widget>> children;
    std::vector<ImRad::VBox> vbox;
    std::vector<ImRad::HBox> hbox;
};

//to iterate children matching a filter e.g. free-positioned or not
struct UINode::child_iterator
{
    using children_type = std::vector<std::unique_ptr<Widget>>;

    struct iter
    {
        iter();
        iter(children_type& ch, bool freePos);
        iter& operator++ ();
        iter operator++ (int);
        bool operator== (const iter& it) const;
        bool operator!= (const iter& it) const;
        children_type::value_type& operator* ();
        const children_type::value_type& operator* () const;
        size_t index() const;

    private:
        bool end() const;
        bool valid() const;

        size_t idx;
        children_type* children;
        bool freePos;
    };

    child_iterator(children_type& children, bool freePos);
    iter begin() const;
    iter end() const;
    explicit operator bool() const;

private:
    children_type& children;
    bool freePos;
};

//--------------------------------------------------------------------

struct Widget : UINode
{
    struct Layout
    {
        enum { Topmost = 0x1, Leftmost = 0x2, Bottommost = 0x4, HLayout = 0x10, VLayout = 0x20 };
        int flags = 0;
        int colId = 0;
        int rowId = 0;
        UINode* parent = nullptr;
        Widget* next = nullptr;
    };

    direct_val<bool> sameLine = false;
    direct_val<int> nextColumn = 0;
    bindable<dimension_t> size_x = 0;
    bindable<dimension_t> size_y = 0;
    bindable<bool> visible;
    bindable<bool> disabled;
    bindable<std::string> tooltip = "";
    direct_val<std::string> contextMenu = "";
    direct_val<ImGuiMouseCursor_> cursor = ImGuiMouseCursor_Arrow;
    direct_val<bool> tabStop = true;
    direct_val<bool> initialFocus = false;
    bindable<bool> forceFocus;
    direct_val<ImRad::Alignment> hasPos = ImRad::AlignNone;
    bindable<dimension_t> pos_x = 0;
    bindable<dimension_t> pos_y = 0;
    direct_val<int> indent = 0;
    direct_val<int> spacing = 0;
    direct_val<bool> allowOverlap = false;
    bindable<std::string> accLabel;
    bindable<std::string> accDescription;
    direct_val<accesskit_role> accRole = ACCESSKIT_ROLE_UNKNOWN;

    //not shown by default
    data_loop itemCount;
    field_ref<ImGuiSelectionBasicStorage> mssel;
    direct_val<ImGuiMultiSelectFlags_> msflags;
    bindable<font_name_t> style_fontName;
    bindable<float> style_fontSize; //scaled by style.FontScaleDpi
    bindable<color_t> style_text;
    bindable<color_t> style_frameBg;
    bindable<color_t> style_border;
    bindable<color_t> style_button;
    bindable<color_t> style_buttonHovered;
    bindable<color_t> style_buttonActive;
    direct_val<pzdimension_t> style_frameRounding;
    direct_val<pzdimension2_t> style_framePadding;
    direct_val<pzdimension_t> style_frameBorderSize;
    direct_val<pzdimension2_t> style_interiorPadding;

    event<> onItemClicked;
    event<> onItemDoubleClicked;
    event<> onItemHovered;
    event<> onItemFocused;
    event<> onItemActive;
    event<> onItemActivated;
    event<> onItemDeactivated;
    event<> onItemDeactivatedAfterEdit;
    event<> onItemContextMenuClicked;
    event<> onItemLongPressed; //not shown by default
    event<> onDragDropSource;
    event<> onDragDropSourceLongPressed;
    event<> onDragDropTarget;

    std::string userCodeBefore, userCodeAfter;

    static std::unique_ptr<Widget> Create(const std::string& s, UIContext& ctx);
    static float GetScaledMinWidth(UIContext& ctx);

    Widget();
    void Draw(UIContext& ctx);
    void DrawTools(UIContext& ctx);
    void Export(std::ostream& os, UIContext& ctx);
    void Import(cpp::stmt_iterator& sit, UIContext& ctx);
    auto Properties() -> std::vector<Prop>;
    auto Events() -> std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    void TreeUI(UIContext& ctx);
    bool EventUI(PropCat, int, UIContext& ctx);
    int Behavior();
    int ColumnCount(UIContext& ctx) { return 0; }
    const Widget& Defaults() = 0;
    Layout GetLayout(UIContext& ctx);
    Layout DoGetLayout(UIContext& ctx, UINode* fromParent, int* nrows, bool* hasVLayout);
    void TextFontInfo(UIContext& ctx);
    virtual std::unique_ptr<Widget> Clone(UIContext& ctx) = 0;
    virtual ImDrawList* DoDraw(UIContext& ctx) = 0;
    virtual void DoDrawTools(UIContext& ctx) {}
    virtual void DoExport(std::ostream& os, UIContext& ctx) = 0;
    virtual void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx) = 0;
    virtual void CalcSizeEx(ImVec2 p1, UIContext& ctx);
    virtual const char* GetIcon() { return ""; }
    virtual bool IsTranslated() { return false; }
    virtual property_base& GetAccLabel();
};

struct Spacer : Widget
{
    Spacer(UIContext&);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    void DoExport(std::ostream&, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior() { return Widget::Behavior() | HasSizeX | HasSizeY | NoAccessibility; }
    bool IsTranslated() { return true; }
    const char* GetIcon() { return ICON_FA_LEFT_RIGHT; }
    const Spacer& Defaults() { static Spacer var(UIContext::Defaults()); return var; }
};

struct Separator : Widget
{
    bindable<std::string> label;
    direct_val<ImRad::Alignment> style_alignment = ImRad::AlignLeft;
    direct_val<pzdimension_t> style_thickness;
    direct_val<bool> style_outerPadding = true;

    Separator(UIContext&);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    int Behavior() { return Widget::Behavior() | NoAccessibility; }
    ImDrawList* DoDraw(UIContext& ctx);
    void CalcSizeEx(ImVec2 p1, UIContext& ctx);
    auto Properties()->std::vector<Prop>;
    bool PropertyUI(PropCat, int, UIContext& ctx);
    void DoExport(std::ostream&, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    bool IsTranslated() { return label.has_tr() || label.has_single_variable(); }
    const char* GetIcon() { return ICON_FA_MINUS; }
    const Separator& Defaults() { static Separator var(UIContext::Defaults()); return var; }
};

struct Text : Widget
{
    bindable<std::string> text = "text";
    direct_val<ImRad::Alignment> horizAlignment = ImRad::AlignNone;
    direct_val<bool> alignToFrame = false;
    direct_val<bool> wrap = false;
    direct_val<bool> link = false;
    event<> onChange;

    Text(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties() ->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat, int, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior();
    void CalcSizeEx(ImVec2 p1, UIContext& ctx);
    bool IsTranslated() { return text.has_tr() || text.has_single_variable(); }
    const char* GetIcon() { return ICON_FA_FONT; }
    const Text& Defaults() { static Text var(UIContext::Defaults()); return var; }
};

struct Selectable : Widget
{
    bindable<std::string> label = "label";
    direct_val<ImGuiSelectableFlags_> flags = ImGuiSelectableFlags_NoAutoClosePopups;
    direct_val<ImRad::Alignment> horizAlignment = ImRad::AlignLeft;
    direct_val<ImRad::Alignment> vertAlignment = ImRad::AlignTop;
    direct_val<bool> alignToFrame = false;
    direct_val<bool> staticOnly = false;
    direct_val<ImRad::ModalResult> modalResult = ImRad::None;
    direct_val<bool> multiSelected = false;
    bindable<bool> selected = false;
    bindable<color_t> style_header;
    event<> onChange;

    Selectable(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties() ->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat cat, int, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    void CalcSizeEx(ImVec2 p1, UIContext& ctx);
    int Behavior() { return Widget::Behavior() | HasSizeX | HasSizeY | SnapItemInterior | NoAccLabel; }
    bool IsTranslated() { return label.has_tr() || label.has_single_variable() || label.empty(); }
    const char* GetIcon() { return ICON_FA_AUDIO_DESCRIPTION; }
    const Selectable& Defaults() { static Selectable var(UIContext::Defaults()); return var; }
};

struct Button : Widget
{
    bindable<std::string> label = "OK";
    direct_val<ImGuiDir> arrowDir = ImGuiDir_None;
    direct_val<bool> small = false;
    direct_val<ImRad::ModalResult> modalResult = ImRad::None;
    direct_val<shortcut_t> shortcut = "";
    direct_val<std::string> dropDownMenu = "";
    direct_val<ImRad::PopupPositionPolicy_> dropDownPolicy = ImRad::PopupPositionPolicy_Default;
    event<> onChange;

    Button(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties() ->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events() ->std::vector<Prop>;
    bool EventUI(PropCat cat, int, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior();
    bool IsTranslated() { return label.has_tr() || label.has_single_variable(); }
    const char* GetIcon() { return ICON_FA_CIRCLE_PLAY; }
    const Button& Defaults() { static Button var(UIContext::Defaults()); return var; }
};

struct CheckBox : Widget
{
    bindable<std::string> label = "label";
    bindable<bool> checked;
    bindable<color_t> style_check;
    event<> onChange;

    CheckBox(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    int Behavior() { return Widget::Behavior() | NoAccLabel; }
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties() ->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    bool IsTranslated() { return label.has_tr() || label.has_single_variable(); }
    const char* GetIcon() { return ICON_FA_SQUARE_CHECK; }
    const CheckBox& Defaults() { static CheckBox var(UIContext::Defaults()); return var; }
};

struct RadioButton : Widget
{
    bindable<std::string> label = "label";
    direct_val<int> valueID = 0;
    bindable<color_t> style_check;
    bindable<int> value;
    event<> onChange;

    RadioButton(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    int Behavior() { return Widget::Behavior() | NoAccLabel; }
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties() ->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    bool IsTranslated() { return label.has_tr() || label.has_single_variable(); }
    const char* GetIcon() { return ICON_FA_CIRCLE_DOT; }
    const RadioButton& Defaults() { static RadioButton var(UIContext::Defaults()); return var; }
};

struct Input : Widget
{
    bindable<> value;
    direct_val<std::string> label = "";
    direct_val<int, true> type = 0;
    bindable<std::string> hint = "";
    direct_val<int> imeType = ImRad::ImeText;
    direct_val<float> step = 1;
    direct_val<std::string> format = "%.3f";
    direct_val<ImGuiInputTextFlags_> flags;
    bindable<color_t> style_textCursor;
    bindable<color_t> style_popupBg;
    direct_val<pzdimension_t> style_popupSpacing;
    bindable<dimension_t> style_popupHeight = 100;
    event<> onChange;
    event<> onImeAction;
    event<> onDrawSuggestions;
    event<int(ImGuiInputTextCallbackData&)> onCallback;

    static direct_val<ImRad::ImeType> _imeClass;
    static direct_val<ImRad::ImeType> _imeAction;

    Input(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties() ->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior();
    bool IsTranslated();
    const char* GetIcon() { return "|a_|"; }
    const Input& Defaults() { static Input var(UIContext::Defaults()); return var; }
};

struct Combo : Widget
{
    direct_val<std::string> label = "";
    bindable<> value; //don't use bindable<string> that would force format style edit
    bindable<std::vector<std::string>> items;
    direct_val<ImGuiComboFlags_> flags;
    event<> onChange;
    event<> onDrawItems;

    Combo(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties() ->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior() { return Widget::Behavior() | HasSizeX; }
    bool IsTranslated();
    const char* GetIcon() { return ICON_FA_SQUARE_CARET_DOWN; }
    const Combo& Defaults() { static Combo var(UIContext::Defaults()); return var; }
};

struct Slider : Widget
{
    direct_val<ImGuiSliderFlags_> flags;
    direct_val<std::string> label = "";
    bindable<> value;
    direct_val<int, true> type = 0;
    direct_val<float> min = 0;
    direct_val<float> max = 1;
    direct_val<std::string> format = "";
    event<> onChange;

    Slider(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties()->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior() { return Widget::Behavior() | HasSizeX; }
    bool IsTranslated() { return label.empty(); }
    const char* GetIcon() { return ICON_FA_SLIDERS; }
    const Slider& Defaults() { static Slider var(UIContext::Defaults()); return var; }
};

struct ProgressBar : Widget
{
    direct_val<bool> indicator = true;
    bindable<float> value;
    bindable<color_t> style_color;

    ProgressBar(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties()->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior() { return Widget::Behavior() | HasSizeX | HasSizeY; }
    bool IsTranslated() { return true; }
    const char* GetIcon() { return ICON_FA_BATTERY_HALF; }
    const ProgressBar& Defaults() { static ProgressBar var(UIContext::Defaults()); return var; }
};

struct ColorEdit : Widget
{
    bindable<> value;
    direct_val<std::string> label = "";
    direct_val<std::string> type = "color3";
    direct_val<ImGuiColorEditFlags_> flags;
    event<> onChange;

    ColorEdit(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties()->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior() { return Widget::Behavior() | HasSizeX; }
    bool IsTranslated() { return label.empty(); }
    const char* GetIcon() { return ICON_FA_CIRCLE_HALF_STROKE; }
    const ColorEdit& Defaults() { static ColorEdit var(UIContext::Defaults()); return var; }
};

struct Image : Widget
{
    bindable<std::string> fileName = "";
    bindable<ImRad::Texture> texture;
    enum StretchPolicy { None, Scale, FitIn, FitOut };
    direct_val<StretchPolicy> stretchPolicy = Scale;
    direct_val<pzdimension_t> style_imageBorderSize;
    direct_val<pzdimension_t> style_imageRounding;
    std::string absoluteFileName;
    ImRad::Texture tex;

    Image(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties()->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    void RefreshTexture(UIContext& ctx);
    bool PickFileName(UIContext& ctx);
    int Behavior() { return Widget::Behavior() | HasSizeX | HasSizeY; }
    bool IsTranslated() { return true; }
    const char* GetIcon() { return ICON_FA_IMAGE; }
    const Image& Defaults() { static Image var(UIContext::Defaults()); return var; }
    std::string FindPath(const std::string& url, UIContext& ctx, std::string* rname = nullptr);
};

struct CustomWidget : Widget
{
    bindable<std::string> label;
    event<void(const ImRad::CustomWidgetArgs&)> onDraw;

    CustomWidget(UIContext& ctx);
    auto Clone(UIContext& ctx)->std::unique_ptr<Widget>;
    ImDrawList* DoDraw(UIContext& ctx);
    auto Properties()->std::vector<Prop>;
    bool PropertyUI(PropCat cat, int i, UIContext& ctx);
    auto Events()->std::vector<Prop>;
    bool EventUI(PropCat cat, int i, UIContext& ctx);
    void DoExport(std::ostream& os, UIContext& ctx);
    void DoImport(const cpp::stmt_iterator& sit, UIContext& ctx);
    int Behavior() { return Widget::Behavior() | HasSizeX | HasSizeY; }
    bool IsTranslated() { return true; }
    const char* GetIcon() { return ICON_FA_EXPAND; }
    const CustomWidget& Defaults() { static CustomWidget var(UIContext::Defaults()); return var; }
};
