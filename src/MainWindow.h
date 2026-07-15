#pragma once
#include "Theme.h"
#include "MusicPlayer.h"
#include "PlaylistView.h"
#include "ControlBar.h"

class MainWindow {
public:
    MainWindow(HINSTANCE hInstance);
    ~MainWindow();

    bool create();
    void show(int cmdShow);
    HWND getHandle() const { return hwnd; }

    static LRESULT CALLBACK wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
    LRESULT handleMessage(UINT msg, WPARAM wParam, LPARAM lParam);
    void onPaint(HDC hdc);
    void onCommand(WPARAM wParam);
    void onSize(int w, int h);
    void onMouseMove(int x, int y);
    void onMouseDown(int x, int y, bool left);
    void onMouseUp(int x, int y, bool left);
    void onMouseWheel(int delta);
    void onDropFiles(HDROP hDrop);

    void openFiles();
    void updateLayout();
    void updateUI();

    void drawSidebar(HDC hdc);
    void drawContent(HDC hdc);
    void drawLogo(HDC hdc);

    HINSTANCE hInstance;
    HWND hwnd = nullptr;

    MusicPlayer player;
    PlaylistView playlistView;
    ControlBar controlBar;

    HBRUSH bgBrush = nullptr;
    HBRUSH sidebarBrush = nullptr;
    HBRUSH surfaceBrush = nullptr;

    int windowWidth = Theme::WINDOW_WIDTH;
    int windowHeight = Theme::WINDOW_HEIGHT;

    bool sidebarHoverNew = false;
    bool sidebarHoverClear = false;

    RECT sidebarBtnNew = {};
    RECT sidebarBtnClear = {};
    RECT sidebarVersion = {};
};
