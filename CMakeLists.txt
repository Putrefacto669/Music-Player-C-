cmake_minimum_required(VERSION 3.20)
project(MusicPlayer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MusicPlayer WIN32
    src/main.cpp
    src/MusicPlayer.cpp
    src/MainWindow.cpp
    src/PlaylistView.cpp
    src/ControlBar.cpp
)

target_link_libraries(MusicPlayer PRIVATE
    comctl32
    comdlg32
    winmm
    gdi32
    user32
    shell32
    ole32
    uuid
    msimg32
)

target_compile_definitions(MusicPlayer PRIVATE
    UNICODE
    _UNICODE
    WINVER=0x0A00
    _WIN32_WINNT=0x0A00
)

target_compile_options(MusicPlayer PRIVATE /W3 /EHsc)
