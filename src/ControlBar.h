#pragma once
#include "Theme.h"

struct ButtonDef {
    RECT rect;
    bool hovered = false;
    bool pressed = false;
    bool enabled = true;
    std::wstring label;
    bool isPlayBtn = false;
};

class ControlBar {
public:
    ControlBar();
    ~ControlBar();

    void setRect(RECT rc);
    void onMouseMove(int x, int y);
    bool onMouseDown(int x, int y);
    void onMouseUp(int x, int y);
    void onPaint(HDC hdc, RECT paintRect);

    void setPlayingState(bool playing);
    void setProgress(int currentMs, int totalMs);
    void setVolume(int vol);
    void setCurrentTrack(const std::wstring& title, const std::wstring& artist);

    int getVolume() const { return volume; }
    bool isSeekDragging() const { return seekBarDragging; }
    bool isVolumeDragging() const { return volumeBarDragging; }

    int seekBarClickedMs = -1;
    bool volumeBarDragging = false;

    bool handleButtonClick(int x, int y, bool& playToggled);
    void setHWND(HWND h) { parentHwnd = h; }

private:
    void drawButton(HDC hdc, const ButtonDef& btn);
    void drawSeekBar(HDC hdc);
    void drawVolumeControl(HDC hdc);
    void drawTrackInfo(HDC hdc);

    HWND parentHwnd = nullptr;
    RECT rect = {};
    ButtonDef btnPrev, btnPlay, btnNext, btnStop, btnVolume;
    bool isPlaying = false;
    int currentMs = 0;
    int totalMs = 0;
    int volume = 70;
    std::wstring currentTitle;
    std::wstring currentArtist;
    bool seekBarHovered = false;
    bool seekBarDragging = false;
};
