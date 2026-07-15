#include "MainWindow.h"
#include <commdlg.h>
#include <shellapi.h>
#include <commctrl.h>
#include <string>
#include <algorithm>

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "msimg32.lib")

MainWindow::MainWindow(HINSTANCE hInstance) : hInstance(hInstance) {
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_BAR_CLASSES | ICC_STANDARD_CLASSES };
    InitCommonControlsEx(&icc);

    bgBrush = CreateSolidBrush(Theme::BG_DARK);
    sidebarBrush = CreateSolidBrush(Theme::BG_SURFACE);
    surfaceBrush = CreateSolidBrush(Theme::BG_CARD);

    player.setOnTrackChanged([this](int index) {
        auto& tracks = player.getPlaylist();
        if (index >= 0 && index < (int)tracks.size()) {
            controlBar.setCurrentTrack(tracks[index].title, tracks[index].artist);
        }
        updateUI();
        InvalidateRect(hwnd, nullptr, FALSE);
    });

    player.setOnPositionUpdate([this](int pos) {
        if (hwnd) {
            SendMessage(hwnd, WM_USER + 1, (WPARAM)pos, 0);
        }
    });

    player.setOnPlaybackEnded([this]() {
        if (hwnd) {
            PostMessage(hwnd, WM_USER + 2, 0, 0);
        }
    });
}

MainWindow::~MainWindow() {
    if (bgBrush) DeleteObject(bgBrush);
    if (sidebarBrush) DeleteObject(sidebarBrush);
    if (surfaceBrush) DeleteObject(surfaceBrush);
}

LRESULT CALLBACK MainWindow::wndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MainWindow* self = nullptr;

    if (msg == WM_NCCREATE) {
        CREATESTRUCT* cs = (CREATESTRUCT*)lParam;
        self = (MainWindow*)cs->lpCreateParams;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)self);
        self->hwnd = hwnd;
    } else {
        self = (MainWindow*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    }

    if (self) {
        return self->handleMessage(msg, wParam, lParam);
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool MainWindow::create() {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = wndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = bgBrush;
    wc.lpszClassName = L"MusicPlayerMainWindow";
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);

    RegisterClassExW(&wc);

    RECT rc = { 0, 0, Theme::WINDOW_WIDTH, Theme::WINDOW_HEIGHT };
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);

    hwnd = CreateWindowExW(
        WS_EX_ACCEPTFILES,
        wc.lpszClassName,
        L"Music Player - Reproductor de Musica",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rc.right - rc.left, rc.bottom - rc.top,
        nullptr, nullptr, hInstance, this
    );

    controlBar.setHWND(hwnd);
    DragAcceptFiles(hwnd, TRUE);

    return hwnd != nullptr;
}

void MainWindow::show(int cmdShow) {
    ShowWindow(hwnd, cmdShow);
    UpdateWindow(hwnd);
    updateLayout();
}

void MainWindow::updateLayout() {
    RECT rc;
    GetClientRect(hwnd, &rc);
    windowWidth = rc.right - rc.left;
    windowHeight = rc.bottom - rc.top;

    int controlBarTop = windowHeight - Theme::CONTROL_BAR_H;
    RECT controlRect = { 0, controlBarTop, windowWidth, windowHeight };
    controlBar.setRect(controlRect);

    RECT playlistRect = { Theme::SIDEBAR_WIDTH, 0, windowWidth, controlBarTop };
    playlistView.setRect(playlistRect);

    int btnW = Theme::SIDEBAR_WIDTH - 32;
    sidebarBtnNew = { 16, windowHeight - 130, 16 + btnW, windowHeight - 95 };
    sidebarBtnClear = { 16, windowHeight - 85, 16 + btnW, windowHeight - 50 };
    sidebarVersion = { 16, windowHeight - 38, Theme::SIDEBAR_WIDTH - 16, windowHeight - 18 };
}

LRESULT MainWindow::handleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        HDC memDC = CreateCompatibleDC(hdc);
        HBITMAP memBmp = CreateCompatibleBitmap(hdc, windowWidth, windowHeight);
        SelectObject(memDC, memBmp);

        onPaint(memDC);

        BitBlt(hdc, 0, 0, windowWidth, windowHeight, memDC, 0, 0, SRCCOPY);
        DeleteObject(memBmp);
        DeleteDC(memDC);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_SIZE:
        updateLayout();
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;

    case WM_MOUSEMOVE:
        onMouseMove(LOWORD(lParam), HIWORD(lParam));
        return 0;

    case WM_LBUTTONDOWN:
        onMouseDown(LOWORD(lParam), HIWORD(lParam), true);
        return 0;

    case WM_LBUTTONUP:
        onMouseUp(LOWORD(lParam), HIWORD(lParam), true);
        return 0;

    case WM_MOUSEWHEEL:
        onMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam));
        return 0;

    case WM_COMMAND:
        onCommand(wParam);
        return 0;

    case WM_DROPFILES:
        onDropFiles((HDROP)wParam);
        return 0;

    case WM_USER + 1: {
        int pos = (int)wParam;
        controlBar.setProgress(pos, player.getDurationMs());
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    }

    case WM_USER + 2: {
        player.next();
        return 0;
    }

    case WM_GETMINMAXINFO: {
        MINMAXINFO* mmi = (MINMAXINFO*)lParam;
        mmi->ptMinTrackSize.x = 700;
        mmi->ptMinTrackSize.y = 450;
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void MainWindow::onPaint(HDC hdc) {
    RECT clientRect;
    GetClientRect(hwnd, &clientRect);

    HBRUSH bgBr = CreateSolidBrush(Theme::BG_DARK);
    FillRect(hdc, &clientRect, bgBr);
    DeleteObject(bgBr);

    drawSidebar(hdc);
    playlistView.onPaint(hdc, clientRect);
    controlBar.onPaint(hdc, clientRect);
}

void MainWindow::drawSidebar(HDC hdc) {
    RECT sidebar = { 0, 0, Theme::SIDEBAR_WIDTH, windowHeight - Theme::CONTROL_BAR_H };

    HBRUSH sbBr = CreateSolidBrush(Theme::BG_SURFACE);
    FillRect(hdc, &sidebar, sbBr);
    DeleteObject(sbBr);

    RECT rightBorder = { Theme::SIDEBAR_WIDTH - 1, sidebar.top, Theme::SIDEBAR_WIDTH, sidebar.bottom };
    HBRUSH borderBr = CreateSolidBrush(Theme::BORDER);
    FillRect(hdc, &rightBorder, borderBr);
    DeleteObject(borderBr);

    drawLogo(hdc);

    RECT sectionTitle = { 20, 80, Theme::SIDEBAR_WIDTH - 20, 100 };
    HFONT smallBold = Theme::GetFontSmall();
    HFONT oldFont = (HFONT)SelectObject(hdc, smallBold);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, Theme::TEXT_DIM);

    wchar_t secText[] = L"ACCIONES";
    DrawTextW(hdc, secText, -1, &sectionTitle, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(smallBold);

    auto drawSidebarBtn = [&](RECT btnRect, const wchar_t* text, bool isHovered) {
        COLORREF bgColor = isHovered ? Theme::BG_HOVER : Theme::BG_CARD;
        Theme::FillRoundRect(hdc, btnRect, 8, bgColor);

        HFONT btnFont = Theme::GetFontRegular();
        HFONT btnOld = (HFONT)SelectObject(hdc, btnFont);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, Theme::TEXT_PRIMARY);

        RECT textRect = btnRect;
        textRect.left += 12;
        DrawTextW(hdc, text, -1, &textRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        SelectObject(hdc, btnOld);
        DeleteObject(btnFont);
    };

    drawSidebarBtn(sidebarBtnNew, L"  Abrir Archivos", sidebarHoverNew);
    drawSidebarBtn(sidebarBtnClear, L"  Limpiar Cola", sidebarHoverClear);

    HFONT versionFont = Theme::GetFontSmall();
    SelectObject(hdc, versionFont);
    SetTextColor(hdc, Theme::TEXT_DIM);
    SetBkMode(hdc, TRANSPARENT);
    DrawTextW(hdc, L"v1.0 - C++ / Win32", -1, &sidebarVersion, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(versionFont);
}

void MainWindow::drawLogo(HDC hdc) {
    RECT logoArea = { 16, 20, Theme::SIDEBAR_WIDTH - 16, 72 };

    RECT iconRect = logoArea;
    iconRect.right = iconRect.left + 40;
    iconRect.bottom = iconRect.top + 40;

    Theme::FillRoundRect(hdc, iconRect, 10, Theme::ACCENT_PRIMARY);

    HFONT iconFont = Theme::CreateCustomFont(-20, FW_NORMAL, L"Segoe MDL2 Assets");
    HFONT oldFont = (HFONT)SelectObject(hdc, iconFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, Theme::TEXT_PRIMARY);

    RECT iconChar = iconRect;
    DrawTextW(hdc, L"\uE8D6", -1, &iconChar, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(iconFont);

    HFONT titleFont = Theme::GetFontBold();
    SelectObject(hdc, titleFont);
    SetTextColor(hdc, Theme::TEXT_PRIMARY);

    RECT titleRect = { logoArea.left + 46, logoArea.top + 2, logoArea.right, logoArea.top + 24 };
    DrawTextW(hdc, L"Music Player", -1, &titleRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    HFONT subFont = Theme::GetFontSmall();
    SelectObject(hdc, subFont);
    SetTextColor(hdc, Theme::TEXT_SECONDARY);

    RECT subRect = { logoArea.left + 46, logoArea.top + 26, logoArea.right, logoArea.top + 44 };
    DrawTextW(hdc, L"Reproductor Local", -1, &subRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    DeleteObject(subFont);
}

void MainWindow::onMouseMove(int x, int y) {
    playlistView.onMouseMove(x, y);

    RECT client;
    GetClientRect(hwnd, &client);
    if (x < Theme::SIDEBAR_WIDTH && y < client.bottom - Theme::CONTROL_BAR_H) {
        sidebarHoverNew = PtInRect(&sidebarBtnNew, { x, y });
        sidebarHoverClear = PtInRect(&sidebarBtnClear, { x, y });
    } else {
        sidebarHoverNew = false;
        sidebarHoverClear = false;
    }

    if (controlBar.isVolumeDragging() || controlBar.isSeekDragging()) {
        controlBar.onMouseMove(x, y);
        if (controlBar.isVolumeDragging()) {
            player.setVolume(controlBar.getVolume());
        }
    } else {
        controlBar.onMouseMove(x, y);
    }

    InvalidateRect(hwnd, nullptr, FALSE);
}

void MainWindow::onMouseDown(int x, int y, bool left) {
    if (x < Theme::SIDEBAR_WIDTH) {
        if (PtInRect(&sidebarBtnNew, { x, y })) {
            openFiles();
            return;
        }
        if (PtInRect(&sidebarBtnClear, { x, y })) {
            player.clearPlaylist();
            controlBar.setCurrentTrack(L"", L"");
            controlBar.setProgress(0, 0);
            updateUI();
            InvalidateRect(hwnd, nullptr, FALSE);
            return;
        }
        return;
    }

    if (y > windowHeight - Theme::CONTROL_BAR_H) {
        bool playToggled = false;
        controlBar.handleButtonClick(x, y, playToggled);

        if (playToggled) {
            player.togglePlayPause();
        }

        if (controlBar.seekBarClickedMs >= 0) {
            player.seekTo(controlBar.seekBarClickedMs);
            controlBar.seekBarClickedMs = -1;
        }
        if (controlBar.isVolumeDragging()) {
            player.setVolume(controlBar.getVolume());
        }
    } else {
        playlistView.onMouseDown(x, y);
        int clicked = playlistView.getClickedIndex();
        if (clicked >= 0 && clicked < (int)player.getPlaylist().size()) {
            player.playTrack(clicked);
        }
    }

    InvalidateRect(hwnd, nullptr, FALSE);
}

void MainWindow::onMouseUp(int x, int y, bool left) {
    controlBar.onMouseUp(x, y);
    InvalidateRect(hwnd, nullptr, FALSE);
}

void MainWindow::onMouseWheel(int delta) {
    playlistView.onMouseWheel(delta);
    InvalidateRect(hwnd, nullptr, FALSE);
}

void MainWindow::onCommand(WPARAM wParam) {
    int wmId = LOWORD(wParam);
}

void MainWindow::onDropFiles(HDROP hDrop) {
    UINT fileCount = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
    for (UINT i = 0; i < fileCount; i++) {
        wchar_t filePath[MAX_PATH];
        DragQueryFileW(hDrop, i, filePath, MAX_PATH);
        std::wstring ext = MusicPlayer::getFileExtension(filePath);
        if (ext == L".mp3" || ext == L".wav" || ext == L".wma" || ext == L".m4a" || ext == L".ogg" || ext == L".flac" || ext == L".aac") {
            player.addToPlaylist(filePath);
        }
    }
    DragFinish(hDrop);
    updateUI();

    if (player.getPlaylist().size() > 0 && player.getCurrentTrackIndex() < 0) {
        player.playTrack(0);
    }
}

void MainWindow::openFiles() {
    wchar_t filenames[65536] = {};
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"Archivos de Audio\0*.mp3;*.wav;*.wma;*.m4a;*.ogg;*.flac;*.aac\0"
                      L"MP3 (*.mp3)\0*.mp3\0"
                      L"WAV (*.wav)\0*.wav\0"
                      L"Todos los archivos\0*.*\0";
    ofn.lpstrFile = filenames;
    ofn.nMaxFile = 65536;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_ALLOWMULTISELECT | OFN_EXPLORER;
    ofn.lpstrTitle = L"Seleccionar Archivos de Audio";

    if (GetOpenFileNameW(&ofn)) {
        std::wstring basePath;
        std::vector<std::wstring> files;

        wchar_t* p = filenames;
        basePath = p;
        p += wcslen(p) + 1;

        if (*p == L'\0') {
            files.push_back(basePath);
        } else {
            while (*p) {
                files.push_back(basePath + L"\\" + p);
                p += wcslen(p) + 1;
            }
        }

        for (auto& f : files) {
            std::wstring ext = MusicPlayer::getFileExtension(f);
            if (ext == L".mp3" || ext == L".wav" || ext == L".wma" || ext == L".m4a" || ext == L".ogg" || ext == L".flac" || ext == L".aac") {
                player.addToPlaylist(f);
            }
        }

        updateUI();

        if (player.getPlaylist().size() > 0 && player.getCurrentTrackIndex() < 0) {
            player.playTrack(0);
        }
    }
}

void MainWindow::updateUI() {
    auto& tracks = player.getPlaylist();
    int curIdx = player.getCurrentTrackIndex();
    std::vector<PlaylistItem> items;

    for (int i = 0; i < (int)tracks.size(); i++) {
        PlaylistItem pi;
        pi.title = tracks[i].title;
        pi.isPlaying = (i == curIdx);

        if (tracks[i].durationMs > 0) {
            int min = tracks[i].durationMs / 60000;
            int sec = (tracks[i].durationMs / 1000) % 60;
            wchar_t buf[16];
            _snwprintf_s(buf, 16, L"%d:%02d", min, sec);
            pi.duration = buf;
        } else {
            pi.duration = L"--:--";
        }

        items.push_back(pi);
    }

    playlistView.setItems(items);
    playlistView.setCurrentPlaying(curIdx);
    controlBar.setPlayingState(player.isPlaying());
    controlBar.setVolume(player.getVolume());
}
