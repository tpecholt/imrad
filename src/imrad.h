/*
imrad.h - ImRAD support library for generated sources

This file contains both the interface and implementation.

Define this:
   #define IMRAD_H_IMPLEMENTATION
before you include this file in *one* C++ file to create implementation.
*/

#ifndef IMRAD_H_INTERFACE
#define IMRAD_H_INTERFACE

#include <cstdint>
#include <string>
#include <vector>
#include <functional> //ModalPopup callback
#include <type_traits> //FormatFallback
#include <map>
#include <unordered_map> //AccessKit
#include <variant> //AccessKit
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h> //ImGui::Input(string)

#ifdef _MSVC_LANG
// in MSVC __cplusplus is not reilable unless /Zc:__cplusplus is given
#define CPLUSPLUS _MSVC_LANG
#else
#define CPLUSPLUS __cplusplus
#endif

#ifdef IMRAD_WITH_FMT
#include <fmt/format.h>
#elif CPLUSPLUS >= 202002L && __has_include(<format>)
#include <format>
#endif

#ifdef IMRAD_WITH_ACCESS_KIT
#include <accesskit.h>
#else
// Generated code with accessibility should still compile without IMRAD_WITH_ACCESS_KIT
// Define basic types used in struct AccessKit here

using accesskit_node_id = uint64_t;

enum accesskit_action {
    ACCESSKIT_ACTION_CLICK,
    ACCESSKIT_ACTION_FOCUS,
    ACCESSKIT_ACTION_BLUR,
    ACCESSKIT_ACTION_COLLAPSE,
    ACCESSKIT_ACTION_EXPAND,
    ACCESSKIT_ACTION_CUSTOM_ACTION,
    ACCESSKIT_ACTION_DECREMENT,
    ACCESSKIT_ACTION_INCREMENT,
    ACCESSKIT_ACTION_HIDE_TOOLTIP,
    ACCESSKIT_ACTION_SHOW_TOOLTIP,
    ACCESSKIT_ACTION_REPLACE_SELECTED_TEXT,
    ACCESSKIT_ACTION_SCROLL_DOWN,
    ACCESSKIT_ACTION_SCROLL_LEFT,
    ACCESSKIT_ACTION_SCROLL_RIGHT,
    ACCESSKIT_ACTION_SCROLL_UP,
    ACCESSKIT_ACTION_SCROLL_INTO_VIEW,
    ACCESSKIT_ACTION_SCROLL_TO_POINT,
    ACCESSKIT_ACTION_SET_SCROLL_OFFSET,
    ACCESSKIT_ACTION_SET_TEXT_SELECTION,
    ACCESSKIT_ACTION_SET_SEQUENTIAL_FOCUS_NAVIGATION_STARTING_POINT,
    ACCESSKIT_ACTION_SET_VALUE,
    ACCESSKIT_ACTION_SHOW_CONTEXT_MENU,
};

enum accesskit_role {
    ACCESSKIT_ROLE_UNKNOWN,
    ACCESSKIT_ROLE_TEXT_RUN,
    ACCESSKIT_ROLE_CELL,
    ACCESSKIT_ROLE_LABEL,
    ACCESSKIT_ROLE_IMAGE,
    ACCESSKIT_ROLE_LINK,
    ACCESSKIT_ROLE_ROW,
    ACCESSKIT_ROLE_LIST_ITEM,
    ACCESSKIT_ROLE_LIST_MARKER,
    ACCESSKIT_ROLE_TREE_ITEM,
    ACCESSKIT_ROLE_LIST_BOX_OPTION,
    ACCESSKIT_ROLE_MENU_ITEM,
    ACCESSKIT_ROLE_MENU_LIST_OPTION,
    ACCESSKIT_ROLE_PARAGRAPH,
    ACCESSKIT_ROLE_GENERIC_CONTAINER,
    ACCESSKIT_ROLE_CHECK_BOX,
    ACCESSKIT_ROLE_RADIO_BUTTON,
    ACCESSKIT_ROLE_TEXT_INPUT,
    ACCESSKIT_ROLE_BUTTON,
    ACCESSKIT_ROLE_DEFAULT_BUTTON,
    ACCESSKIT_ROLE_PANE,
    ACCESSKIT_ROLE_ROW_HEADER,
    ACCESSKIT_ROLE_COLUMN_HEADER,
    ACCESSKIT_ROLE_ROW_GROUP,
    ACCESSKIT_ROLE_LIST,
    ACCESSKIT_ROLE_TABLE,
    ACCESSKIT_ROLE_LAYOUT_TABLE_CELL,
    ACCESSKIT_ROLE_LAYOUT_TABLE_ROW,
    ACCESSKIT_ROLE_LAYOUT_TABLE,
    ACCESSKIT_ROLE_SWITCH,
    ACCESSKIT_ROLE_MENU,
    ACCESSKIT_ROLE_MULTILINE_TEXT_INPUT,
    ACCESSKIT_ROLE_SEARCH_INPUT,
    ACCESSKIT_ROLE_DATE_INPUT,
    ACCESSKIT_ROLE_DATE_TIME_INPUT,
    ACCESSKIT_ROLE_WEEK_INPUT,
    ACCESSKIT_ROLE_MONTH_INPUT,
    ACCESSKIT_ROLE_TIME_INPUT,
    ACCESSKIT_ROLE_EMAIL_INPUT,
    ACCESSKIT_ROLE_NUMBER_INPUT,
    ACCESSKIT_ROLE_PASSWORD_INPUT,
    ACCESSKIT_ROLE_PHONE_NUMBER_INPUT,
    ACCESSKIT_ROLE_URL_INPUT,
    ACCESSKIT_ROLE_ABBR,
    ACCESSKIT_ROLE_ALERT,
    ACCESSKIT_ROLE_ALERT_DIALOG,
    ACCESSKIT_ROLE_APPLICATION,
    ACCESSKIT_ROLE_ARTICLE,
    ACCESSKIT_ROLE_AUDIO,
    ACCESSKIT_ROLE_BANNER,
    ACCESSKIT_ROLE_BLOCKQUOTE,
    ACCESSKIT_ROLE_CANVAS,
    ACCESSKIT_ROLE_CAPTION,
    ACCESSKIT_ROLE_CARET,
    ACCESSKIT_ROLE_CODE,
    ACCESSKIT_ROLE_COLOR_WELL,
    ACCESSKIT_ROLE_COMBO_BOX,
    ACCESSKIT_ROLE_EDITABLE_COMBO_BOX,
    ACCESSKIT_ROLE_COMPLEMENTARY,
    ACCESSKIT_ROLE_COMMENT,
    ACCESSKIT_ROLE_CONTENT_DELETION,
    ACCESSKIT_ROLE_CONTENT_INSERTION,
    ACCESSKIT_ROLE_CONTENT_INFO,
    ACCESSKIT_ROLE_DEFINITION,
    ACCESSKIT_ROLE_DESCRIPTION_LIST,
    ACCESSKIT_ROLE_DETAILS,
    ACCESSKIT_ROLE_DIALOG,
    ACCESSKIT_ROLE_DISCLOSURE_TRIANGLE,
    ACCESSKIT_ROLE_DOCUMENT,
    ACCESSKIT_ROLE_EMBEDDED_OBJECT,
    ACCESSKIT_ROLE_EMPHASIS,
    ACCESSKIT_ROLE_FEED,
    ACCESSKIT_ROLE_FIGURE_CAPTION,
    ACCESSKIT_ROLE_FIGURE,
    ACCESSKIT_ROLE_FOOTER,
    ACCESSKIT_ROLE_FORM,
    ACCESSKIT_ROLE_GRID,
    ACCESSKIT_ROLE_GRID_CELL,
    ACCESSKIT_ROLE_GROUP,
    ACCESSKIT_ROLE_HEADER,
    ACCESSKIT_ROLE_HEADING,
    ACCESSKIT_ROLE_IFRAME,
    ACCESSKIT_ROLE_IFRAME_PRESENTATIONAL,
    ACCESSKIT_ROLE_IME_CANDIDATE,
    ACCESSKIT_ROLE_KEYBOARD,
    ACCESSKIT_ROLE_LEGEND,
    ACCESSKIT_ROLE_LINE_BREAK,
    ACCESSKIT_ROLE_LIST_BOX,
    ACCESSKIT_ROLE_LOG,
    ACCESSKIT_ROLE_MAIN,
    ACCESSKIT_ROLE_MARK,
    ACCESSKIT_ROLE_MARQUEE,
    ACCESSKIT_ROLE_MATH,
    ACCESSKIT_ROLE_MENU_BAR,
    ACCESSKIT_ROLE_MENU_ITEM_CHECK_BOX,
    ACCESSKIT_ROLE_MENU_ITEM_RADIO,
    ACCESSKIT_ROLE_MENU_LIST_POPUP,
    ACCESSKIT_ROLE_METER,
    ACCESSKIT_ROLE_NAVIGATION,
    ACCESSKIT_ROLE_NOTE,
    ACCESSKIT_ROLE_PLUGIN_OBJECT,
    ACCESSKIT_ROLE_PROGRESS_INDICATOR,
    ACCESSKIT_ROLE_RADIO_GROUP,
    ACCESSKIT_ROLE_REGION,
    ACCESSKIT_ROLE_ROOT_WEB_AREA,
    ACCESSKIT_ROLE_RUBY,
    ACCESSKIT_ROLE_RUBY_ANNOTATION,
    ACCESSKIT_ROLE_SCROLL_BAR,
    ACCESSKIT_ROLE_SCROLL_VIEW,
    ACCESSKIT_ROLE_SEARCH,
    ACCESSKIT_ROLE_SECTION,
    ACCESSKIT_ROLE_SECTION_FOOTER,
    ACCESSKIT_ROLE_SECTION_HEADER,
    ACCESSKIT_ROLE_SLIDER,
    ACCESSKIT_ROLE_SPIN_BUTTON,
    ACCESSKIT_ROLE_SPLITTER,
    ACCESSKIT_ROLE_STATUS,
    ACCESSKIT_ROLE_STRONG,
    ACCESSKIT_ROLE_SUGGESTION,
    ACCESSKIT_ROLE_SVG_ROOT,
    ACCESSKIT_ROLE_TAB,
    ACCESSKIT_ROLE_TAB_LIST,
    ACCESSKIT_ROLE_TAB_PANEL,
    ACCESSKIT_ROLE_TERM,
    ACCESSKIT_ROLE_TIME,
    ACCESSKIT_ROLE_TIMER,
    ACCESSKIT_ROLE_TITLE_BAR,
    ACCESSKIT_ROLE_TOOLBAR,
    ACCESSKIT_ROLE_TOOLTIP,
    ACCESSKIT_ROLE_TREE,
    ACCESSKIT_ROLE_TREE_GRID,
    ACCESSKIT_ROLE_VIDEO,
    ACCESSKIT_ROLE_WEB_VIEW,
    ACCESSKIT_ROLE_WINDOW,
};

struct accesskit_node {};
struct accesskit_tree_update {};
struct accesskit_action_request {};
#endif

#ifdef ANDROID

// Implement asset loading externally likely by using AAssetManager
extern std::pair<void*, int> GetAndroidAsset(const char* filename);

#endif

#define IMRAD_INPUTTEXT_EVENT(clazz, member) \
    [](ImGuiInputTextCallbackData* data) { return ((clazz*)data->UserData)->member(*data); }, this

namespace ImRad
{

using Int2 = int[2];
using Int3 = int[3];
using Int4 = int[4];
using Float2 = float[2];
using Float3 = float[3];
using Float4 = float[4];
using Color3 = ImVec4;
using Color4 = ImVec4;

enum ModalResult {
    None = 0,
    Ok = 0x1,
    Cancel = 0x2,
    Yes = 0x4,
    No = 0x8,
    Abort = 0x10,
    Retry = 0x20,
    Ignore = 0x40,
    All = 0x80, //deprecated
    YesToAll = 0x80,
    NoToAll = 0x100,
    Apply = 0x200,
    Discard = 0x400,
    Help = 0x800,
    Reset = 0x1000,
};

enum Alignment {
    AlignNone = 0x0,
    AlignLeft = 0x1,
    AlignRight = 0x2,
    AlignHCenter = 0x4,
    AlignTop = 0x8,
    AlignBottom = 0x10,
    AlignVCenter = 0x20,
};

enum ImeType {
    ImeNone = 0,
    ImeText = 1,
    ImeNumber = 2,
    ImeDecimal = 3,
    ImePhone = 4,
    ImeEmail = 5,

    ImeActionDone = 0x100,
    ImeActionGo = 0x200,
    ImeActionNext = 0x300,
    ImeActionPrevious = 0x400,
    ImeActionSearch = 0x500,
    ImeActionSend = 0x600,
};

// from imgui_internal.h
struct Rect
{
    ImVec2      Min;    // Upper-left
    ImVec2      Max;    // Lower-right

    constexpr Rect() : Min(0.0f, 0.0f), Max(0.0f, 0.0f) {}
    constexpr Rect(const ImVec2& min, const ImVec2& max) : Min(min), Max(max) {}
    constexpr Rect(const ImVec4& v) : Min(v.x, v.y), Max(v.z, v.w) {}
    constexpr Rect(float x1, float y1, float x2, float y2) : Min(x1, y1), Max(x2, y2) {}

    ImVec2      GetCenter() const { return ImVec2((Min.x + Max.x) * 0.5f, (Min.y + Max.y) * 0.5f); }
    ImVec2      GetSize() const { return ImVec2(Max.x - Min.x, Max.y - Min.y); }
    float       GetWidth() const { return Max.x - Min.x; }
    float       GetHeight() const { return Max.y - Min.y; }
    float       GetArea() const { return (Max.x - Min.x) * (Max.y - Min.y); }
    ImVec2      GetTL() const { return Min; }                   // Top-left
    ImVec2      GetTR() const { return ImVec2(Max.x, Min.y); }  // Top-right
    ImVec2      GetBL() const { return ImVec2(Min.x, Max.y); }  // Bottom-left
    ImVec2      GetBR() const { return Max; }                   // Bottom-right
    bool        Contains(const ImVec2& p) const { return p.x >= Min.x && p.y >= Min.y && p.x < Max.x && p.y < Max.y; }
    bool        Contains(const Rect& r) const { return r.Min.x >= Min.x && r.Min.y >= Min.y && r.Max.x <= Max.x && r.Max.y <= Max.y; }
    bool        ContainsWithPad(const ImVec2& p, const ImVec2& pad) const { return p.x >= Min.x - pad.x && p.y >= Min.y - pad.y && p.x < Max.x + pad.x && p.y < Max.y + pad.y; }
    bool        Overlaps(const Rect& r) const { return r.Min.y <  Max.y && r.Max.y >  Min.y && r.Min.x <  Max.x && r.Max.x >  Min.x; }
    void        Add(const ImVec2& p) { if (Min.x > p.x)     Min.x = p.x;     if (Min.y > p.y)     Min.y = p.y;     if (Max.x < p.x)     Max.x = p.x;     if (Max.y < p.y)     Max.y = p.y; }
    void        Add(const Rect& r) { if (Min.x > r.Min.x) Min.x = r.Min.x; if (Min.y > r.Min.y) Min.y = r.Min.y; if (Max.x < r.Max.x) Max.x = r.Max.x; if (Max.y < r.Max.y) Max.y = r.Max.y; }
    void        Expand(const float amount) { Min.x -= amount;   Min.y -= amount;   Max.x += amount;   Max.y += amount; }
    void        Expand(const ImVec2& amount) { Min.x -= amount.x; Min.y -= amount.y; Max.x += amount.x; Max.y += amount.y; }
    void        Translate(const ImVec2& d) { Min.x += d.x; Min.y += d.y; Max.x += d.x; Max.y += d.y; }
    void        TranslateX(float dx) { Min.x += dx; Max.x += dx; }
    void        TranslateY(float dy) { Min.y += dy; Max.y += dy; }
    //void        ClipWith(const ImRect& r) { Min = ImMax(Min, r.Min); Max = ImMin(Max, r.Max); }                   // Simple version, may lead to an inverted rectangle, which is fine for Contains/Overlaps test but not for display.
    //void        ClipWithFull(const ImRect& r) { Min = ImClamp(Min, r.Min, r.Max); Max = ImClamp(Max, r.Min, r.Max); } // Full version, ensure both points are fully clipped.
    //void        Floor() { Min.x = IM_TRUNC(Min.x); Min.y = IM_TRUNC(Min.y); Max.x = IM_TRUNC(Max.x); Max.y = IM_TRUNC(Max.y); }
    bool        IsInverted() const { return Min.x > Max.x || Min.y > Max.y; }
    ImVec4      ToVec4() const { return ImVec4(Min.x, Min.y, Max.x, Max.y); }
    const ImVec4& AsVec4() const { return *(const ImVec4*)&Min.x; }
};

struct AccessKit;

// UI configuration and UI feedback
struct IOUserData
{
    //to UI
    float dpiScale = 1.f;
    ImVec2 displayOffsetMin;
    ImVec2 displayOffsetMax;
    float dimBgRatio = 1.f;
    int kbdHeight = 0;
    std::string activeActivity;
    std::string activeConfig;
    int animOrder = 0;

    //from UI
    int imeType = ImeText;
    ImGuiID longPressID = 0;
    ImGuiID suggestionInputTextID = 0;

    //AccessKit
    struct AccData {
        bool updateAll = false;
        accesskit_node_id focus = 0;
        std::vector<AccessKit*> chain;
        struct Event {
            accesskit_action type;
            accesskit_node_id targetId;
            std::string value;
        };
        std::vector<Event> events;
    } accData;

    void NewFrame(); // Call before ImGui::NewFrame
    Rect WorkRect() const;
    ImVec2 WindowContentSize() const;
};

struct Texture
{
    ImTextureID id = 0;
    int w, h;
    explicit operator bool() const { return id != 0; }
};

struct CustomWidgetArgs
{
    const char* id;
    ImVec2 size;

    CustomWidgetArgs(const char* label, const ImVec2& sz) : id(label), size(sz) {}
};

//Animator
struct Animator
{
    //todo: configure
    static const float DurOpenPopup;
    static const float DurClosePopup;
    static const float DurOpenActivity;

    void StartPersistent(float* v, float s, float e, float dur);
    void StartOnce(float* v, float s, float e, float dur);
    bool IsDone() const;
    //to be called from withing Begin
    void Tick();

    ImVec2 GetWindowSize() const;

private:
    struct Var
    {
        float time;
        float* var = nullptr;
        float start, end;
        float duration;
        bool oneShot;
    };
    std::vector<Var> vars;
    ImVec2 wsize{ 0, 0 };
};

//BoxLayout
template <bool HORIZ>
struct BoxLayout
{
    struct ItemSize_t {};
    struct TextSize_t {};
    struct Stretch {
        float value;
        Stretch(float v) : value(v) {}
    };

    static constexpr ItemSize_t ItemSize {};
    static constexpr TextSize_t TextSize {};

    void Reset();
    void BeginLayout();

    //call after a widget call
    void AddSize(float spacing, float size);
    void AddSize(float spacing, ItemSize_t);
    void AddSize(float spacing, TextSize_t);
    void AddSize(float spacing, Stretch size);

    //call after a widget call for 2nd and subsequent widgets in a row
    void UpdateSize(float spacing, float size);
    void UpdateSize(float spacing, ItemSize_t);
    void UpdateSize(float spacing, TextSize_t);
    void UpdateSize(float spacing, Stretch size);

    //for use in SetNextItemWidth/ctor. Call after possible SameLine
    float GetSize();

private:
    struct Item {
        float spacing;
        float size;
        bool stretch;
    };

    std::vector<Item> items, prevItems;
};

using HBox = BoxLayout<true>;
using VBox = BoxLayout<false>;

//AccessKit

struct AccessKit
{
    static const accesskit_node_id ROOT_NODE_ID = 1;

    struct Item {
        enum Flags {
            Disabled = 0x1,
            ReadOnly = 0x2,
            MixedValue = 0x4,
            Required = 0x8,
            HasChildren = 0x1000,
            UserFlagsMask = 0xffff,
        };
        accesskit_node_id parent = 0;
        bool changed = false;
        bool visible = true;
        accesskit_role role;
        ImVec2 rmin, rmax;
        std::string label;
        std::string desc;
        int flags = 0;
        using value_type = std::variant<
            std::monostate,
            bool, int, float, double, std::string,
            int*, float*, double*, std::string*
        >;
        value_type value;
    };

    void Begin(const char* label, const char* desc);
    void End();
    void BeginChild(accesskit_role role, const char* label, const char* desc);
    void EndChild();
    void BeginMenuBar(const char* label, const char* desc);
    void EndMenuBar();
    void BeginMenu(const char* label, const char* desc);
    void EndMenu();
    void BeginComboBox(const char* label, const char* desc, std::string* value, int flags = 0);
    void EndComboBox();
    void SetComboBox(const char* label, const char* desc, std::string* value, const std::vector<std::string>& items);
    void SetComboBox(const char* label, const char* desc, std::string* value, const char* items);

    void SetRadioButton(const char* label, const char* desc, const char* groupLabel, bool value, int flags = 0);
    auto SetItem(accesskit_role role, const char* label, const char* desc, Item::value_type&& value = {}, int flags = 0) -> accesskit_node_id;

    static auto UpdateIfActive(void* userdata) -> accesskit_tree_update*;
    static auto BuildRoot(const char* label) -> std::pair<accesskit_node*, accesskit_tree_update*>;
    static void ActionHandler(accesskit_action_request* request, void* userdata);
    static auto ActivationHandler(void* userdata) ->accesskit_tree_update*;
    static void DeactivationHandler(void* userdata);

private:
    void BuildUpdate(accesskit_tree_update* update, accesskit_node* root);
    accesskit_node_id GenId();
    accesskit_node_id DoSetItem(accesskit_node_id id, accesskit_role role, const char* label, const char* desc, Item::value_type&& value, int flags, const ImVec2& rmin, const ImVec2& rmax);
    void* GetComboPopup();
    static std::string GetValueStr(const Item& it);
    static double GetValueNumeric(const Item& it);
    static accesskit_node* BuildNode(const Item& it);

    accesskit_node_id thisNodeId = 0;
    accesskit_node_id curParent = 0;
    accesskit_node_id curRadioGroup = 0;
    int idCounter = 0;
    std::unordered_map<accesskit_node_id, Item> items;
};

//------------------------------------------------------------------------

IOUserData& GetUserData();

void SaveStyle(const std::string& spath, const ImGuiStyle* src = nullptr, const std::map<std::string, std::string>& extra = {});

//This function can be used in your code to load style and fonts from the INI file
void LoadStyle(const std::string& spath, float fontScaling = 1, ImGuiStyle* dst = nullptr, std::map<std::string, ImFont*>* fontMap = nullptr, std::map<std::string, std::string>* extra = nullptr);

//------------------------------------------------------------------------

bool Combo(const char* label, std::string* curr, const std::vector<std::string>& items, int flags = 0);

bool Combo(const char* label, std::string* curr, const char* items, int flags = 0);

// from imgui_internal.h
using SeparatorFlags = int;
enum SeparatorFlags_
{
    SeparatorFlags_None = 0,
    SeparatorFlags_Horizontal = 1 << 0,   // Axis default to current layout type, so generally Horizontal unless e.g. in a menu bar
    SeparatorFlags_Vertical = 1 << 1,
    SeparatorFlags_SpanAllColumns = 1 << 2,   // Make separator cover all columns of a legacy Columns() set.
};
void SeparatorEx(SeparatorFlags flags, float thickness = 0);

// Adds negative dimensions support
void Dummy(const ImVec2& size);

// from imgui_internal.h
void TextAligned(float align_x, float size_x, const char* label);

// This is an improved version of ImGui::Selectable.
// 1. allows to pass negative dimensions similarly to other widgets
// 2. changes meaning of size.x=0 to use label width. This is more consistent with size.y=0 which doesn't cause
//    height expansion in ImGui. It also fixes layout calculation in box sizer because GetItemRectSize never
//    returns the actual size. User can still supply -1 to request available width expansion
// 3. Interprets ImGuiSelectableFlags_Disabled in terms of PushItemFlag(Disabled) which
//    is imgui_internal only. For full disable state use Begin/EndDisabled
// 4. TODO: Draw label using TextAligned to achieve ellipsis
bool Selectable(const char* label, bool selected, ImGuiSelectableFlags flags, const ImVec2& size);

bool Selectable(const char* label, bool* selected, ImGuiSelectableFlags flags, const ImVec2& size);

bool Splitter(bool split_horiz, float thickness, float* position, float min_size1, float min_size2, float splitter_long_axis_size = -1.0f);

// To be called after InputText. Submit yout suggestions if it returns true.
// Upon selecting the suggestion call ImGui::CloseCurrentPopup()
// To get InputText ID use GetUserData().suggestionTextInputID
// params = { y-spacing from the item border, popup height }
bool BeginInputTextSuggestionPopup(const ImVec2& params);

void EndInputTextSuggestionPopup();

//------------------------------------------------------------------------

bool IsItemDoubleClicked();

bool IsItemContextMenuClicked();

bool IsItemLongPressed(double dur = -1);

bool IsItemImeAction();

bool IsCurrentItemDisabled();

bool CurrentTabBarHasFocusQueued();

Texture LoadTextureFromFile(const std::string& filename, bool linearX = true, bool linearY = true, bool repeatX = false, bool repeatY = false);

//allows to define popups in the window and open it from widgets calling internally
//Push/PopID like TabControl
using PopupPositionPolicy = int;
enum PopupPositionPolicy_
{
    PopupPositionPolicy_Default = 0,
    PopupPositionPolicy_ItemOverlap = 1,
    PopupPositionPolicy_ItemSide = 2,
};
void OpenWindowPopup(const char* str_id, PopupPositionPolicy policy = 0, ImGuiPopupFlags flags = 0);

void Spacing(int n);

bool TableNextColumn(int n);

void NextColumn(int n);

Rect GetParentInnerRect();

Rect GetWindowClipRect();

void SetWindowSkipItems(bool skip);

//used by CalcItemSize(-1)
ImVec2 SetWindowContentRegionRectMax(const ImVec2& p);

ImFont* GetFontByName(const char* name);
ImFont* GetFontByName(const std::string& name);

void PushInvisibleScrollbar();

void PopInvisibleScrollbar();

struct CursorData
{
    ImVec2 cursorPos; //affects column border height
    ImVec2 cursorPosPrevLine; //used in SameLine
    ImVec2 prevLineSize;
    float prevLineTextBaseOffset;
    ImVec2 cursorMaxPos; //affects scrollbars
    ImVec2 idealMaxPos; //affects auto resize
    ImVec2 currLineSize;
    float currLineTextBaseOffset;
    bool isSetPos; //causes ErrorCheckUsingSetCursorPosToExtendParentBoundaries
    bool isSameLine;
};

CursorData GetCursorData();

void SetCursorData(const CursorData& data);

struct LastItemData
{
    ImGuiID ID;
    ImGuiItemFlags itemFlags;
    int statusFlags;
    Rect rect;
};

LastItemData GetLastItemData();

//This is to implement items with children such as Selectable
//Begin/EndGroup also sets itemID and rect but it has its own logic not suitable for us
void SetLastItemData(const LastItemData& data);

struct IgnoreWindowPaddingData
{
    ImVec2 maxPos;
    ImVec2 workRectMax;
    bool hasSize;
};

void PushIgnoreWindowPadding(ImVec2* sz, IgnoreWindowPaddingData* data);

void PopIgnoreWindowPadding(const IgnoreWindowPaddingData& data);

//optionally draws scrollbars so they can be kept hidden when no scrolling occurs
//call this e.g. before EndTable so it will be drawn last
//use with WindowFlags_NoMove || io.ConfigWindowsMoveFromTitleBarOnly
//returns:
//0 - nothing happening or scrolling continues
//1 - scrolling started
//2 - scrolling ended
//3 - scrolling ended with refresh button activated
int ScrollWhenDragging(bool drawScrollbars, ImGuiDir refreshButton = ImGuiDir_None);

//this currently
//* allows to move popups on the screen side further out of the screen just to give it responsive feeling
//* detects modal/popup close event
//returns
// 0 - close popup either by sliding or clicking outside
// 1 - nothing happening
// 2 - todo: maximize up/down popup
int MoveWhenDragging(ImGuiDir dir, ImVec2& pos, float& dimBgRatio);

//todo
//intended for android
//original version doesn't respect ioUserData.displayMinMaxOffset
void RenderDimmedBackground(const Rect& rect, float alpha_mul);

void RenderFilledWindowCorners(ImDrawFlags fl);

//-------------------------------------------------------------------------

#ifdef IMRAD_WITH_FMT

template <class... A>
std::string Format(fmt::format_string<A...> fmt, A&&... args)
{
    return fmt::format(fmt, std::forward<A>(args)...);
}

template <class... A>
std::string VFormat(const char* fmt, A&&... args)
{
    return fmt::vformat(fmt, std::make_format_args(args...));
}

#elif CPLUSPLUS >= 202002L && __has_include(<format>)

template <class... A>
std::string Format(std::format_string<A...> fmt, A&&... args)
{
    return std::format(fmt, std::forward<A>(args)...);
}

template <class... A>
std::string VFormat(const char* fmt, A&&... args)
{
    return std::vformat(fmt, std::make_format_args(args...));
}

#else

inline std::string FormatFallback(const char* fmt, const char* fmte)
{
    return std::string(fmt, fmte);
}

template <class A1, class... A>
std::string FormatFallback(const char* fmt, const char* fmte, A1&& arg, A&&... args)
{
    std::string s;
    for (const char* p = fmt; p != fmte; ++p)
    {
        if (*p == '{') {
            if (p + 1 == fmte)
                break;
            if (p[1] == '{') {
                s += '{';
                ++p;
            }
            else {
                const char* next = p + 1;
                for (; next != fmte; ++next)
                    if (*next == '}')
                        break;
                if (next == fmte)
                    break;
                if constexpr (std::is_same_v<std::decay_t<A1>, std::string>)
                    s += arg;
                else if constexpr (std::is_same_v<std::decay_t<A1>, const char*> ||
                    std::is_same_v<std::decay_t<A1>, char*>)
                    s += arg;
                else if constexpr (std::is_same_v<std::decay_t<A1>, char>)
                    s += arg;
                else
                    s += std::to_string(arg);
                return s + FormatFallback(next + 1, fmte, args...);
            }
        }
        else
            s += *p;
    }
    return s;
}

template <class... A>
std::string Format(const char* fmt, A&&... args)
{
    return FormatFallback(fmt, fmt + strlen(fmt), std::forward<A>(args)...);
}

template <class... A>
std::string VFormat(const char* fmt, A&&... args)
{
    return FormatFallback(fmt, fmt + strlen(fmt), std::forward<A>(args)...);
}

#endif

const char* Translate(const char* text);

const char* Translate(const char* context, const char* text);

const char* Translate(const char* text, const char* plural, int n);

const char* Translate(const char* context, const char* text, const char* plural, int n);

} // namespace

#endif // IMRAD_H_INTERFACE

//-------------------------------------------------------------------------

#ifdef IMRAD_H_IMPLEMENTATION

#include <memory>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <imgui_internal.h> //CurrentItemFlags, GetCurrentWindow, GetCurrentContext, PushOverrideID

#ifdef IMRAD_WITH_LOAD_TEXTURE
#include <stb_image.h>
#endif

#ifdef IMRAD_WITH_MINIZIP
#include <unzip.h>
#endif

#ifdef IMRAD_WITH_GETTEXT
#include <libintl.h>
#endif

namespace ImRad
{

IOUserData& GetUserData()
{
    static IOUserData data;
    return data;
}

void IOUserData::NewFrame()
{
    //hold the last imeType until mouse is released => doesn't hide keyboard
    //when button is being pushed
    if (!ImGui::GetIO().WantTextInput && !ImGui::IsMouseDown(ImGuiMouseButton_Left))
        imeType = ImeNone;
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
        longPressID = 0;
#ifdef IMRAD_WITH_ACCESS_KIT
    accData.chain.clear();
    accData.focus = AccessKit::ROOT_NODE_ID;
#endif
}

Rect IOUserData::WorkRect() const
{
    return {
        displayOffsetMin.x,
        displayOffsetMin.y,
        ImGui::GetMainViewport()->Size.x - displayOffsetMax.x,
        ImGui::GetMainViewport()->Size.y - displayOffsetMax.y - kbdHeight };
}

ImVec2 IOUserData::WindowContentSize() const
{
    ImVec2 cs = WorkRect().GetSize();
    cs.y += kbdHeight;
    ImVec2 pad = ImGui::GetStyle().WindowPadding;
    cs.x -= 2 * pad.x;
    cs.y -= 2 * pad.y;
    return cs;
}

const float Animator::DurOpenPopup = 0.4f;
const float Animator::DurClosePopup = 0.3f;
const float Animator::DurOpenActivity = 0.2f;

void Animator::StartPersistent(float* v, float s, float e, float dur)
{
    Var nvar{ 0, v, s, e, dur, false };
    for (auto& var : vars)
        if (var.var == v) {
            var = nvar;
            return;
        }
    vars.push_back(nvar);
    *v = s; //to avoid initial flicker
}

void Animator::StartOnce(float* v, float s, float e, float dur)
{
    Var nvar{ 0, v, s, e, dur, true };
    for (auto& var : vars)
        if (var.var == v) {
            var = nvar;
            return;
        }
    vars.push_back(nvar);
    *v = s; //to avoid initial flicker
}

bool Animator::IsDone() const
{
    for (const auto& var : vars)
        if (var.oneShot || std::abs((*var.var - var.end) / (var.end - var.start)) > 0.01)
            return false;
    return true;
}

//to be called from withing Begin
void Animator::Tick()
{
    wsize = ImGui::GetWindowSize(); //cache actual windows size
    size_t j = 0;
    for (size_t i = 0; i < vars.size(); ++i) {
        auto& var = vars[i];
        var.time += ImGui::GetIO().DeltaTime;
        float distance = var.end - var.start;
        float x = var.time / var.duration;
        if (x > 1)
            x = 1.f;
        float y = 1 - (1 - x) * (1 - x); //easeOutQuad
        *var.var = var.start + y * distance;
        if (!var.oneShot || std::abs(x - 1.0) >= 0.01) { //keep current var
            if (j < i)
                vars[j] = var;
            ++j;
        }
    }
    vars.resize(j);
}

ImVec2 Animator::GetWindowSize() const
{
    return wsize;
}

template <bool HORIZ>
void BoxLayout<HORIZ>::Reset()
{
    prevItems.clear();
}

template <bool HORIZ>
void BoxLayout<HORIZ>::BeginLayout()
{
    std::swap(prevItems, items);
    items.clear();

    float avail = HORIZ ? ImGui::GetContentRegionAvail().x : ImGui::GetContentRegionAvail().y;
    float total = 0;
    float stretchTotal = 0;
    for (Item& it : prevItems) {
        //it.spacing = (int)it.spacing;
        //it.size = (int)it.size;
        total += it.spacing;
        if (it.stretch)
            stretchTotal += it.size;
        else if (it.size < 0) {
            //total = avail + it.size;
            stretchTotal += 1.0;
            total += -it.size;
        }
        else
            total += it.size;
    }
    float remaining = std::max(0.f, avail - total);
    for (Item& it : prevItems) {
        if (it.stretch)
            it.size = (float)(int)(it.size * remaining / stretchTotal);
        else if (it.size < 0)
            it.size = (float)(int)(1.0 * remaining / stretchTotal);
        else
            continue;
        it.size = std::max(1.f, it.size); //some widgets like Spacer, Child replace size=0 with higher
        //it.size += avail;
    }
}

template <bool HORIZ>
void BoxLayout<HORIZ>::AddSize(float spacing, float size)
{
    items.push_back({ spacing, size, false });
}

template <bool HORIZ>
void BoxLayout<HORIZ>::AddSize(float spacing, ItemSize_t)
{
    float size = HORIZ ? ImGui::GetItemRectSize().x : ImGui::GetItemRectSize().y;
    items.push_back({ spacing, size, false });
}

template <bool HORIZ>
void BoxLayout<HORIZ>::AddSize(float spacing, TextSize_t)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    float fpy = window->DC.CurrLineTextBaseOffset;
    float size = HORIZ ? ImGui::GetItemRectSize().x : ImGui::GetItemRectSize().y + 2 * fpy;
    items.push_back({ spacing, size, false });
}

template <bool HORIZ>
void BoxLayout<HORIZ>::AddSize(float spacing, Stretch size)
{
    items.push_back({ spacing, size.value, true });
}

template <bool HORIZ>
void BoxLayout<HORIZ>::UpdateSize(float spacing, float size)
{
    assert(items.size());
    Item& it = items.back();
    if (spacing > it.spacing)
        it.spacing = spacing;
    if (!it.stretch && (size > it.size || (size < 0 && it.size > 0)))
        it.size = size;
}

template <bool HORIZ>
void BoxLayout<HORIZ>::UpdateSize(float spacing, ItemSize_t)
{
    assert(items.size());
    float size = HORIZ ? ImGui::GetItemRectSize().x : ImGui::GetItemRectSize().y;
    Item& it = items.back();
    if (spacing > it.spacing)
        it.spacing = spacing;
    if (!it.stretch && (size > it.size || (size < 0 && it.size > 0)))
        it.size = size;
}

template <bool HORIZ>
void BoxLayout<HORIZ>::UpdateSize(float spacing, TextSize_t)
{
    assert(items.size());
    float size = HORIZ ? ImGui::GetItemRectSize().x : ImGui::GetItemRectSize().y + ImGui::GetStyle().FramePadding.y;
    Item& it = items.back();
    if (spacing > it.spacing)
        it.spacing = spacing;
    if (!it.stretch && (size > it.size || (size < 0 && it.size > 0)))
        it.size = size;
}

template <bool HORIZ>
void BoxLayout<HORIZ>::UpdateSize(float spacing, Stretch size)
{
    assert(items.size());
    Item& it = items.back();
    if (spacing > it.spacing)
        it.spacing = spacing;
    if (!it.stretch || size.value > it.size) {
        it.stretch = true;
        it.size = size.value;
    }
}

template <bool HORIZ>
float BoxLayout<HORIZ>::GetSize()
{
    bool sameLine = !HORIZ && ImGui::GetCurrentWindow()->DC.IsSameLine;
    size_t i = sameLine ? items.size() - 1 : items.size();
    if (i >= prevItems.size()) //widgets changed
        return 0;
    return prevItems[i].size;
}

//explicit instantiation to allow member functions in cpp
template struct BoxLayout<true>;
template struct BoxLayout<false>;

bool Combo(const char* label, std::string* curr, const std::vector<std::string>& items, int flags)
{
    bool changed = false;
    if (ImGui::BeginCombo(label, curr->c_str(), flags))
    {
        for (const auto& item : items) {
            if (ImGui::Selectable(item.c_str(), item == *curr)) {
                *curr = item;
                changed = true;
            }
        }
        ImGui::EndCombo();
    }
    return changed;
}

bool Combo(const char* label, std::string* curr, const char* items, int flags)
{
    bool changed = false;
    if (ImGui::BeginCombo(label, curr->c_str(), flags))
    {
        const char* p = items;
        while (*p) {
            if (ImGui::Selectable(p, !curr->compare(p))) {
                *curr = p;
                changed = true;
            }
            p += strlen(p) + 1;
        }
        ImGui::EndCombo();
    }
    return changed;
}

//from imgui_internal.h
void SeparatorEx(SeparatorFlags flags, float thickness)
{
    if (ImGui::GetCurrentWindow()->SkipItems)
        return;

    ImGuiSeparatorFlags fl = 0;
    if (flags & SeparatorFlags_Horizontal)
        fl |= ImGuiSeparatorFlags_Horizontal;
    if (flags & SeparatorFlags_Vertical)
        fl |= ImGuiSeparatorFlags_Vertical;
    if (flags & SeparatorFlags_SpanAllColumns)
        fl |= ImGuiSeparatorFlags_SpanAllColumns;

    // Only applies to legacy Columns() api as they relied on Separator() a lot.
    if (ImGui::GetCurrentWindow()->DC.CurrentColumns)
        fl |= ImGuiSeparatorFlags_SpanAllColumns;

    if (!thickness)
    {
#if IMGUI_VERSION_NUM >= 19270
        thickness = ImGui::GetStyle().SeparatorSize;
#else
        thickness = 1 * ImGui::GetStyle()._MainScale;
#endif
    }
    ImGui::SeparatorEx(flags, thickness);
}

void Dummy(const ImVec2& size)
{
    //ImGui Dummy doesn't support negative dimensions like other controls
    ImVec2 sz = ImGui::CalcItemSize(size, 0, 0);
    return ImGui::Dummy(sz);
}

void TextAligned(float align_x, float size_x, const char* label)
{
    //TextAligned only moves cursor by min(textSize.x, size_x)
    ImGui::TextAligned(align_x, size_x, "%s", label);
    size_x = ImGui::CalcItemSize({ size_x, 1 }, 0, 0).x;
    ImVec2 textSize = ImGui::CalcTextSize(label);
    if (textSize.x < size_x) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        window->DC.CursorPosPrevLine.x += size_x - textSize.x;
        window->DC.CursorMaxPos.x = ImMax(window->DC.CursorMaxPos.x, window->DC.CursorPosPrevLine.x);
    }
}

bool Selectable(const char* label, bool selected, ImGuiSelectableFlags flags, const ImVec2& size)
{
    //support negative dimensions
    ImVec2 sz = ImGui::CalcItemSize(size, 0, 0);
    //fit width by default
    //don't submit empty string it will make hbox sizer cycle
    if (!sz.x && !(flags & ImGuiSelectableFlags_SpanAllColumns))
        sz.x = ImGui::CalcTextSize(*label ? label : " ", nullptr, true).x;
    //redefine ImGuiSelectableFlags_Disabled in terms of PushItemFlags
    //to avoid going through imgui_internal.h
    bool disabled = flags & ImGuiSelectableFlags_Disabled;
    flags &= ~ImGuiSelectableFlags_Disabled;

    if (disabled)
        ImGui::PushItemFlag(ImGuiItemFlags_Disabled, true);
    bool ret = ImGui::Selectable(label, selected, flags, sz);
    if (disabled)
        ImGui::PopItemFlag();
    return ret;
}

bool Selectable(const char* label, bool* selected, ImGuiSelectableFlags flags, const ImVec2& size)
{
    if (Selectable(label, *selected, flags, size)) {
        *selected = !*selected;
        return true;
    }
    return false;
}

bool Splitter(bool split_horiz, float thickness, float* position, float min_size1, float min_size2, float splitter_long_axis_size)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImGuiID id = window->GetID("##Splitter");
    ImRect bb;
    bb.Min = window->DC.CursorPos;
    bb.Min[!split_horiz] += *position;

    bb.Max = bb.Min;
    ImVec2 sz(thickness, splitter_long_axis_size);
    if (!split_horiz)
        std::swap(sz[0], sz[1]);
    sz = ImGui::CalcItemSize(sz, 0.0f, 0.0f);
    bb.Max[0] += sz[0];
    bb.Max[1] += sz[1];

    float tmp = ImGui::GetContentRegionAvail().x - *position - thickness;
    return ImGui::SplitterBehavior(bb, id, split_horiz ? ImGuiAxis_X : ImGuiAxis_Y, position, &tmp, min_size1, min_size2, 0.0f);
}

// Code adapted from https://github.com/ocornut/imgui/issues/718
bool BeginInputTextSuggestionPopup(const ImVec2& params)
{
    GetUserData().suggestionInputTextID = ImGui::GetItemID();

    // TODO: ChildPopup inside ChildWindow
    IM_ASSERT((ImGui::GetCurrentWindow()->Flags & ImGuiWindowFlags_ChildWindow) == 0);

    std::string id = "SuggestionPopup" + std::to_string(GetUserData().suggestionInputTextID);
    if (ImGui::IsItemActive())
        ImGui::OpenPopup(id.c_str(), ImGuiPopupFlags_NoReopen);

    // Position and size popup
    float spacing = params[0] >= 0 ? params[0] : ImGui::GetStyle().ItemSpacing.y;
    ImRect outer = ImGui::GetCurrentWindow()->Viewport->GetMainRect(); //ImGui::GetPopupAllowedExtentRect
    if (0.5f * (ImGui::GetItemRectMin().y + ImGui::GetItemRectMax().y) < outer.GetHeight() / 2)
    {
        ImGui::SetNextWindowPos({ ImGui::GetItemRectMin().x, ImGui::GetItemRectMax().y + spacing });
    }
    else
    {
        ImGui::SetNextWindowPos({ ImGui::GetItemRectMin().x, ImGui::GetItemRectMin().y - spacing }, 0, {0, 1});
    }
    float width = GImGui->LastItemData.NavRect.GetWidth();
    ImGui::SetNextWindowSizeConstraints({ width, 0 }, { width, params[1] });

    // Popup
    // - use ImGuiWindowFlags_NoFocusOnAppearing to avoid losing active id.
    //   without _ChildWindow this would make us stays behind on subsequent reopens.
    // - use ImGuiWindowFlags_ChildWindow | ImGuiWindowFlags_NavFlattened: even though we use _NoNav this makes us share the focus scope,
    //   allowing e.g. Shortcut() to work from within the child when parent inputtext is focused.
    //   (or if we used normal navigation this would permit request to be handled while InputText is focused)
    // - use ImGuiWindowFlags_NoNav and handle keys ourselves (it's currently easier)
    ImGuiWindowFlags popup_window_flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysAutoResize;
    popup_window_flags |= ImGuiWindowFlags_NoFocusOnAppearing;
    popup_window_flags |= ImGuiWindowFlags_ChildWindow;// | ImGuiWindowFlags_NavFlattened;
    popup_window_flags |= ImGuiWindowFlags_NoNav;

    // Such configuration will use ChildBorderSize, ChildRounding, PopupBg
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, ImGui::GetStyle().PopupBorderSize);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, ImGui::GetStyle().PopupRounding);
    bool ret = ImGui::BeginPopupEx(ImGui::GetID(id.c_str()), popup_window_flags);
    ImGui::PopStyleVar(2);
    return ret;
}

void EndInputTextSuggestionPopup()
{
    bool input_is_active = ImGui::GetActiveID() == GetUserData().suggestionInputTextID;
    if (!input_is_active && !ImGui::IsWindowFocused())
        ImGui::CloseCurrentPopup();

    ImGui::EndPopup();
    GetUserData().suggestionInputTextID = 0;
}

bool IsItemDoubleClicked()
{
    return ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && ImGui::IsItemHovered();
}

bool IsItemContextMenuClicked()
{
    return ImGui::IsMouseReleased(ImGuiMouseButton_Right) &&
        ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup);
}

bool IsItemLongPressed(double dur)
{
    if (dur < 0)
        dur = 0.5f;
    double time = ImGui::GetTime() - ImGui::GetIO().MouseClickedTime[ImGuiMouseButton_Left];
    return time > dur &&
        ImGui::IsMouseDown(ImGuiMouseButton_Left) &&
        ImGui::IsItemHovered();
}

bool IsItemImeAction()
{
    return ImGui::IsItemActive() && ImGui::IsKeyPressed(ImGuiKey_AppForward);
}

bool IsCurrentItemDisabled()
{
    return ImGui::GetCurrentContext()->CurrentItemFlags & ImGuiItemFlags_Disabled;
}

bool CurrentTabBarHasFocusQueued()
{
    return ImGui::GetCurrentTabBar()->NextSelectedTabId != 0;
}

//allows to define popups in the window and open it from widgets calling internally
//Push/PopID like TabControl
void OpenWindowPopup(const char* str_id, PopupPositionPolicy policy, ImGuiPopupFlags flags)
{
    //RootWindow skips child window parents
    ImGui::PushOverrideID(ImGui::GetCurrentWindow()->RootWindow->ID);
    ImGui::OpenPopup(str_id, flags);

    if (policy != PopupPositionPolicy_Default)
    {
        ImRect bb{ ImGui::GetItemRectMin(), ImGui::GetItemRectMax() };
        //popup window may not be shown yet so we can't query actual size ImGui::CalcWindowNextAutoFitSize
        ImVec2 popupSize{ ImGui::GetTextLineHeightWithSpacing() * 3, ImGui::GetTextLineHeightWithSpacing() * 3 };
        ImRect outer = ImGui::GetCurrentWindow()->Viewport->GetMainRect(); //ImGui::GetPopupAllowedExtentRect
        ImVec2 pos, pivot;
        for (int pvt = 0; pvt < 4; ++pvt)
        {
            ImVec2 checkPos;
            if (pvt == 0) { //TL
                pivot = { 0, 0 };
                pos = policy == PopupPositionPolicy_ItemOverlap ? bb.GetTL() : bb.GetBL();
                checkPos = { pos.x + popupSize.x, pos.y + popupSize.y };
            }
            else if (pvt == 1) { //TR
                pivot = { 1.f, 0 };
                pos = policy == PopupPositionPolicy_ItemOverlap ? bb.GetTR() : bb.GetBR();
                checkPos = { pos.x - popupSize.x, pos.y + popupSize.y };
            }
            else if (pvt == 2) { //BL
                pivot = { 0, 1.f };
                pos = policy == PopupPositionPolicy_ItemOverlap ? bb.GetBL() : bb.GetTL();
                checkPos = { pos.x + popupSize.x, pos.y - popupSize.y };
            }
            else if (pvt == 3) { //BR
                pivot = { 1.f, 1.f };
                pos = policy == PopupPositionPolicy_ItemOverlap ? bb.GetBR() : bb.GetTR();
                checkPos = { pos.x - popupSize.x, pos.y - popupSize.y };
            }
            if (outer.Contains(checkPos))
                break;
        }
        ImVec2 padding = ImGui::GetStyle().DisplaySafeAreaPadding;
        pos.x = ImClamp(pos.x, outer.Min.x + padding.x, outer.Max.x - padding.x);
        pos.y = ImClamp(pos.y, outer.Min.y + padding.y, outer.Max.y - padding.y);
        //set the position
        ImGui::SetNextWindowPos(pos, ImGuiCond_Always, pivot);
        if (ImGui::BeginPopup(str_id))
        {
            ImGui::GetCurrentWindow()->LastFrameActive = -1; //recalc window size and pivot pos in next invocation
            ImGui::EndPopup();
        }
    }
    ImGui::PopID();
}

Rect GetParentInnerRect()
{
    ImRect r = ImGui::GetCurrentWindow()->InnerRect;
    if (ImGui::GetCurrentTable())
        r.ClipWith(ImGui::GetCurrentTable()->InnerRect);
    return r.ToVec4();
}

void Spacing(int n)
{
    /*while (n--)
        ImGui::Spacing();*/
        /*ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems)
            return;*/
    float sp = ImGui::GetStyle().ItemSpacing.y;
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + n * sp);
}

bool TableNextColumn(int n)
{
    bool b = true;
    while (n--)
        b = ImGui::TableNextColumn();
    return b;
}

void NextColumn(int n)
{
    while (n--)
        ImGui::NextColumn();
}

Rect GetWindowClipRect()
{
    return ImGui::GetCurrentWindow()->ClipRect.ToVec4();
}

void SetWindowSkipItems(bool skip)
{
    ImGui::GetCurrentWindow()->SkipItems = skip;
}

ImVec2 SetWindowContentRegionRectMax(const ImVec2& p)
{
    ImVec2 old = ImGui::GetCurrentWindow()->ContentRegionRect.Max;
    ImGui::GetCurrentWindow()->ContentRegionRect.Max = p;
    return old;
}

void PushInvisibleScrollbar()
{
    //hack - save current scrollbarSize in ScrollbarGrabHovered
    ImVec4 clr = ImGui::GetStyleColorVec4(ImGuiCol_ScrollbarGrabHovered);
    clr.w = ImGui::GetStyle().ScrollbarSize;
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, clr);
    //reset
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 0);

    /* This would still allocate space for hidden toolbar:
    ImVec4 clr = ImGui::GetStyleColorVec4(ImGuiCol_ScrollbarBg);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, { clr.x, clr.y, clr.z, 0 });
    clr = ImGui::GetStyleColorVec4(ImGuiCol_ScrollbarGrab);
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, { clr.x, clr.y, clr.z, 0 });*/
}

void PopInvisibleScrollbar()
{
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();

    //ImGui::PopStyleColor(2);
}

void SetItemID(ImGuiID id)
{
    GImGui->LastItemData.ID = id;
}

CursorData GetCursorData()
{
    CursorData data;
    ImGuiWindow* wnd = ImGui::GetCurrentWindow();
    data.cursorPos = wnd->DC.CursorPos;
    data.cursorPosPrevLine = wnd->DC.CursorPosPrevLine;
    data.prevLineSize = wnd->DC.PrevLineSize;
    data.prevLineTextBaseOffset = wnd->DC.PrevLineTextBaseOffset;
    data.cursorMaxPos = wnd->DC.CursorMaxPos;
    data.idealMaxPos = wnd->DC.IdealMaxPos;
    data.currLineSize = wnd->DC.CurrLineSize;
    data.currLineTextBaseOffset = wnd->DC.CurrLineTextBaseOffset;
    data.isSetPos = wnd->DC.IsSetPos;
    data.isSameLine = wnd->DC.IsSameLine;
    return data;
}

void SetCursorData(const CursorData& data)
{
    ImGuiWindow* wnd = ImGui::GetCurrentWindow();
    wnd->DC.CursorPos = data.cursorPos;
    wnd->DC.CursorPosPrevLine = data.cursorPosPrevLine;
    wnd->DC.PrevLineSize = data.prevLineSize;
    wnd->DC.PrevLineTextBaseOffset = data.prevLineTextBaseOffset;
    wnd->DC.CursorMaxPos = data.cursorMaxPos;
    wnd->DC.IdealMaxPos = data.idealMaxPos;
    wnd->DC.CurrLineSize = data.currLineSize;
    wnd->DC.CurrLineTextBaseOffset = data.currLineTextBaseOffset;
    wnd->DC.IsSetPos = data.isSetPos;
    wnd->DC.IsSameLine = data.isSameLine;
}

LastItemData GetLastItemData()
{
    const auto& imd = GImGui->LastItemData;
    LastItemData data;
    data.ID = imd.ID;
    data.itemFlags = imd.ItemFlags;
    data.statusFlags = imd.StatusFlags;
    data.rect = imd.Rect.ToVec4();
    return data;
}

void SetLastItemData(const LastItemData& data)
{
    ImGui::SetLastItemData(data.ID, data.itemFlags, data.statusFlags, data.rect.ToVec4());
}

void PushIgnoreWindowPadding(ImVec2* sz, IgnoreWindowPaddingData* data)
{
    ImGuiWindow* wnd = ImGui::GetCurrentWindow();
    data->hasSize = sz != nullptr;
    data->maxPos = wnd->DC.CursorMaxPos;
    data->workRectMax = wnd->WorkRect.Max;
    ImRect r = wnd->InnerRect;
    float bs2 = std::floor(wnd->WindowBorderSize / 2.f);
    r.Expand(-bs2);
    ImGui::PushClipRect(r.Min, r.Max, false);
    ImVec2 pos = ImGui::GetCursorScreenPos();
    if (pos.x <= wnd->DC.CursorStartPos.x)
        pos.x = r.Min.x;
    if (pos.y <= wnd->DC.CursorStartPos.y)
        pos.y = r.Min.y;
    ImGui::SetCursorScreenPos(pos);
    wnd->WorkRect.Max.x = r.Max.x; //used by Separator
    //+1 here is to exactly map sz=-1 to right/bottom edge
    if (sz && sz->x < 0)
        sz->x = r.Max.x + sz->x + 1 - pos.x;
    if (sz && sz->y < 0)
        sz->y = r.Max.y + sz->y + 1 - pos.y;
}

void PopIgnoreWindowPadding(const IgnoreWindowPaddingData& data)
{
    ImGuiWindow* wnd = ImGui::GetCurrentWindow();
    wnd->WorkRect.Max = data.workRectMax;
    if (data.hasSize)
    {
        ImVec2 pad = wnd->WindowPadding;
        if (wnd->DC.CursorMaxPos.x > data.maxPos.x)
            wnd->DC.CursorMaxPos.x -= pad.x;
        if (wnd->DC.CursorMaxPos.y > data.maxPos.y)
            wnd->DC.CursorMaxPos.y -= pad.y;
    }
    ImGui::PopClipRect();
}

int ScrollWhenDragging(bool drawScrollbars, ImGuiDir refreshButton)
{
    const float REFRESH_BUTTON_RANGE = 100 * GetUserData().dpiScale;
    const float REFRESH_BUTTON_ACTIVE_RATE = 0.7f;

    static int dragState = 0;
    static float refreshButtonPos = 0;
    static ImGuiID lastActiveId = 0;
    static bool inputReactivated = false;

    if (!ImGui::IsWindowFocused())
        return 0;
    ImGuiWindow* window = ImGui::GetCurrentWindow();

    // scrolling should preserve active input ID so keyboard doesn't disappear
    if (ImGui::GetIO().WantTextInput && ImGui::GetActiveID())
    {
        lastActiveId = ImGui::GetActiveID();
        //GImGui->InputTextReactivateId = lastActiveId;
    }
    else if (!ImGui::GetActiveID() && lastActiveId && ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        inputReactivated = true;
        ImGui::SetActiveID(lastActiveId, window);
        //GImGui->WantTextInputNextFrame = true;
        GImGui->PlatformImeData.WantTextInput = true;
        ImGui::GetIO().WantTextInput = true;
    }

    if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
    {
        int ret = !dragState ? 1 : 0;
        dragState = 1;
        ImGui::GetCurrentContext()->NavHighlightItemUnderNav = true;
        ImVec2 delta = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left);
        if (delta.x)
            ImGui::SetScrollX(window, window->Scroll.x - delta.x);

        if (refreshButton == ImGuiDir_Up && !window->Scroll.y &&
            (delta.y > 0 || refreshButtonPos))
        {
            float rate = std::max(0.f, REFRESH_BUTTON_RANGE - refreshButtonPos) / REFRESH_BUTTON_RANGE;
            refreshButtonPos += delta.y * rate;
            refreshButtonPos = ImClamp(refreshButtonPos, 0.f, REFRESH_BUTTON_RANGE);
        }
        else if (delta.y)
        {
            ImGui::SetScrollY(window, window->Scroll.y - delta.y);
        }
        ImGui::ResetMouseDragDelta(ImGuiMouseButton_Left);

        //draw refresh button
        if (refreshButton == ImGuiDir_Up && refreshButtonPos)
        {
            ImU32 buttonClr = ImGui::GetColorU32(ImGuiCol_ScrollbarGrab);
            ImU32 arrowClr = ImGui::GetColorU32(ImGuiCol_ScrollbarGrabActive);
            ImGui::PushClipRect(window->Rect().Min, window->Rect().Max, false);
            float radius = ImGui::GetFontSize();
            ImVec2 pos{ window->Rect().GetCenter().x, window->Rect().Min.y - radius + refreshButtonPos };
            window->DrawList->AddCircleFilled(pos, radius, buttonClr); // 0xff404040);
            float r1 = 0.4f * radius;
            float r2 = 0.5f * radius;
            float rate = refreshButtonPos / REFRESH_BUTTON_RANGE;
            rate *= rate;
            ImDrawList* dl = window->DrawList;
            dl->Flags = ImDrawListFlags_AntiAliasedFill;
            dl->PathArcTo(pos, r2, 0, rate * 0.9f * 2 * IM_PI);
            dl->PathArcTo(pos, r1, rate * 0.9f * 2 * IM_PI, 0);
            dl->PathLineTo(dl->_Path[0]);
            dl->PathFillConcave(rate > REFRESH_BUTTON_ACTIVE_RATE ? 0xffffffff : arrowClr); //0xffffffff : 0xff808080);
            ImGui::PopClipRect();
        }

        //scrollbars were made invisible, draw them again
        if (drawScrollbars)
        {
            bool tmp = window->SkipItems;
            window->SkipItems = false;
            ImGui::PushClipRect(window->Rect().Min, window->Rect().Max, false);
            //scrollbarSize was saved by PushInvisibleScrollbar
            float scrollbarSize = ImGui::GetStyleColorVec4(ImGuiCol_ScrollbarGrabHovered).w;
            //ImVec4 clr = ImGui::GetStyleColorVec4(ImGuiCol_ScrollbarGrab);
            //ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, { clr.x, clr.y, clr.z, 1 });
            if (window->ScrollbarX)
            {
                window->ScrollbarSizes.y = scrollbarSize;
                ImGui::Scrollbar(ImGuiAxis_X);
            }
            if (window->ScrollbarY)
            {
                window->ScrollbarSizes.x = scrollbarSize;
                ImGui::Scrollbar(ImGuiAxis_Y);
            }
            //ImGui::PopStyleColor();
            ImGui::PopClipRect();
            window->SkipItems = tmp;
        }

        return ret;
    }
    else if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        if (dragState == 1)
        {
            dragState = 0;
            inputReactivated = false;
            lastActiveId = 0;
            if (refreshButtonPos)
            {
                float rate = refreshButtonPos / REFRESH_BUTTON_RANGE;
                rate *= rate;
                refreshButtonPos = 0;
                if (rate > REFRESH_BUTTON_ACTIVE_RATE)
                    return 3;
            }
            ImGui::GetCurrentContext()->NavHighlightItemUnderNav = false;
            ImGui::GetIO().MousePos = { -FLT_MAX, -FLT_MAX }; //ignore mouse release event, buttons won't get pushed
            return 2;
        }
        else if (inputReactivated)
        {
            ImGui::ClearActiveID();
            lastActiveId = 0;
            inputReactivated = false;
        }
    }

    return 0;
}

int MoveWhenDragging(ImGuiDir dir, ImVec2& pos, float& dimBgRatio)
{
    static int dragState = 0;
    static ImVec2 mousePos[3];
    static ImVec2 startPos, lastPos;
    static float lastDim;

    if (ImGui::IsWindowFocused())
    {
        if (ImGui::IsMouseDragging(ImGuiMouseButton_Left))
        {
            if (!dragState)
            {
                startPos = pos;
                mousePos[1] = mousePos[2] = ImGui::GetMousePos();
            }
            dragState = 1;
            mousePos[0] = mousePos[1];
            mousePos[1] = mousePos[2];
            mousePos[2] = ImGui::GetMousePos();
            ImGuiWindow* window = ImGui::GetCurrentWindow();
            ImGui::GetCurrentContext()->NavHighlightItemUnderNav = true;

            ImVec2 delta = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left);
            //don't reset DragDelta - we need to apply full delta if pos
            //was externally modified with Animator
            //ImGui::ResetMouseDragDelta(ImGuiMouseButton_Left);
            if (dir == ImGuiDir_Left) {
                pos.x = startPos.x + delta.x;
                dimBgRatio = (window->Size.x + pos.x) / window->Size.x;
            }
            else if (dir == ImGuiDir_Right) {
                pos.x = startPos.x - delta.x;
                dimBgRatio = (window->Size.x + pos.x) / window->Size.x;
            }
            else if (dir == ImGuiDir_Up) {
                pos.y = startPos.y + delta.y;
                dimBgRatio = (window->Size.y + pos.y) / window->Size.y;
            }
            else if (dir == ImGuiDir_Down) {
                pos.y = startPos.y - delta.y;
                dimBgRatio = (window->Size.y + pos.y) / window->Size.y;
            }
            if (pos.x > 0) {
                pos.x = 0;
                dimBgRatio = 1;
            }
            if (pos.y > 0) {
                pos.y = 0;
                dimBgRatio = 1;
            }
            lastPos = pos;
            lastDim = dimBgRatio;
        }
        else if (dragState == 1)
        {
            //apply lastPos because position could be rewritten by Animator but the real value
            //needs to be taken for next closing animation
            pos = lastPos;
            dimBgRatio = lastDim;
            dragState = 0;
            ImGui::GetCurrentContext()->NavHighlightItemUnderNav = false;
            ImGui::GetIO().MousePos = { -FLT_MAX, -FLT_MAX }; //ignore mouse release event, buttons won't get pushed

            float spx = (mousePos[2].x - mousePos[0].x) / 2;
            float spy = (mousePos[2].y - mousePos[0].y) / 2;
            if (dir == ImGuiDir_Left && spx < -5)
                return 0;
            if (dir == ImGuiDir_Right && spx > 5)
                return 0;
            if (dir == ImGuiDir_Up && spy < -5)
                return 0;
            if (dir == ImGuiDir_Down && spy > 5)
                return 0;
        }
    }

    if (ImGui::IsMouseClicked(0) && !ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows))
    {
        ImGui::GetIO().MouseClicked[0] = false; //eat event
        return 0;
    }

    return 1;
}

//todo
//intended for android
//original version doesn't respect ioUserData.displayMinMaxOffset
void RenderDimmedBackground(const Rect& rect, float alpha_mul)
{
    static ImVec4 origDimColor = { 0, 0, 0, 0.5f };
    ImVec4& styleDimColor = ImGui::GetStyle().Colors[ImGuiCol_ModalWindowDimBg];
    if (ImGui::ColorConvertFloat4ToU32(styleDimColor)) {
        origDimColor = styleDimColor;
        styleDimColor = { 0, 0, 0, 0 }; //disable ImGui dimming
    }
    ImU32 color = ImGui::ColorConvertFloat4ToU32({ origDimColor.x, origDimColor.y, origDimColor.z, origDimColor.w * alpha_mul });

    // Draw list have been trimmed already, hence the explicit recreation of a draw command if missing.
    // FIXME: This is creating complication, might be simpler if we could inject a drawlist in drawdata at a given position and not attempt to manipulate ImDrawCmd order.
    /*ImDrawList* dl = ImGui::GetCurrentWindow()->RootWindowDockTree->DrawList;
    dl->ChannelsMerge();
    //if (dl->CmdBuffer.Size == 0)
        dl->AddDrawCmd();
    dl->PushClipRectFullScreen();
    //dl->PushClipRect(rect.Min - ImVec2(1, 1), rect.Max + ImVec2(1, 1), false); // FIXME: Need to stricty ensure ImDrawCmd are not merged (ElemCount==6 checks below will verify that)
    dl->AddRectFilled(rect.Min, rect.Max, color);
    ImDrawCmd cmd = dl->CmdBuffer.back();
    IM_ASSERT(cmd.ElemCount == 6);
    dl->CmdBuffer.pop_back();
    dl->CmdBuffer.push_front(cmd);
    dl->AddDrawCmd(); // We need to create a command as CmdBuffer.back().IdxOffset won't be correct if we append to same command.
    dl->PopClipRect();*/

    /*ImDrawList* dl = ImGui::GetCurrentWindow()->RootWindowDockTree->DrawList;
    dl->PushClipRectFullScreen();
    dl->AddRectFilled(rect.Min, rect.Max, color);
    dl->PopClipRect();*/

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->PushClipRectFullScreen();
    const ImRect& wr = ImGui::GetCurrentWindow()->Rect();
    dl->AddRectFilled(rect.Min, { rect.Max.x, wr.Min.y }, color);
    dl->AddRectFilled({ rect.Min.x, wr.Min.y }, { wr.Min.x, wr.Max.y }, color);
    dl->AddRectFilled({ wr.Max.x, wr.Min.y }, { rect.Max.x, wr.Max.y }, color);
    dl->AddRectFilled({ rect.Min.x, wr.Max.y }, rect.Max, color);
    float r = ImGui::GetCurrentWindow()->WindowRounding;
    if (r)
    {
        dl->AddRectFilled(wr.Min, { wr.Min.x + r, wr.Min.y + r }, color);
        dl->AddRectFilled({ wr.Min.x, wr.Max.y - r }, { wr.Min.x + r, wr.Max.y }, color);
        dl->AddRectFilled({ wr.Max.x - r, wr.Min.y }, { wr.Max.x, wr.Min.y + r }, color);
        dl->AddRectFilled({ wr.Max.x - r, wr.Max.y - r }, wr.Max, color);

        ImU32 bg = ImGui::GetColorU32(ImGui::GetStyleColorVec4(ImGuiCol_PopupBg));
        dl->PathArcToFast({ wr.Min.x + r, wr.Min.y + r }, r, 6, 9);
        dl->PathLineTo({ wr.Min.x + r, wr.Min.y + r });
        dl->PathFillConvex(bg);
        dl->PathArcToFast({ wr.Min.x + r, wr.Max.y - r }, r, 3, 6);
        dl->PathLineTo({ wr.Min.x + r, wr.Max.y - r });
        dl->PathFillConvex(bg);
        dl->PathArcToFast({ wr.Max.x - r, wr.Min.y + r }, r, 9, 12);
        dl->PathLineTo({ wr.Max.x - r, wr.Min.y + r });
        dl->PathFillConvex(bg);
        dl->PathArcToFast({ wr.Max.x - r, wr.Max.y - r }, r, 0, 3);
        dl->PathLineTo({ wr.Max.x - r, wr.Max.y - r });
        dl->PathFillConvex(bg);
    }
    dl->PopClipRect();
}

void RenderFilledWindowCorners(ImDrawFlags fl)
{
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImGuiWindow* win = ImGui::GetCurrentWindow();
    ImVec2 pos = ImGui::GetWindowPos();
    ImVec2 size = ImGui::GetWindowSize();
    float r = (win->Flags & ImGuiWindowFlags_Popup) && !(win->Flags & ImGuiWindowFlags_Modal) ?
        ImGui::GetStyle().PopupRounding : ImGui::GetStyle().WindowRounding;
    ImVec2 pad = ImGui::GetStyle().WindowPadding;
    //GetWindowBgColorIdx is not accessible
    ImU32 col = ImGui::GetColorU32((win->Flags & ImGuiWindowFlags_Popup) ? ImGuiCol_PopupBg : ImGuiCol_WindowBg);

    ImGui::PushClipRect(pos, { pos.x + size.x, pos.y + size.y }, false);

    if (fl & ImDrawFlags_RoundCornersBottomLeft)
        dl->AddRectFilled({ pos.x, pos.y + size.y - r }, { pos.x + r, pos.y + size.y }, col);
    if (fl & ImDrawFlags_RoundCornersBottomRight)
        dl->AddRectFilled({ pos.x + size.x - r, pos.y + size.y - r }, { pos.x + size.x, pos.y + size.y }, col);
    if (fl & ImDrawFlags_RoundCornersTopLeft)
        dl->AddRectFilled(pos, { pos.x + r, pos.y + r }, col);
    if (fl & ImDrawFlags_RoundCornersTopRight)
        dl->AddRectFilled({ pos.x + size.x - r, pos.y }, { pos.x + size.x, pos.y + r }, col);

    ImGui::PopClipRect();
}

#ifdef IMRAD_WITH_MINIZIP
std::vector<uint8_t> UnzipAssetData(const std::string& url)
{
    std::vector<uint8_t> buffer;

    //decompose resource url
    if (url.compare(0, 4, "zip:"))
        return buffer;
    size_t i = url.find('.');
    if (i == std::string::npos)
        return buffer;
    i = url.find('/', i + 1);
    if (i == std::string::npos)
        return buffer;
    std::string rname(url.begin() + i + 1, url.end());
    std::string fname(url.begin() + 4, url.begin() + i);

    unzFile zipfh = unzOpen(fname.c_str());
    if (!zipfh)
        return buffer;

    unz_global_info global_info;
    if (unzGetGlobalInfo(zipfh, &global_info) != UNZ_OK)
    {
        unzClose(zipfh);
        return buffer;
    }

    for (size_t i = 0; i < global_info.number_entry; ++i)
    {
        unz_file_info file_info;
        char filename[256];
        if (unzGetCurrentFileInfo(zipfh, &file_info, filename, 256, NULL, 0, NULL, 0) != UNZ_OK) {
            unzGoToNextFile(zipfh);
            continue;
        }
        if (filename != rname) {
            unzGoToNextFile(zipfh);
            continue;
        }
        if (unzOpenCurrentFile(zipfh) != UNZ_OK) {
            break;
        }
        buffer.resize(file_info.uncompressed_size);
        for (size_t pos = 0; pos < buffer.size(); )
        {
            int nbytes = unzReadCurrentFile(zipfh, buffer.data() + pos, 8192);
            if (nbytes < 0)
            {
                buffer.clear();
                unzCloseCurrentFile(zipfh);
                break;
            }
            pos += nbytes;
        }

        unzCloseCurrentFile(zipfh);
        break;
    }

    unzClose(zipfh);
    return buffer;
}
#endif

#ifdef IMRAD_WITH_LOAD_TEXTURE

#ifndef GL_TEXTURE_2D
#error IMRAD_WITH_LOAD_TEXTURE requires OpenGL/ES header to be included *before* IMRAD_H_IMPLEMENTATION
#endif
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

// Simple helper function to load an image into a OpenGL texture with common settings
// https://github.com/ocornut/imgui/wiki/Image-Loading-and-Displaying-Examples
Texture LoadTextureFromFile(const std::string& filename, bool linearX, bool linearY, bool repeatX, bool repeatY)
{
    // Load from file
    Texture tex;
    unsigned char* image_data = nullptr;
#ifdef ANDROID
    auto image = GetAndroidAsset(filename.c_str());
    image_data = stbi_load_from_memory(image.first, image.second, &tex.w, &tex.h, NULL, 4);
#else
#ifdef IMRAD_WITH_MINIZIP
    if (!filename.compare(0, 4, "zip:"))
    {
        auto buffer = UnzipAssetData(filename);
        image_data = stbi_load_from_memory(buffer.data(), (int)buffer.size(), &tex.w, &tex.h, NULL, 4);
    }
    else
#endif
    {
        image_data = stbi_load(filename.c_str(), &tex.w, &tex.h, NULL, 4);
    }
#endif
    if (image_data == NULL)
        return {};

    // Create a OpenGL texture identifier
    GLuint image_texture;
    glGenTextures(1, &image_texture);
    tex.id = (ImTextureID)(intptr_t)image_texture;
    glBindTexture(GL_TEXTURE_2D, image_texture);

    // Setup filtering parameters for display
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, linearX ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, linearY ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, repeatX ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, repeatY ? GL_REPEAT : GL_CLAMP_TO_EDGE);

    // Upload pixels into texture
#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
#endif
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tex.w, tex.h, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    stbi_image_free(image_data);

    return tex;
}
#endif

std::filesystem::path u8path(const std::string& s)
{
#if CPLUSPLUS >= 202002L
    return std::filesystem::path((const char8_t*)s.data(), (const char8_t*)s.data() + s.size());
#else
    return std::filesystem::u8path(s);
#endif
}

std::string u8string(const std::filesystem::path& p)
{
#if CPLUSPLUS >= 202002L
    return std::string((const char*)p.u8string().data());
#else
    return p.u8string();
#endif
}

void SaveStyle(const std::string& spath, const ImGuiStyle* src, const std::map<std::string, std::string>& extra)
{
    const ImGuiStyle* style = src ? src : &ImGui::GetStyle();
    auto stylePath = u8path(spath);
    std::ofstream fout(stylePath);
    if (!fout)
        throw std::runtime_error("can't write '" + stylePath.string() + "'");

    fout << "[colors]\n";
    for (int i = 0; i < ImGuiCol_COUNT; ++i) {
        fout << ImGui::GetStyleColorName(i) << " = ";
        const auto& clr = style->Colors[i];
        fout << int(clr.x * 255) << " " << int(clr.y * 255) << " "
            << int(clr.z * 255) << " " << int(clr.w * 255) << "\n";
    }

    fout << "\n[variables]\n";
#define WRITE_FLT(a) fout << #a " = " << style->a << "\n"
#define WRITE_VEC(a) fout << #a " = " << style->a.x << " " << style->a.y << "\n"

    WRITE_FLT(Alpha);
    WRITE_FLT(DisabledAlpha);
    WRITE_VEC(WindowPadding);
    WRITE_FLT(WindowRounding);
    WRITE_FLT(WindowBorderSize);
    WRITE_VEC(WindowMinSize);
    WRITE_VEC(WindowTitleAlign);
    WRITE_FLT(ChildRounding);
    WRITE_FLT(ChildBorderSize);
    WRITE_FLT(PopupRounding);
    WRITE_FLT(PopupBorderSize);
    WRITE_VEC(FramePadding);
    WRITE_FLT(FrameRounding);
    WRITE_FLT(FrameBorderSize);
    WRITE_VEC(ItemSpacing);
    WRITE_VEC(ItemInnerSpacing);
    WRITE_VEC(CellPadding);
    WRITE_VEC(TouchExtraPadding);
    WRITE_FLT(IndentSpacing);
    WRITE_FLT(ColumnsMinSpacing);
    WRITE_FLT(ScrollbarSize);
    WRITE_FLT(ScrollbarRounding);
    WRITE_FLT(ScrollbarPadding);
    WRITE_FLT(GrabMinSize);
    WRITE_FLT(GrabRounding);
    WRITE_FLT(ImageBorderSize);
#if IMGUI_VERSION_NUM >= 19260
    WRITE_FLT(ImageRounding);
#endif
    WRITE_FLT(TabRounding);
    WRITE_FLT(TabBorderSize);
    WRITE_FLT(TabMinWidthBase);
    WRITE_FLT(TabMinWidthShrink);
    WRITE_FLT(TabCloseButtonMinWidthSelected);
    WRITE_FLT(TabCloseButtonMinWidthUnselected);
    WRITE_FLT(TabBarBorderSize);
    WRITE_FLT(TabBarOverlineSize);
    WRITE_FLT(TreeLinesSize);
    WRITE_FLT(TreeLinesRounding);
    WRITE_VEC(ButtonTextAlign);
    WRITE_VEC(SelectableTextAlign);
    WRITE_FLT(SeparatorTextBorderSize);
    WRITE_VEC(SeparatorTextAlign);
    WRITE_VEC(SeparatorTextPadding);
#undef WRITE_FLT
#undef WRITE_VEC

    //you can popupulate the extra parameter with font definitions like
    // { "fonts.Default", "Roboto-Regular.ttf size 15" }

    std::string lastSection;
    for (const auto& kv : extra)
    {
        size_t i = kv.first.find_last_of('.');
        if (i == std::string::npos)
            continue;
        if (kv.first.substr(0, i) != lastSection) {
            lastSection = kv.first.substr(0, i);
            fout << "\n[" << lastSection << "]\n";
        }
        fout << kv.first.substr(i + 1) << " = " << kv.second << "\n";
    }
}

void LoadStyle(const std::string& spath, float fontScaling, ImGuiStyle* dst, std::map<std::string, ImFont*>* fontMap, std::map<std::string, std::string>* extra)
{
    ImGuiStyle* style = dst ? dst : &ImGui::GetStyle();
    *style = ImGuiStyle();
    auto& io = ImGui::GetIO();
    auto stylePath = u8path(spath);

#ifdef ANDROID
    auto styleData = GetAndroidAsset(spath.c_str());
    std::string styleStr((const char*)styleData.first, styleData.second);
    styleStr.erase(std::remove(styleStr.begin(), styleStr.end(), '\r'), styleStr.end());
    std::istringstream fin(styleStr);
#else
    std::ifstream fin(stylePath);
    if (!fin)
        throw std::runtime_error("Can't read " + stylePath.string());
#endif
    std::string line;
    std::string cat;
    int lastClr = -1;
    std::string lastFont;
    while (std::getline(fin, line))
    {
        if (line.empty() || line[0] == ';' || line[0] == '#')
            continue;
        else if (line[0] == '[' && line.back() == ']')
            cat = line.substr(1, line.size() - 2);
        else
        {
            size_t i1 = line.find_first_not_of("=\t ", 0);
            size_t i2 = line.find_first_of("=\t ", i1);
            if (i1 == std::string::npos || i2 == std::string::npos)
                continue;
            std::string key = line.substr(i1, i2 - i1);
            i1 = line.find_first_not_of("=\t ", i2);
            std::istringstream is(line.substr(i1));

            if (cat == "colors")
            {
                for (int i = lastClr + 1; i != lastClr; i = (i + 1) % ImGuiCol_COUNT)
                    if (key == ImGui::GetStyleColorName(i)) {
                        lastClr = i;
                        int r, g, b, a;
                        is >> r >> g >> b >> a;
                        style->Colors[i].x = r / 255.f;
                        style->Colors[i].y = g / 255.f;
                        style->Colors[i].z = b / 255.f;
                        style->Colors[i].w = a / 255.f;
                        break;
                    }
            }
            else if (cat == "variables")
            {
#define READ_FLT(a) if (key == #a) is >> style->a;
#define READ_VEC(a) if (key == #a) is >> style->a.x >> style->a.y;

                READ_FLT(Alpha);
                READ_FLT(DisabledAlpha);
                READ_VEC(WindowPadding);
                READ_FLT(WindowRounding);
                READ_FLT(WindowBorderSize);
                READ_VEC(WindowMinSize);
                READ_VEC(WindowTitleAlign);
                READ_FLT(ChildRounding);
                READ_FLT(ChildBorderSize);
                READ_FLT(PopupRounding);
                READ_FLT(PopupBorderSize);
                READ_VEC(FramePadding);
                READ_FLT(FrameRounding);
                READ_FLT(FrameBorderSize);
                READ_VEC(ItemSpacing);
                READ_VEC(ItemInnerSpacing);
                READ_VEC(CellPadding);
                READ_VEC(TouchExtraPadding);
                READ_FLT(IndentSpacing);
                READ_FLT(ColumnsMinSpacing);
                READ_FLT(ScrollbarSize);
                READ_FLT(ScrollbarRounding);
                READ_FLT(ScrollbarPadding);
                READ_FLT(GrabMinSize);
                READ_FLT(GrabRounding);
                READ_FLT(ImageBorderSize);
#if IMGUI_VERSION_NUM >= 19260
                READ_FLT(ImageRounding);
#endif
                READ_FLT(TabRounding);
                READ_FLT(TabBorderSize);
                READ_FLT(TabMinWidthBase);
                READ_FLT(TabMinWidthShrink);
                READ_FLT(TabCloseButtonMinWidthSelected);
                READ_FLT(TabCloseButtonMinWidthUnselected);
                READ_FLT(TabBarBorderSize);
                READ_FLT(TabBarOverlineSize);
                READ_FLT(TreeLinesSize);
                READ_FLT(TreeLinesRounding);
                READ_VEC(ButtonTextAlign);
                READ_VEC(SelectableTextAlign);
#if IMGUI_VERSION_NUM >= 19270
                READ_FLT(SeparatorSize);
#endif
                READ_FLT(SeparatorTextBorderSize);
                READ_VEC(SeparatorTextAlign);
                READ_VEC(SeparatorTextPadding);
#undef READ_FLT
#undef READ_VEC
            }
            else if (cat == "fonts")
            {
                std::string fname;
                float size = 0.f;
                ImVec2 goffset;
                bool hasRange = false;
                static std::vector<std::unique_ptr<ImWchar[]>> rngs;

                is >> std::quoted(fname);
                std::string tmp;
                while (is >> tmp)
                {
                    if (tmp == "size")
                        is >> size;
                    else if (tmp == "range") {
                        hasRange = true;
                        //needs to outlive this function
                        rngs.push_back(std::unique_ptr<ImWchar[]>(new ImWchar[3]));
                        is >> rngs.back()[0] >> rngs.back()[1];
                        rngs.back()[2] = 0;
                    }
                    else if (tmp == "goffset") {
                        is >> goffset.x >> goffset.y;
                    }
                }

                ImFontConfig cfg;
                snprintf(cfg.Name, sizeof(cfg.Name), "%s", key.c_str());
                cfg.MergeMode = key == lastFont;
                cfg.GlyphRanges = hasRange ? rngs.back().get() : nullptr;
                cfg.GlyphOffset = { goffset.x * fontScaling, goffset.y * fontScaling };
                ImFont* font;
#ifdef ANDROID
                auto fpath = u8path(fname);
                if (fpath.is_relative())
                    fpath = stylePath.parent_path() / fpath;
                auto font_data = GetAndroidAsset(u8string(fpath).c_str());
                font = io.Fonts->AddFontFromMemoryTTF(font_data.first, font_data.second, size * fontScaling, &cfg);
#else
#ifdef IMRAD_WITH_MINIZIP
                if (!fname.compare(0, 4, "zip:"))
                {
                    auto fpath = u8path(fname.substr(4));
                    if (fpath.is_relative())
                        fpath = stylePath.parent_path() / fpath;
                    auto buffer = UnzipAssetData("zip:" + u8string(fpath));
                    if (buffer.empty())
                        throw std::runtime_error("Can't read '" + u8string(fname) + "'");
                    font = io.Fonts->AddFontFromMemoryTTF(buffer.data(), (int)buffer.size(), size * fontScaling, &cfg);
                }
                else
#endif
                {
                    auto fpath = u8path(fname);
                    if (fpath.is_relative())
                        fpath = stylePath.parent_path() / fpath;
                    if (!std::ifstream(fpath))
                        throw std::runtime_error("Can't read '" + u8string(fpath) + "'");
                    font = io.Fonts->AddFontFromFileTTF(u8string(fpath).c_str(), size * fontScaling, &cfg);
                }
#endif
                if (!font)
                    throw std::runtime_error("Can't load " + fname);
                if (!cfg.MergeMode && fontMap)
                    (*fontMap)[lastFont == "" ? "" : key] = font;

                lastFont = key;
            }
            else if (extra)
            {
                (*extra)[cat + "." + key] = is.str();
            }
        }
    }
    if (fontMap && !(*fontMap).count(""))
        (*fontMap)[""] = io.Fonts->AddFontDefault();
}

ImFont* GetFontByName(const char* name)
{
    if (!*name)
        return ImGui::GetDefaultFont();

    const auto& io = ImGui::GetIO();
    for (const auto& cfg : io.Fonts->Sources) {
        if (cfg.MergeMode)
            continue;
        if (!strcmp(name, cfg.Name))
            return cfg.DstFont;
    }
    return nullptr;
}

ImFont* GetFontByName(const std::string& name)
{
    return GetFontByName(name.c_str());
}

const char* Translate(const char* text)
{
#ifdef IMRAD_WITH_GETTEXT
    return gettext(text);
#else
    return text;
#endif
}

const char* Translate(const char* context, const char* text)
{
#ifdef IMRAD_WITH_GETTEXT
    return pgettext(context, text);
#else
    return text;
#endif
}

const char* Translate(const char* text, const char* plural, int n)
{
#ifdef IMRAD_WITH_GETTEXT
    return ngettext(text, plural, n);
#else
    return n ? plural : text;
#endif
}

const char* Translate(const char* context, const char* text, const char* plural, int n)
{
#ifdef IMRAD_WITH_GETTEXT
    return npgettext(context, text, plural, n);
#else
    return n ? plural : text;
#endif
}

template<class... Ts>
struct overloaded : Ts... { using Ts::operator()...; };
// Deduction guide (required in C++17; automatic for aggregates in C++20)
template<class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

bool IsEqual(const ImVec2& a, const ImVec2& b)
{
    const double eps = 1e-5;
    return std::abs(a.x - b.x) < eps && std::abs(a.y - b.y) < eps;
}

void AccessKit::Begin(const char* label_, const char* desc)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    auto& chain = GetUserData().accData.chain;
    if (std::find(chain.begin(), chain.end(), this) != chain.end())
        IM_ASSERT(0 && "Did you forget to call ImRaad::GetUserData().NewFrame() ?");
    else
        chain.push_back(this);

    idCounter = 1024;
    for (auto& [id, it] : items) {
        it.changed = false;
        it.visible = false;
    }

    const auto* window = ImGui::GetCurrentWindow();
    std::string label = label_;
    size_t i = label.find("##");
    if (i != std::string::npos && i)
        label.resize(i);
    thisNodeId = curParent = window->ID;
    curRadioGroup = 0;
    ImVec2 rmin = ImGui::GetWindowPos();
    ImVec2 rmax{ rmin.x + ImGui::GetWindowSize().x, rmin.y + ImGui::GetWindowSize().y };
    Item& it = items[thisNodeId];
    it.changed = !IsEqual(rmin, it.rmin) || !IsEqual(rmax, it.rmax) ||
        label != it.label || desc != it.desc;
    it.visible = true;
    it.parent = ROOT_NODE_ID;
    it.role =
        (window->Flags & ImGuiWindowFlags_Modal) ? ACCESSKIT_ROLE_DIALOG :
        ACCESSKIT_ROLE_WINDOW;
    it.rmin = rmin;
    it.rmax = rmax;
    it.label = label;
    it.desc = desc;

    if (window->TitleBarHeight) {
        accesskit_node_id titleBarId = thisNodeId | (1ULL << 32);
        DoSetItem(titleBarId, ACCESSKIT_ROLE_TITLE_BAR, "Title bar", "", {}, 0, window->TitleBarRect().Min, window->TitleBarRect().Max);
    }
#endif
}

void AccessKit::End()
{
#ifdef IMRAD_WITH_ACCESS_KIT
    curParent = 0;
#endif
}

void AccessKit::BeginChild(accesskit_role role, const char* label, const char* desc)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    const auto* window = ImGui::GetCurrentWindow();
    bool disabled = ImRad::IsCurrentItemDisabled();
    ImVec2 rmin = ImGui::GetWindowPos();
    ImVec2 rmax{ rmin.x + ImGui::GetWindowSize().x, rmin.y + ImGui::GetWindowSize().y };
    curParent = DoSetItem(window->ID, role, label, desc, {}, 0, rmin, rmax);
#endif
}

void AccessKit::EndChild()
{
#ifdef IMRAD_WITH_ACCESS_KIT
    const auto* window = ImGui::GetCurrentWindow();
    curParent = window->ParentWindow->ID;
#endif
}

void AccessKit::BeginMenuBar(const char* label, const char* desc)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    const auto* window = ImGui::GetCurrentWindow();
    curParent = DoSetItem(GenId(), ACCESSKIT_ROLE_MENU_BAR, label, desc, {}, 0, window->MenuBarRect().Min, window->MenuBarRect().Max);
#endif
}

void AccessKit::EndMenuBar()
{
#ifdef IMRAD_WITH_ACCESS_KIT
    const auto* window = ImGui::GetCurrentWindow();
    curParent = window->ID;
#endif
}

void AccessKit::BeginMenu(const char* label, const char* desc)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    curParent = SetItem(ACCESSKIT_ROLE_MENU_ITEM, label, desc);
#endif
}

void AccessKit::EndMenu()
{
#ifdef IMRAD_WITH_ACCESS_KIT
    const auto* window = ImGui::GetCurrentWindow();
    curParent = window->ID;
#endif
}

void AccessKit::BeginComboBox(const char* label, const char* desc, std::string* value, int flags)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    curParent = SetItem(ACCESSKIT_ROLE_COMBO_BOX, label, desc, value);
    curParent = DoSetItem(GenId(), ACCESSKIT_ROLE_LIST_BOX, "", "", {}, flags, {FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX});
#endif
}

void AccessKit::EndComboBox()
{
#ifdef IMRAD_WITH_ACCESS_KIT
    const auto* parent = &items[curParent];
    if (parent->role == ACCESSKIT_ROLE_LIST_BOX) {
        curParent = parent->parent;
        parent = &items[curParent];
    }
    if (parent->role == ACCESSKIT_ROLE_COMBO_BOX)
        curParent = parent->parent;
#endif
}

void* AccessKit::GetComboPopup()
{
    ImGuiID popupId = ImHashStr("##ComboPopup", 0, ImGui::GetItemID());
    ImGuiWindow* window = nullptr;
    if (ImGui::IsPopupOpen(popupId, ImGuiPopupFlags_None)) {
        ImGuiContext& g = *GImGui;
        for (int i = 0; i < g.OpenPopupStack.Size; i++) {
            const ImGuiPopupData& pd = g.OpenPopupStack[i];
            if (pd.PopupId == popupId && pd.Window)
                return pd.Window;
        }
    }
    return nullptr;
}

void AccessKit::SetComboBox(const char* label, const char* desc, std::string* value, const std::vector<std::string>& items)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    ImGuiWindow* window = (ImGuiWindow*)GetComboPopup();
    if (!window) {
        SetItem(ACCESSKIT_ROLE_COMBO_BOX, label, desc, value);
        return;
    }
    BeginComboBox(label, desc, value);
    float sp2 = 0.5f * ImGui::GetStyle().ItemSpacing.y;
    float h = ImGui::GetFontSize() + ImGui::GetStyle().ItemSpacing.y;
    float rminx = window->WorkRect.Min.x;
    float rmaxx = window->WorkRect.Max.x;
    for (size_t i = 0; i < items.size(); ++i) {
        ImGuiID id = window->GetID(items[i].c_str());
        float y = window->WorkRect.Min.y + i * h - sp2 - window->Scroll.y;
        DoSetItem(id, ACCESSKIT_ROLE_LIST_BOX_OPTION, items[i].c_str(), "", {}, 0, ImVec2{rminx, y}, ImVec2{rmaxx, y + h});
    }
    EndComboBox();
#endif
}

void AccessKit::SetComboBox(const char* label, const char* desc, std::string* value, const char* items)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    ImGuiWindow* window = (ImGuiWindow*)GetComboPopup();
    if (!window) {
        SetItem(ACCESSKIT_ROLE_COMBO_BOX, label, desc, value);
        return;
    }
    BeginComboBox(label, desc, value);
    float sp2 = 0.5f * ImGui::GetStyle().ItemSpacing.y;
    float h = ImGui::GetFontSize() + ImGui::GetStyle().ItemSpacing.y;
    float rminx = window->WorkRect.Min.x;
    float rmaxx = window->WorkRect.Max.x;
    const char* p = items;
    for (int = 0; *p; ++i) {
        ImGuiID id = window->GetID(p);
        float y = window->WorkRect.Min.y + i * h - sp2 - window->Scroll.y;
        DoSetItem(id, ACCESSKIT_ROLE_LIST_BOX_OPTION, p, "", {}, 0, ImVec2{ rminx, y }, ImVec2{ rmaxx, y + h });
        p += strlen(p) + 1;
    }
    EndComboBox();
#endif
}

void AccessKit::SetRadioButton(const char* label, const char* desc, const char* groupLabel, bool value, int flags)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    if (!curRadioGroup || items[curRadioGroup].label != groupLabel)
        curRadioGroup = DoSetItem(GenId(), ACCESSKIT_ROLE_RADIO_GROUP, groupLabel, "", {}, 0, {FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX});
    SetItem(ACCESSKIT_ROLE_RADIO_BUTTON, label, desc, value, flags);
#endif
}

//template <class T = std::monostate>
accesskit_node_id AccessKit::SetItem(accesskit_role role, const char* label, const char* desc, Item::value_type&& value, int flags)
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return 0;
#else
    auto& accData = GetUserData().accData;
    accesskit_node_id id = ImGui::GetItemID();
    auto ev = std::find_if(accData.events.begin(), accData.events.end(), [id](const auto& ev) {
        return ev.type == ACCESSKIT_ACTION_FOCUS && ev.targetId == id;
        });
    if (ev != accData.events.end()) {
        //ImGui::SetKeyboardFocusHere(-1); sets Input to active which prevents modifications of variable externally
        //so use SetFocusID instead
        ImGui::SetFocusID((ImGuiID)id, ImGui::GetCurrentWindow());
        accData.events.erase(ev);
    }

    if (!id)
        id = GenId();
    if (ImGui::IsItemFocused()) //asking here assures focused item is registered
        accData.focus = id;
    if (ImRad::IsCurrentItemDisabled())
        flags |= Item::Disabled;
    ImVec2 rmin = ImGui::GetItemRectMin();
    ImVec2 rmax = ImGui::GetItemRectMax();
    DoSetItem(id, role, label, desc, std::move(value), flags, rmin, rmax);

    ev = std::find_if(accData.events.begin(), accData.events.end(), [id](const auto& ev) {
        return (ev.type == ACCESSKIT_ACTION_CLICK ||
            ev.type == ACCESSKIT_ACTION_EXPAND ||
            ev.type == ACCESSKIT_ACTION_COLLAPSE) &&
            ev.targetId == id;
        });
    if (ev != accData.events.end()) {
        ImGui::GetIO().AddMousePosEvent((rmin.x + rmax.x) / 2, (rmin.y + rmax.y) / 2);
        ImGui::GetIO().AddMouseButtonEvent(ImGuiMouseButton_Left, true);
        ImGui::GetIO().AddMouseButtonEvent(ImGuiMouseButton_Left, false);
        accData.events.erase(ev);
    }
    ev = std::find_if(accData.events.begin(), accData.events.end(), [id](const auto& ev) {
        return ev.type == ACCESSKIT_ACTION_SET_VALUE && ev.targetId == id;
        });
    if (ev != accData.events.end()) {
        //need to clear active state to be able to persist the change
        if (ImGui::GetActiveID() == id)
            ImGui::ClearActiveID();
        const Item& it = items[id];
        std::visit(overloaded{
            [&](int* ptr) { *ptr = std::stoi(ev->value); },
            [&](float* ptr) { *ptr = std::stof(ev->value); },
            [&](double* ptr) { *ptr = std::stod(ev->value); },
            [&](std::string* ptr) { *ptr = ev->value; },
            [](auto&&) {}
            }, it.value);
        accData.events.erase(ev);
    }

    return id;
#endif
}

void AccessKit::BuildUpdate(accesskit_tree_update* update, accesskit_node* root)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    const auto& accData = GetUserData().accData;
    //detect hidden items
    std::vector<accesskit_node_id> removeIds;
    for (auto& [id, it] : items) {
        if (!it.visible) {
            removeIds.push_back(id);
            accesskit_node_id parentId = it.parent;
            while (parentId != ROOT_NODE_ID) {
                Item& itp = items[parentId];
                itp.changed = true;
                parentId = itp.parent;
            }
        }
        else if (accData.updateAll) {
            it.changed = true;
        }
    }
    //send changed items
    struct ParentData {
        accesskit_node* node = nullptr;
        std::vector<std::pair<accesskit_role, accesskit_node_id>> children;
    };
    std::unordered_map<accesskit_node_id, ParentData> parents;
    parents[ROOT_NODE_ID].node = root;
    for (const auto& [id, it] : items) {
        if (parents.count(id)) //already processed
            continue;
        if (!it.visible)
            continue;

        //add to the parent
        if (it.parent == ROOT_NODE_ID) {
            //accesskit_node_push_child(root, id); //root is always updated
            parents[ROOT_NODE_ID].children.push_back({ it.role, id });
        }
        else if (it.changed || items[it.parent].changed || parents.count(it.parent)) {
            //accesskit_node* pnode = parents[it.parent].node;
            if (!parents.count(it.parent)) {
                accesskit_node_id parentId = it.parent;
                accesskit_node_id prevParentId = 0;
                accesskit_role prevParentRole;
                while (parentId != ROOT_NODE_ID && !parents[parentId].node) {
                    const Item& itp = items[parentId];
                    //assert(itp.changed);
                    ParentData& par = parents[parentId];
                    par.node = BuildNode(itp);
                    if (prevParentId)
                        //accesskit_node_push_child(pnode, prevParentId);
                        par.children.push_back({ prevParentRole, prevParentId });
                    prevParentId = parentId;
                    prevParentRole = itp.role;
                    parentId = itp.parent;
                }
                ParentData& par = parents[parentId];
                par.children.push_back({ prevParentRole, prevParentId });
                /*if (parentId == ROOT_NODE_ID)
                    accesskit_node_push_child(root, prevParentId);
                else
                    accesskit_node_push_child(parents[parentId], prevParentId);
                pnode = parents[it.parent];*/
            }
            parents[it.parent].children.push_back({ it.role, id });
            //accesskit_node_push_child(pnode, id);
        }

        //build node
        if (it.changed) {
            accesskit_node* node = BuildNode(it);
            if (id == thisNodeId ||
                it.role == ACCESSKIT_ROLE_PANE ||
                it.role == ACCESSKIT_ROLE_MENU_BAR ||
                it.role == ACCESSKIT_ROLE_MENU ||
                it.role == ACCESSKIT_ROLE_TOOLBAR ||
                it.role == ACCESSKIT_ROLE_RADIO_GROUP ||
                it.role == ACCESSKIT_ROLE_COMBO_BOX ||
                it.role == ACCESSKIT_ROLE_EDITABLE_COMBO_BOX ||
                it.role == ACCESSKIT_ROLE_LIST_BOX ||
                (it.role == ACCESSKIT_ROLE_MENU_ITEM && (it.flags & Item::HasChildren)))
            {
                parents[id].node = node; //push later when all children are filled
            }
            else {
                accesskit_tree_update_push_node(update, id, node);
            }
        }
    }
    for (auto id : removeIds) {
        items.erase(id);
    }
    //push parents after all children all filled
    for (const auto& [id, par] : parents) {
        for (const auto& ch : par.children) {
            if (ch.first != ACCESSKIT_ROLE_MENU && ch.first != ACCESSKIT_ROLE_MENU_BAR)
                accesskit_node_push_child(par.node, ch.second);
        }
        //menus should go last so they get priority in hit testing over items behind it
        for (const auto& ch : par.children) {
            if (ch.first == ACCESSKIT_ROLE_MENU || ch.first == ACCESSKIT_ROLE_MENU_BAR)
                accesskit_node_push_child(par.node, ch.second);
        }
        if (id != ROOT_NODE_ID)
            accesskit_tree_update_push_node(update, id, par.node);
    }
#endif
}

accesskit_node_id AccessKit::GenId()
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return 0;
#else
    auto* window = ImGui::GetCurrentWindow();
    accesskit_node_id id = window->ID | ((uint64_t)idCounter << 32);
    ++idCounter;
    return id;
#endif
}

accesskit_node_id AccessKit::DoSetItem(accesskit_node_id id, accesskit_role role, const char* label_, const char* desc, Item::value_type&& value, int flags, const ImVec2& rmin, const ImVec2& rmax)
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return 0;
#else
    accesskit_node_id parent =
        role == ACCESSKIT_ROLE_RADIO_BUTTON ? curRadioGroup :
        curParent;
    std::string_view labelsv = label_;
    size_t i = labelsv.find("##");
    std::string label(labelsv.substr(0, i));
    if (label == "" && i != std::string::npos) {
        label = i + 2 < labelsv.size() && labelsv[i + 2] == '#' ? labelsv.substr(i + 3) : labelsv.substr(i + 2);
    }

    Item& it = items[id];
    it.changed = parent != it.parent || role != it.role ||
        label != it.label;
    if (Item::value_type(value) != it.value)
        it.changed = true;
    if ((flags & Item::UserFlagsMask) != (it.flags & Item::UserFlagsMask))
        it.changed = true;
    if (rmin.x < rmax.x && (!IsEqual(rmin, it.rmin) || !IsEqual(rmax, it.rmax)))
        it.changed = true;
    it.visible = true;
    it.parent = parent;
    it.role = role;
    it.rmin = rmin;
    it.rmax = rmax;
    it.label = label;
    it.flags = flags;
    it.value = std::move(value);

    //update radio button group
    if (role == ACCESSKIT_ROLE_RADIO_BUTTON) {
        auto& parent = items[it.parent];
        parent.rmin = ImMin(parent.rmin, it.rmin);
        parent.rmax = ImMax(parent.rmax, it.rmax);
    }
    if (role == ACCESSKIT_ROLE_LIST_BOX_OPTION) {
        auto& parent = items[it.parent];
        parent.rmin = ImMin(parent.rmin, it.rmin);
        parent.rmax = ImMax(parent.rmax, it.rmax);
        items[parent.parent].flags |= Item::HasChildren;
    }
    if (role == ACCESSKIT_ROLE_MENU_ITEM) {
        auto& parent = items[it.parent];
        parent.flags |= Item::HasChildren;
    }
    //propagate change upward so all children IDs gets submitted in update
    if (it.changed) {
        auto parentId = it.parent;
        while (parentId != ROOT_NODE_ID) {
            auto& parent = items[parentId];
            parent.changed = true;
            parentId = parent.parent;
        }
    }

    return id;
#endif
}

std::string AccessKit::GetValueStr(const Item& it)
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return {};
#else
    return std::visit(overloaded{
        [](std::monostate) { return std::string(); },
        [](std::string* ptr) { return *ptr; },
        [](auto* ptr) { return std::to_string(*ptr); },
        [](const auto& val) {
            if constexpr (std::is_same_v<std::decay_t<decltype(val)>, std::string>)
                return val;
            else
                return std::to_string(val);
        }
        }, it.value);
#endif
}

double AccessKit::GetValueNumeric(const Item& it)
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return {};
#else
    return std::visit(overloaded{
        [](auto&&) { return 0.0; },
        [](int val) { return (double)val; },
        [](float val) { return (double)val; },
        [](double val) { return val; },
        [](int* val) { return (double)*val; },
        [](float* val) { return (double)*val; },
        [](double* val) { return *val; }
        }, it.value);
#endif
}

std::pair<accesskit_node*, accesskit_tree_update*>
AccessKit::BuildRoot(const char* label)
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return { nullptr, nullptr };
#else
    accesskit_node* root = accesskit_node_new(ACCESSKIT_ROLE_WINDOW);
    accesskit_vec2 inset = {};
    accesskit_node_set_transform(
        root, accesskit_affine_mul(accesskit_affine_translate(inset),
            accesskit_affine_scale(1.0)));
    accesskit_node_set_label(root, label);
    accesskit_tree_update* update = accesskit_tree_update_with_capacity_and_focus(10, GetUserData().accData.focus);
    accesskit_tree_info* tree = accesskit_tree_info_new(ROOT_NODE_ID);
    accesskit_tree_info_set_toolkit_name(tree, "imrad");
    accesskit_tree_update_set_tree_info(update, tree);
    return { root, update };
#endif
}

accesskit_node* AccessKit::BuildNode(const Item& it)
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return nullptr;
#else
    accesskit_node* node = accesskit_node_new(it.role);
    accesskit_rect rect{ it.rmin.x, it.rmin.y, it.rmax.x, it.rmax.y };
    if (it.role != ACCESSKIT_ROLE_LIST_BOX) //todo
        accesskit_node_set_bounds(node, rect);
    if (it.flags & Item::Disabled)
        accesskit_node_set_disabled(node);
    if (it.flags & Item::ReadOnly)
        accesskit_node_set_read_only(node);
    if (it.flags & Item::Required)
        accesskit_node_set_required(node);
    //accesskit_node_set_description(node, );

    switch (it.role) {
    case ACCESSKIT_ROLE_WINDOW:
    case ACCESSKIT_ROLE_DIALOG:
    case ACCESSKIT_ROLE_ALERT_DIALOG:
        accesskit_node_set_label(node, it.label.c_str());
        if (it.role != ACCESSKIT_ROLE_WINDOW)
            accesskit_node_set_modal(node);
        break;
    case ACCESSKIT_ROLE_TITLE_BAR:
    case ACCESSKIT_ROLE_MENU_BAR:
    case ACCESSKIT_ROLE_TOOLBAR:
    case ACCESSKIT_ROLE_PANE:
        accesskit_node_set_label(node, it.label.c_str());
        break;
    case ACCESSKIT_ROLE_MENU_ITEM:
    case ACCESSKIT_ROLE_MENU_ITEM_CHECK_BOX:
        accesskit_node_set_label(node, it.label.c_str());
        if (std::holds_alternative<bool>(it.value)) {
            accesskit_node_set_toggled(node,
                std::get<bool>(it.value) ? accesskit_toggled::ACCESSKIT_TOGGLED_TRUE :
                accesskit_toggled::ACCESSKIT_TOGGLED_FALSE
            );
        }
        //accesskit_node_set_keyboard_shortcut(node, );
        accesskit_node_add_action(node, ACCESSKIT_ACTION_FOCUS);
        accesskit_node_add_action(node, ACCESSKIT_ACTION_CLICK);
        break;
    case ACCESSKIT_ROLE_LABEL:
        accesskit_node_set_value(node, it.label.c_str());
        break;
    case ACCESSKIT_ROLE_BUTTON:
    case ACCESSKIT_ROLE_DEFAULT_BUTTON:
        accesskit_node_set_label(node, it.label.c_str());
        accesskit_node_add_action(node, ACCESSKIT_ACTION_FOCUS);
        accesskit_node_add_action(node, ACCESSKIT_ACTION_CLICK);
        break;
    case ACCESSKIT_ROLE_TEXT_INPUT:
    case ACCESSKIT_ROLE_MULTILINE_TEXT_INPUT:
    case ACCESSKIT_ROLE_PASSWORD_INPUT:
    case ACCESSKIT_ROLE_EMAIL_INPUT:
    case ACCESSKIT_ROLE_PHONE_NUMBER_INPUT:
    case ACCESSKIT_ROLE_SEARCH_INPUT:
        accesskit_node_set_label(node, it.label.c_str());
        accesskit_node_set_value(node, GetValueStr(it).c_str());
        //accesskit_node_set_text_selection(node, accesskit_text_selection{});
        //accesskit_node_set_font_family
        //accesskit_node_set_font_size
        //accesskit_node_set_font_weight
        //accesskit_node_set_foreground_color
        accesskit_node_add_action(node, ACCESSKIT_ACTION_FOCUS);
        accesskit_node_add_action(node, ACCESSKIT_ACTION_SET_VALUE);
        accesskit_node_add_action(node, ACCESSKIT_ACTION_REPLACE_SELECTED_TEXT);
        break;
    case ACCESSKIT_ROLE_NUMBER_INPUT:
        accesskit_node_set_label(node, it.label.c_str());
        accesskit_node_set_numeric_value(node, GetValueNumeric(it));
        //accesskit_node_set_text_selection(node, accesskit_text_selection{});
        //accesskit_node_set_font_family
        //accesskit_node_set_font_size
        //accesskit_node_set_font_weight
        //accesskit_node_set_foreground_color
        accesskit_node_add_action(node, ACCESSKIT_ACTION_FOCUS);
        accesskit_node_add_action(node, ACCESSKIT_ACTION_SET_VALUE);
        accesskit_node_add_action(node, ACCESSKIT_ACTION_REPLACE_SELECTED_TEXT);
        break;
    case ACCESSKIT_ROLE_CHECK_BOX:
    case ACCESSKIT_ROLE_RADIO_BUTTON:
        accesskit_node_set_label(node, it.label.c_str());
        if (it.flags & Item::MixedValue)
            accesskit_node_set_toggled(node, accesskit_toggled::ACCESSKIT_TOGGLED_MIXED);
        else if (std::holds_alternative<bool>(it.value) && std::get<bool>(it.value))
            accesskit_node_set_toggled(node, accesskit_toggled::ACCESSKIT_TOGGLED_TRUE);
        else
            accesskit_node_set_toggled(node, accesskit_toggled::ACCESSKIT_TOGGLED_FALSE);
        accesskit_node_add_action(node, ACCESSKIT_ACTION_CLICK);
        break;
    case ACCESSKIT_ROLE_RADIO_GROUP:
        accesskit_node_set_label(node, it.label.c_str());
        break;
    case ACCESSKIT_ROLE_COMBO_BOX:
    case ACCESSKIT_ROLE_EDITABLE_COMBO_BOX:
        accesskit_node_set_label(node, it.label.c_str());
        accesskit_node_set_value(node, GetValueStr(it).c_str());
        accesskit_node_set_expanded(node, it.flags & Item::HasChildren);
        //accesskit_node_set_active_descendant(node, );
        //accesskit_node_set_has_popup(node, accesskit_has_popup::ACCESSKIT_HAS_POPUP_LISTBOX);
        accesskit_node_add_action(node, ACCESSKIT_ACTION_FOCUS);
        if (it.flags & Item::HasChildren)
            accesskit_node_add_action(node, ACCESSKIT_ACTION_COLLAPSE);
        else
            accesskit_node_add_action(node, ACCESSKIT_ACTION_EXPAND);
        break;
    case ACCESSKIT_ROLE_LIST_BOX:
        break;
    case ACCESSKIT_ROLE_LIST_BOX_OPTION:
        accesskit_node_set_label(node, it.label.c_str());
        if (std::holds_alternative<bool>(it.value))
            accesskit_node_set_selected(node, std::get<bool>(it.value));
        accesskit_node_add_action(node, ACCESSKIT_ACTION_CLICK);
        break;
    }

    return node;
#endif
}

accesskit_tree_update* AccessKit::UpdateIfActive(void*)
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return nullptr;
#else
    auto [root, update] = ImRad::AccessKit::BuildRoot("TODO");
    for (AccessKit* acc : GetUserData().accData.chain) {
        acc->BuildUpdate(update, root);
    }
    accesskit_tree_update_push_node(update, ImRad::AccessKit::ROOT_NODE_ID, root);
    GetUserData().accData.updateAll = false;
    return update;
#endif
}

//called by AccessKit, we send our regular update later
//but force all changed to avoid error of unknown children
accesskit_tree_update* AccessKit::ActivationHandler(void*)
{
#ifndef IMRAD_WITH_ACCESS_KIT
    return nullptr;
#else
    GetUserData().accData.updateAll = true;
    return nullptr;
#endif
}

void AccessKit::ActionHandler(accesskit_action_request* request, void*)
{
#ifdef IMRAD_WITH_ACCESS_KIT
    IOUserData::AccData::Event ev;
    ev.type = request->action;
    ev.targetId = request->target_node;
    if (request->action == ACCESSKIT_ACTION_SET_VALUE) {
        if (request->data.value.tag == ACCESSKIT_ACTION_DATA_VALUE)
            ev.value = request->data.value.value;
        else if (request->data.value.tag == ACCESSKIT_ACTION_DATA_NUMERIC_VALUE)
            ev.value = std::to_string(request->data.value.numeric_value);
    }
    GetUserData().accData.events.push_back(std::move(ev));
    accesskit_action_request_free(request);
#endif
}

void AccessKit::DeactivationHandler(void*)
{
}

} // namespace

#endif