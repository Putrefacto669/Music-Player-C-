# Music Player - Reproductor de Musica en C++

Reproductor de musica local para Windows desarrollado en **C++** con **Win32 API**. Interfaz moderna con tema oscuro estilo Spotify, sin dependencias externas.

## Capturas

Tema oscuro con acentos purpura, controles minimalist y sidebar lateral.

## Funcionalidades

- Reproduccion de audio: MP3, WAV, WMA, M4A, OGG, FLAC, AAC
- Interfaz moderna con tema oscuro y acentos purpura (custom-drawn con GDI+)
- Controles de reproduccion: Play/Pause, Stop, Anterior, Siguiente
- Barra de progreso con seek (clicable)
- Control de volumen con barra arrastrable
- Cola de reproduccion con scroll y seleccion
- Drag & Drop de archivos de audio
- Seleccion multiple de archivos
- Renderizado suave con doble buffer (sin parpadeo)
- Iconos nativos de Windows (Segoe MDL2 Assets)
- Ventana redimensionable con tamanho minimo

## Tecnologias

- **Lenguaje:** C++17
- **UI:** Win32 API + GDI+ (custom-drawn)
- **Audio:** Windows MCI (Media Control Interface)
- **Build:** CMake 3.20+
- **Compilador:** MSVC (Visual Studio 2022)

## Requisitos

- Windows 10/11 (64-bit)
- Visual Studio 2022 con workload "C++ desktop development"
- CMake 3.20+ (incluido con Visual Studio)

## Compilacion

### Opcion 1: Script de compilacion

Doble clic en `build.bat` o ejecutar en terminal:

```bat
build.bat
```

### Opcion 2: Manual

```bat
cd "Proyecto Final Borrador"
call "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat" x64
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

### Ejecutar

```bat
build\Release\MusicPlayer.exe
```

## Estructura del proyecto

```
├── CMakeLists.txt          # Configuracion de build
├── build.bat               # Script de compilacion rapida
├── app.manifest            # Manifest de Windows
├── src/
│   ├── main.cpp            # Punto de entrada
│   ├── Theme.h             # Colores, fuentes y helpers del tema
│   ├── MusicPlayer.h/cpp   # Reproduccion de audio con MCI
│   ├── MainWindow.h/cpp    # Ventana principal con UI
│   ├── PlaylistView.h/cpp  # Vista de cola de reproduccion
│   └── ControlBar.h/cpp    # Barra de controles
```

## Como funciona

1. **Tema personalizado** (`Theme.h`): Define la paleta de colores oscura con acentos purpura, fuentes y funciones helper para dibujar rectangulos redondeados, gradientes y scrollbar custom.

2. **Motor de audio** (`MusicPlayer`): Usa la API MCI de Windows para abrir y reproducir archivos de audio. Soporta multiple formatos via el driver `mpegvideo` y `waveaudio`.

3. **Interfaz grafica** (`MainWindow`): Ventana principal custom-drawn con doble buffer. Renderiza sidebar, playlist y barra de controles completamente con GDI.

4. **Playlist** (`PlaylistView`): Lista de reproduccion con scroll personalizado, highlights para la cancion activa y efectos hover.

5. **Controles** (`ControlBar`): Barra inferior con botones de reproduccion, seek bar arrastrable y control de volumen.

## Licencia

Proyecto educativo - Proyecto Final
