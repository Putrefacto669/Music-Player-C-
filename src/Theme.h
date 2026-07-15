#pragma once
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <string>
#include <vector>

namespace Theme {

    constexpr int WINDOW_WIDTH = 900;
    constexpr int WINDOW_HEIGHT = 600;

    constexpr COLORREF BG_DARK       = RGB(18, 18, 24);
    constexpr COLORREF BG_SURFACE    = RGB(30, 30, 46);
    constexpr COLORREF BG_CARD       = RGB(42, 42, 60);
    constexpr COLORREF BG_HOVER      = RGB(58, 58, 80);
    constexpr COLORREF BG_INPUT      = RGB(35, 35, 50);

    constexpr COLORREF ACCENT_PRIMARY   = RGB(124, 58, 237);
    constexpr COLORREF ACCENT_SECONDARY = RGB(99, 102, 241);
    constexpr COLORREF ACCENT_HOVER     = RGB(139, 92, 246);
    constexpr COLORREF ACCENT_PRESSED   = RGB(109, 40, 217);

    constexpr COLORREF TEXT_PRIMARY   = RGB(255, 255, 255);
    constexpr COLORREF TEXT_SECONDARY = RGB(160, 160, 184);
    constexpr COLORREF TEXT_DIM       = RGB(100, 100, 120);

    constexpr COLORREF BORDER         = RGB(58, 58, 74);
    constexpr COLORREF BORDER_LIGHT   = RGB(70, 70, 90);

    constexpr COLORREF SCROLLBAR_BG   = RGB(30, 30, 46);
    constexpr COLORREF SCROLLBAR_FG   = RGB(80, 80, 100);

    constexpr COLORREF PROGRESS_BG    = RGB(60, 60, 80);
    constexpr COLORREF PROGRESS_FG    = RGB(124, 58, 237);

    constexpr int SIDEBAR_WIDTH   = 220;
    constexpr int CONTROL_BAR_H   = 80;
    constexpr int TITLE_BAR_H     = 0;
    constexpr int BTN_SIZE        = 36;
    constexpr int BTN_PLAY_SIZE   = 44;
    constexpr int SEEK_BAR_H      = 6;
    constexpr int VOLUME_BAR_W    = 100;
    constexpr int BORDER_RADIUS   = 8;
    constexpr int CORNER_RADIUS   = 12;

    inline HFONT CreateCustomFont(int height = -14, int weight = FW_NORMAL, const wchar_t* name = L"Segoe UI") {
        return ::CreateFontW(height, 0, 0, 0, weight, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, name);
    }

    inline HFONT GetFontRegular() { return CreateCustomFont(-14); }
    inline HFONT GetFontBold()    { return CreateCustomFont(-14, FW_BOLD); }
    inline HFONT GetFontLarge()   { return CreateCustomFont(-20, FW_BOLD); }
    inline HFONT GetFontSmall()   { return CreateCustomFont(-12); }
    inline HFONT GetFontTitle()   { return CreateCustomFont(-28, FW_BOLD); }
    inline HFONT GetFontIcon()    { return CreateCustomFont(-18, FW_NORMAL, L"Segoe MDL2 Assets"); }

    inline void DrawRoundRect(HDC hdc, RECT rect, int radius, HBRUSH brush) {
        HRGN hRgn = CreateRoundRectRgn(rect.left, rect.top, rect.right, rect.bottom, radius * 2, radius * 2);
        FillRgn(hdc, hRgn, brush);
        DeleteObject(hRgn);
    }

    inline void DrawRoundedRectBorder(HDC hdc, RECT rect, int radius, HPEN pen) {
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, radius * 2, radius * 2);
        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);
    }

    inline void FillRoundRect(HDC hdc, RECT rect, int radius, COLORREF color) {
        HBRUSH brush = CreateSolidBrush(color);
        DrawRoundRect(hdc, rect, radius, brush);
        DeleteObject(brush);
    }

    inline void DrawGradientRect(HDC hdc, RECT rect, COLORREF c1, COLORREF c2, bool vertical = true) {
        TRIVERTEX vertex[2];
        vertex[0].x = rect.left;
        vertex[0].y = rect.top;
        vertex[0].Red   = GetRValue(c1) << 8;
        vertex[0].Green = GetGValue(c1) << 8;
        vertex[0].Blue  = GetBValue(c1) << 8;
        vertex[0].Alpha = 0xFF00;

        vertex[1].x = rect.right;
        vertex[1].y = rect.bottom;
        vertex[1].Red   = GetRValue(c2) << 8;
        vertex[1].Green = GetGValue(c2) << 8;
        vertex[1].Blue  = GetBValue(c2) << 8;
        vertex[1].Alpha = 0xFF00;

        GRADIENT_RECT gRect = { 0, 1 };
        ::GradientFill(hdc, vertex, 2, &gRect, 1, vertical ? GRADIENT_FILL_RECT_V : GRADIENT_FILL_RECT_H);
    }
}
