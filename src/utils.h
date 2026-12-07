#pragma once

#include <cmath>
#include <imgui.h>
#include <iostream>
#include <vector>

// std::filesystem is only available in libc++ from NDK r22 on. The Android
// port must also build with older NDKs (r17), so fall back to the vendored
// single-header ghc::filesystem there. See 3rdparty/ghc-filesystem.
#if !defined(ANDROID) && defined(__has_include)
  #if __has_include(<filesystem>)
    #define IMRAD_HAVE_STD_FILESYSTEM 1
  #endif
#endif

#ifdef IMRAD_HAVE_STD_FILESYSTEM
  #include <filesystem>
  namespace fs = std::filesystem;
#else
  #include <ghc/filesystem.hpp>
  namespace fs = ghc::filesystem;
  #define IMRAD_FS_IS_GHC 1
#endif

#include <version.h>
inline const std::string VER_STR = "ImRAD " IMRAD_VERSION;
inline const std::string GITHUB_URL = "https://github.com/tpecholt/imrad";
inline const std::string CUR_ITEM_SYMBOL = "$item";
inline const std::string CUR_INDEX_SYMBOL = "$index";
inline const std::string DEFAULT_CFG_NAME = "(Default)";

struct GLFWwindow;
extern float uiFontSize;
#ifndef ANDROID
extern GLFWwindow* glfwWindow;
#endif
enum ProgramState { Run, Init, Shutdown };
extern ProgramState programState;

//-----------------------------------------------------------------------

inline ImVec2 operator+ (const ImVec2& a, const ImVec2& b)
{
    return ImVec2(a.x + b.x, a.y + b.y);
}

inline ImVec2 operator- (const ImVec2& a, const ImVec2& b)
{
    return ImVec2(a.x - b.x, a.y - b.y);
}

inline ImVec2 operator* (const ImVec2& a, float f)
{
    return { a.x * f, a.y * f };
}

inline ImVec2 operator* (float f, const ImVec2& a)
{
    return a * f;
}

inline ImVec2 operator/ (const ImVec2& a, float f)
{
    return { a.x / f, a.y / f };
}

inline ImVec2& operator+= (ImVec2& a, const ImVec2& b)
{
    a = a + b;
    return a;
}

inline ImVec2& operator*= (ImVec2& a, float f)
{
    a = a * f;
    return a;
}

inline ImVec2& operator/= (ImVec2& a, float f)
{
    a = a / f;
    return a;
}

inline float Norm(const ImVec2& a)
{
    return std::sqrt(a.x * a.x + a.y*a.y);
}

//-----------------------------------------------------------------------

inline std::string operator+ (const std::string& s, std::string_view t)
{
    std::string ss = s;
    ss += t;
    return ss;
}

inline std::string operator+ (std::string_view t, const std::string& s)
{
    std::string ss = s;
    ss.insert(0, t);
    return ss;
}

inline std::ostream& operator<< (std::ostream& os, std::string_view t)
{
    os.write(t.data(), t.size());
    return os;
}

inline bool starts_with(std::string_view str, std::string_view s)
{
    return !str.compare(0, s.size(), s);
}

inline bool ends_with(std::string_view str, std::string_view s)
{
    return str.size() >= s.size() && !str.compare(str.size() - s.size(), s.size(), s);
}

//----------------------------------------------------------------------

template <class T>
inline void HashCombineData(ImU32& hash, T data)
{
    extern IMGUI_API ImGuiID ImHashData(const void* data, size_t data_size, ImGuiID seed);
    hash = ImHashData(&data, sizeof(data), hash);
}

int ParseVersion(const std::string& str);

bool ShellExec(const std::string& path);

int DefaultCharFilter(ImGuiInputTextCallbackData* data);

ImVec2 IncWrapText(const ImVec2& dpos, const char* s, const char* text_end, float wrap_width, float scale);

std::string CodeShortcut(std::string_view sh);
std::string ParseShortcut(std::string_view line);

bool IsAscii(std::string_view str);
std::string Trim(std::string_view str);
std::string Replace(std::string_view s, std::string_view sold, std::string_view snew);

fs::path u8path(std::string_view s);
std::string u8string(const fs::path& p);
std::string generic_u8string(const fs::path& p);
bool path_cmp(const std::string& a, const std::string& b);

void AddDashedLine(ImDrawList* draw_list, const ImVec2& p1, const ImVec2& p2, ImU32 col, float thickness = 1.0f, float dash_len = 8.0f, float gap_len = 4.0f);