@echo off
echo ============================================
echo    Compilando Reproductor de Musica...
echo ============================================

call "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat" x64

if not exist "build" mkdir build
cd build

cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ============================================
    echo    Compilacion exitosa!
    echo    Ejecutable: build\Release\MusicPlayer.exe
    echo ============================================
) else (
    echo.
    echo    ERROR en la compilacion.
)

pause
