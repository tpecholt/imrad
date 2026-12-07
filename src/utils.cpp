#include "utils.h"
#include "platform.h"
#include "node_standard.h"
#include "binding_input.h"
#if WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <shellapi.h>
#endif
#undef min
#undef max

float uiFontSize = 15;
#ifndef ANDROID
GLFWwindow* glfwWindow = nullptr;
#endif
ProgramState programState;

//ImRAD 0.10-WIP -> 1000
//imrad-0.9.1 -> 901
int ParseVersion(const std::string& str)
{
    std::string s = str.substr(str.find_first_of("0123456789"));
    stx::replace(s, '.', ' ');
    std::istringstream is(s);
    int num;
    int ver = 0;
    int parts = 0;
    while (is >> num) {
        ver = ver * 100 + num;
        ++parts;
    }
    for (; parts < 3; ++parts)
        ver *= 100;
    return ver;
}

bool ShellExec(const std::string& path)
{
#if defined(WIN32)
    return (uintptr_t)ShellExecuteW(nullptr, L"open", u8path(path).c_str(), nullptr, nullptr, SW_SHOWNORMAL) > 32;
#elif defined(ANDROID)
    return OpenInShell(path); //implemented in app/platform_android.cpp
#else
    return system(("xdg-open " + path).c_str()) == 0;
#endif
}

int DefaultCharFilter(ImGuiInputTextCallbackData* data)
{
    //always map numpad decimal point to . (all expressions are in C)
    //int localeDP = *localeconv()->decimal_point;
    if (data->EventChar == ',' && ImGui::IsKeyDown(ImGuiKey_KeypadDecimal))
        data->EventChar = '.';
    return 0;
}

ImVec2 IncWrapText(const ImVec2& dpos, const char* s, const char* text_end, float wrap_width, float scale)
{
    ImFont* font = ImGui::GetFont();
    ImFontBaked* baked = ImGui::GetFontBaked();
    float fontSize = ImGui::GetFontSize();
    const float line_height = fontSize * scale;
    float line_width = dpos.x;
    float text_height = dpos.y;
    const char* word_wrap_eol = NULL;
    const char* real_end = s + strlen(s);
    while (s < text_end)
    {
        // Calculate how far we can render. Requires two passes on the string data but keeps the code simple and not intrusive for what's essentially an uncommon feature.
        if (!word_wrap_eol)
        {
            word_wrap_eol = font->CalcWordWrapPositionA(scale, s, real_end, wrap_width - line_width);
        }

        if (s >= word_wrap_eol)
        {
            text_height += line_height;
            line_width = 0.0f;
            word_wrap_eol = NULL;
            //Wrapping skips upcoming blanks
            while (s < text_end && ImCharIsBlankA(*s))
                s++;
            if (*s == '\n')
                s++;
            continue;
        }

        // Decode and advance source
        const char* prev_s = s;
        unsigned int c = (unsigned int)*s;
        if (c < 0x80)
            s += 1;
        else
            s += ImTextCharFromUtf8(&c, s, text_end);

        if (c < 32)
        {
            if (c == '\n')
            {
                text_height += line_height;
                line_width = 0.0f;
                continue;
            }
            if (c == '\r')
                continue;
        }

        const ImFontGlyph* glyph = baked->FindGlyph((ImWchar)c);
        if (!glyph)
            continue;
        const float char_width = glyph->AdvanceX * scale;
        line_width += char_width;
    }

    if (s == word_wrap_eol)
    {
        text_height += line_height;
        line_width = 0.0f;
    }

    return { line_width, text_height };
}

std::string CodeShortcut(std::string_view sh)
{
    if (sh.empty())
        return "";
    size_t i = -1;
    std::string code;
    while (true)
    {
        size_t j = sh.find_first_of("+-", i + 1);
        if (j == std::string::npos)
            j = sh.size();
        std::string key(sh.substr(i + 1, j - i - 1));
        if (key.empty() && j < sh.size()) //like in ctrl-+
            key = sh[j];
        stx::erase_if(key, [](char c) { return std::isspace(c); });
        if (key.empty())
            break;
        std::string lk = key;
        stx::for_each(lk, [](char& c) { c = std::tolower(c); });
        //todo
        if (lk == "ctrl")
            code += "ImGuiMod_Ctrl";
        else if (lk == "alt")
            code += "ImGuiMod_Alt";
        else if (lk == "shift")
            code += "ImGuiMod_Shift";
        else if (key == "+")
            code += "ImGuiKey_Equal";
        else if (key == "-")
            code += "ImGuiKey_Minus";
        else if (key == ".")
            code += "ImGuiKey_Period";
        else if (key == ",")
            code += "ImGuiKey_Comma";
        else if (key == "/")
            code += "ImGuiKey_Slash";
        else
            code += std::string("ImGuiKey_")
            + (char)std::toupper(key[0])
            + key.substr(1);
        code += " | ";
        i = j;
        if (j == sh.size())
            break;
    }
    if (code.size())
        code.resize(code.size() - 3);
    return code;
}

std::string ParseShortcut(std::string_view line)
{
    std::string sh;
    size_t i = 0;
    while (true)
    {
        size_t j1 = line.find("ImGuiKey_", i);
        size_t j2 = line.find("ImGuiMod_", i);
        if (j1 == std::string::npos && j2 == std::string::npos)
            break;
        if (j1 < j2)
            i = j1 + 9;
        else
            i = j2 + 9;
        for (; i < line.size(); ++i)
        {
            if (!isalnum(line[i]))
                break;
            sh += line[i];
        }
        sh += "+";
    }
    if (sh.size())
        sh.pop_back();
    return sh;
}

bool IsAscii(std::string_view str)
{
    return !stx::count_if(str, [](char c) { return c < 0; });
}

std::string Trim(std::string_view str)
{
    size_t i1, i2;
    for (i1 = 0; i1 < str.size(); ++i1)
        if (str[i1] < 0 || !std::isspace(str[i1]))
            break;
    for (i2 = str.size() - 1; i2 < str.size(); --i2)
        if (str[i2] < 0 || !std::isspace(str[i2]))
            break;
    return std::string(str.substr(i1, i2 - i1 + 1));
}

std::string Replace(std::string_view s, std::string_view sold, std::string_view snew)
{
    std::string out;
    size_t i = 0;
    while (i < s.size()) {
        size_t j = s.find(sold, i);
        if (j == std::string::npos)
            break;
        out += s.substr(i, j - i);
        out += snew;
        i = j + sold.size();
    }
    out += s.substr(i);
    return out;
}

fs::path u8path(std::string_view s)
{
#if __cplusplus >= 202002L && !defined(IMRAD_FS_IS_GHC)
    return fs::path((const char8_t*)s.data(), (const char8_t*)s.data() + s.size());
#elif defined(IMRAD_FS_IS_GHC)
    return fs::u8path(s.data());
#else
    return fs::u8path(s);
#endif
}

std::string u8string(const fs::path& p)
{
#if __cplusplus >= 202002L && !defined(IMRAD_FS_IS_GHC)
    return std::string((const char*)p.u8string().data());
#else
    return p.u8string();
#endif
}

std::string generic_u8string(const fs::path& p)
{
#if __cplusplus >= 202002L && !defined(IMRAD_FS_IS_GHC)
    return std::string((const char*)p.generic_u8string().data());
#else
    return p.generic_u8string();
#endif
}

bool path_cmp(const std::string& a, const std::string& b)
{
    size_t n = std::min(a.size(), b.size());
    for (size_t i = 0; i < n; ++i)
    {
        int ca = a[i];
        int cb = b[i];
        if (ca >= 'a' && ca <= 'z')
            ca += 'A' - 'a';
        if (cb >= 'a' && cb <= 'z')
            cb += 'A' - 'a';
        if (ca != cb)
            return ca < cb;
    }
    return b.size() > a.size();
}

void AddDashedLine(ImDrawList* draw_list, const ImVec2& p1, const ImVec2& p2, ImU32 col, float thickness, float dash_len, float gap_len)
{
    ImVec2 diff = ImVec2(p2.x - p1.x, p2.y - p1.y);
    float total_len = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    if (total_len <= 0.001f)
        return;

    ImVec2 dir = ImVec2(diff.x / total_len, diff.y / total_len);
    float step = dash_len + gap_len;

    for (float dist = 0.0f; dist < total_len; dist += step)
    {
        float end_dist = (dist + dash_len < total_len) ? (dist + dash_len) : total_len;
        ImVec2 start = ImVec2(p1.x + dir.x * dist, p1.y + dir.y * dist);
        ImVec2 end = ImVec2(p1.x + dir.x * end_dist, p1.y + dir.y * end_dist);
        draw_list->AddLine(start, end, col, thickness);
    }
}