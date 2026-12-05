// Generated with ImRAD 0.10-WIP
// visit https://github.com/tpecholt/imrad

#pragma once
#include "imrad.h"

class AboutDlg
{
public:
    /// @begin interface
    void OpenPopup(std::function<void(ImRad::ModalResult)> clb = [](ImRad::ModalResult){});
    void ClosePopup(ImRad::ModalResult mr = ImRad::Cancel);
    void Draw();

    /// @end interface

    void OpenURL();

private:
    /// @begin impl
    void DrawPopups();
    void Init();
    void HoverURL();

    ImGuiID _ID = 0;
    ImRad::ModalResult _modalResult;
    std::function<void(ImRad::ModalResult)> _callback;
    ImRad::Texture value1;
    /// @end impl
};

extern AboutDlg aboutDlg;
