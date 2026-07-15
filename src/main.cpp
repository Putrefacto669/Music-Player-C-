#include "MainWindow.h"
#include <objbase.h>

#pragma comment(lib, "ole32.lib")

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int cmdShow) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    MainWindow window(hInstance);
    if (!window.create()) {
        CoUninitialize();
        return 1;
    }

    window.show(cmdShow);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    CoUninitialize();
    return (int)msg.wParam;
}
