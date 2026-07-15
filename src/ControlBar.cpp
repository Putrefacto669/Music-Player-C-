#include "ControlBar.h"
#include <algorithm>

ControlBar::ControlBar() {
    btnPrev.label = L"\uE892";
    btnPlay.label = L"\uE768";
    btnNext.label = L"\uE893";
    btnStop.label = L"\uE71A";
    btnVolume.label = L"\uE767";
    btnPlay.isPlayBtn = true;
}

ControlBar::~ControlBar() {}

void ControlBar::setRect(RECT rc) {
    rect = rc;

    int centerX = (rect.left + rect.right) / 2;
    int centerY = (rect.top + rect.bottom) / 2;
    int controlY = centerY - 10;

    btnPlay.rect = { centerX - 22, controlY - 2, centerX + 22, controlY + 42 };
    btnPrev.rect = { centerX - 64, controlY + 4, centerX - 28, controlY + 36 };
    btnNext.rect = { centerX + 28, controlY + 4, centerX + 64, controlY + 36 };
    btnStop.rect = { centerX + 78, controlY + 4, centerX + 114, controlY + 36 };

    btnVolume.rect = { rect.right - 160, centerY + 2, rect.right - 130, centerY + 32 };
}

void ControlBar::setPlayingState(bool playing) {
    isPlaying = playing;
    btnPlay.label = playing ? L"\uE769" : L"\uE768";
}

void ControlBar::setProgress(int current, int total) {
    currentMs = current;
    totalMs = total;
}

void ControlBar::setVolume(int vol) { volume = vol; }

void ControlBar::setCurrentTrack(const std::wstring& title, const std::wstring& artist) {
    currentTitle = title;
    currentArtist = artist;
}

void ControlBar::drawButton(HDC hdc, const ButtonDef& btn) {
    COLORREF bgColor;
    if (!btn.enabled) bgColor = Theme::BG_CARD;
    else if (btn.pressed) bgColor = Theme::ACCENT_PRESSED;
    else if (btn.hovered) bgColor = Theme::BG_HOVER;
    else bgColor = Theme::BG_CARD;

    if (btn.isPlayBtn && btn.enabled) {
        bgColor = Theme::ACCENT_PRIMARY;
        if (btn.hovered) bgColor = Theme::ACCENT_HOVER;
        if (btn.pressed) bgColor = Theme::ACCENT_PRESSED;
    }

    Theme::FillRoundRect(hdc, btn.rect, 12, bgColor);

    int iconSize = btn.isPlayBtn ? 20 : 14;
    HFONT sizeFont = Theme::CreateCustomFont(-iconSize, FW_NORMAL, L"Segoe MDL2 Assets");
    HFONT oldFont = (HFONT)SelectObject(hdc, sizeFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, btn.enabled ? Theme::TEXT_PRIMARY : Theme::TEXT_DIM);

    RECT textRect = btn.rect;
    DrawTextW(hdc, btn.label.c_str(), -1, &textRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, oldFont);
    DeleteObject(sizeFont);
}

void ControlBar::drawSeekBar(HDC hdc) {
    RECT seekArea = { rect.left + 24, rect.top + 6, rect.right - 180, rect.top + 20 };
    seekBarHovered = false;

    if (parentHwnd) {
        POINT cursor;
        GetCursorPos(&cursor);
        ScreenToClient(parentHwnd, &cursor);
        if (cursor.x >= seekArea.left && cursor.x <= seekArea.right &&
            cursor.y >= seekArea.top - 8 && cursor.y <= seekArea.bottom + 8) {
            seekBarHovered = true;
        }
    }

    int barHeight = Theme::SEEK_BAR_H;
    RECT barBg = { seekArea.left, seekArea.top + 4, seekArea.right, seekArea.top + 4 + barHeight };
    Theme::FillRoundRect(hdc, barBg, 3, Theme::PROGRESS_BG);

    int progressWidth = 0;
    if (totalMs > 0) {
        float ratio = (float)currentMs / (float)totalMs;
        progressWidth = (int)(ratio * (barBg.right - barBg.left));
    }

    if (progressWidth > 0) {
        RECT barFg = barBg;
        barFg.right = barBg.left + progressWidth;
        Theme::FillRoundRect(hdc, barFg, 3, Theme::ACCENT_PRIMARY);

        int thumbX = barFg.right - 4;
        int thumbY = (barFg.top + barFg.bottom) / 2;
        int thumbR = seekBarHovered ? 7 : 5;
        HBRUSH thumbBrush = CreateSolidBrush(Theme::TEXT_PRIMARY);
        HRGN thumbRgn = CreateEllipticRgn(thumbX - thumbR, thumbY - thumbR, thumbX + thumbR, thumbY + thumbR);
        FillRgn(hdc, thumbRgn, thumbBrush);
        DeleteObject(thumbRgn);
        DeleteObject(thumbBrush);
    }

    wchar_t timeBuf[64];
    int curMin = currentMs / 60000;
    int curSec = (currentMs / 1000) % 60;
    int totMin = totalMs / 60000;
    int totSec = (totalMs / 1000) % 60;
    _snwprintf_s(timeBuf, 64, L"%d:%02d / %d:%02d", curMin, curSec, totMin, totSec);

    HFONT timeFont = Theme::GetFontSmall();
    SelectObject(hdc, timeFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, Theme::TEXT_SECONDARY);

    RECT timeLeft = { seekArea.left, seekArea.top - 2, seekArea.left + 100, seekArea.bottom + 10 };
    DrawTextW(hdc, timeBuf, -1, &timeLeft, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

void ControlBar::drawVolumeControl(HDC hdc) {
    RECT volArea = { rect.right - 120, btnVolume.rect.top, rect.right - 20, btnVolume.rect.bottom + 4 };

    HFONT iconFont = Theme::CreateCustomFont(-13, FW_NORMAL, L"Segoe MDL2 Assets");
    HFONT oldFont = (HFONT)SelectObject(hdc, iconFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, Theme::TEXT_SECONDARY);

    wchar_t volIcon[] = L"\uE767";
    if (volume == 0) volIcon[0] = L'\uE769';
    else if (volume < 50) volIcon[0] = L'\uE767';
    else volIcon[0] = L'\uE767';

    RECT iconRect = { volArea.left, volArea.top, volArea.left + 24, volArea.bottom };
    DrawTextW(hdc, volIcon, -1, &iconRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    int barLeft = volArea.left + 28;
    int barRight = volArea.right;
    int barY = (volArea.top + volArea.bottom) / 2;
    int barH = 4;

    RECT barBg = { barLeft, barY - barH / 2, barRight, barY + barH / 2 };
    Theme::FillRoundRect(hdc, barBg, 2, Theme::PROGRESS_BG);

    int volWidth = (int)((float)volume / 100.0f * (barRight - barLeft));
    if (volWidth > 0) {
        RECT barFg = { barLeft, barY - barH / 2, barLeft + volWidth, barY + barH / 2 };
        Theme::FillRoundRect(hdc, barFg, 2, Theme::ACCENT_SECONDARY);
    }

    int thumbX = barLeft + volWidth;
    int thumbR = 5;
    HBRUSH thumbBrush = CreateSolidBrush(Theme::TEXT_PRIMARY);
    HRGN thumbRgn = CreateEllipticRgn(thumbX - thumbR, barY - thumbR, thumbX + thumbR, barY + thumbR);
    FillRgn(hdc, thumbRgn, thumbBrush);
    DeleteObject(thumbRgn);
    DeleteObject(thumbBrush);

    SelectObject(hdc, oldFont);
    DeleteObject(iconFont);
}

void ControlBar::drawTrackInfo(HDC hdc) {
    RECT infoArea = { rect.left + 24, rect.top + 28, rect.left + 260, rect.bottom - 8 };

    HFONT titleFont = Theme::GetFontBold();
    SelectObject(hdc, titleFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, Theme::TEXT_PRIMARY);

    RECT titleRect = infoArea;
    titleRect.bottom = titleRect.top + 22;
    std::wstring displayTitle = currentTitle.empty() ? L"Ninguna cancion" : currentTitle;
    DrawTextW(hdc, displayTitle.c_str(), -1, &titleRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    HFONT artistFont = Theme::GetFontSmall();
    SelectObject(hdc, artistFont);
    SetTextColor(hdc, Theme::TEXT_SECONDARY);

    RECT artistRect = infoArea;
    artistRect.top = titleRect.bottom;
    std::wstring displayArtist = currentArtist.empty() ? L"Selecciona una cancion" : currentArtist;
    DrawTextW(hdc, displayArtist.c_str(), -1, &artistRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    HFONT regFont = Theme::GetFontRegular();
    SelectObject(hdc, regFont);
}

void ControlBar::onPaint(HDC hdc, RECT paintRect) {
    HBRUSH bgBr = CreateSolidBrush(Theme::BG_SURFACE);
    FillRect(hdc, &rect, bgBr);
    DeleteObject(bgBr);

    RECT topLine = { rect.left, rect.top, rect.right, rect.top + 1 };
    HBRUSH lineBrush = CreateSolidBrush(Theme::BORDER);
    FillRect(hdc, &topLine, lineBrush);
    DeleteObject(lineBrush);

    drawTrackInfo(hdc);
    drawSeekBar(hdc);
    drawButton(hdc, btnPrev);
    drawButton(hdc, btnPlay);
    drawButton(hdc, btnNext);
    drawButton(hdc, btnStop);
    drawButton(hdc, btnVolume);
    drawVolumeControl(hdc);
}

void ControlBar::onMouseMove(int x, int y) {
    btnPrev.hovered = PtInRect(&btnPrev.rect, { x, y }) && btnPrev.enabled;
    btnPlay.hovered = PtInRect(&btnPlay.rect, { x, y }) && btnPlay.enabled;
    btnNext.hovered = PtInRect(&btnNext.rect, { x, y }) && btnNext.enabled;
    btnStop.hovered = PtInRect(&btnStop.rect, { x, y }) && btnStop.enabled;
    btnVolume.hovered = PtInRect(&btnVolume.rect, { x, y }) && btnVolume.enabled;

    RECT seekArea = { rect.left + 24, rect.top - 10, rect.right - 180, rect.top + 28 };
    seekBarHovered = (x >= seekArea.left && x <= seekArea.right && y >= seekArea.top && y <= seekArea.bottom);

    if (seekBarDragging) {
        RECT seekBg = { rect.left + 24, rect.top + 10, rect.right - 180, rect.top + 26 };
        float ratio = (float)(x - seekBg.left) / (float)(seekBg.right - seekBg.left);
        ratio = max(0.0f, min(1.0f, ratio));
        seekBarClickedMs = (int)(ratio * totalMs);
    }

    if (volumeBarDragging) {
        RECT volArea = { rect.right - 92, btnVolume.rect.top, rect.right - 20, btnVolume.rect.bottom + 4 };
        float ratio = (float)(x - volArea.left) / (float)(volArea.right - volArea.left);
        volume = (int)(max(0.0f, min(1.0f, ratio)) * 100.0f);
    }
}

bool ControlBar::handleButtonClick(int x, int y, bool& playToggled) {
    playToggled = false;

    if (PtInRect(&btnPlay.rect, { x, y }) && btnPlay.enabled) {
        playToggled = true;
        return true;
    }

    if (PtInRect(&btnPrev.rect, { x, y }) && btnPrev.enabled) {
        btnPrev.pressed = true;
        return true;
    }
    if (PtInRect(&btnNext.rect, { x, y }) && btnNext.enabled) {
        btnNext.pressed = true;
        return true;
    }
    if (PtInRect(&btnStop.rect, { x, y }) && btnStop.enabled) {
        btnStop.pressed = true;
        return true;
    }

    RECT seekArea = { rect.left + 24, rect.top - 10, rect.right - 180, rect.top + 28 };
    if (x >= seekArea.left && x <= seekArea.right && y >= seekArea.top && y <= seekArea.bottom && totalMs > 0) {
        seekBarDragging = true;
        RECT seekBg = { rect.left + 24, rect.top + 10, rect.right - 180, rect.top + 26 };
        float ratio = (float)(x - seekBg.left) / (float)(seekBg.right - seekBg.left);
        ratio = max(0.0f, min(1.0f, ratio));
        seekBarClickedMs = (int)(ratio * totalMs);
        return true;
    }

    RECT volArea = { rect.right - 92, btnVolume.rect.top, rect.right - 20, btnVolume.rect.bottom + 4 };
    if (x >= volArea.left && x <= volArea.right && y >= volArea.top && y <= volArea.bottom) {
        volumeBarDragging = true;
        float ratio = (float)(x - volArea.left) / (float)(volArea.right - volArea.left);
        volume = (int)(max(0.0f, min(1.0f, ratio)) * 100.0f);
        return true;
    }

    return false;
}

void ControlBar::onMouseUp(int x, int y) {
    btnPrev.pressed = false;
    btnPlay.pressed = false;
    btnNext.pressed = false;
    btnStop.pressed = false;
    seekBarDragging = false;
    volumeBarDragging = false;
}
