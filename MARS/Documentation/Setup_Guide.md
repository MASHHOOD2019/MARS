# Build & Run — MARS Planet Explorer

## Requirements

- Windows 10/11 (64-bit)
- Visual Studio 2022 or newer with **Desktop development with C++**, CMake tools, and a Windows SDK
- CMake 3.28 or newer (required by the pinned SFML 3.1.0 release)

The app is a C++17 SFML 3.1.0 desktop program. CMake first looks for **exactly SFML 3.1.0**. When it is not installed, it downloads the official SFML Git tag `3.1.0` at configure time and builds the required Graphics, Window, and System components. The first configure needs internet; normal program use is offline.

## Recommended: Open Folder in Visual Studio

1. Open Visual Studio and choose **Open a local folder**.
2. Select the `MARS/` directory (the one containing `CMakeLists.txt`).
3. Let CMake configure; the first configure may take time while SFML is fetched and built.
4. Choose `MARS` as the startup target and select an x64 configuration.
5. Build and run with **F5** or **Ctrl+F5**.

The CMake post-build step copies `Assets/` beside the executable. The program also knows the source asset directory at build time as a fallback. No runtime network access is used.

## Developer PowerShell

From the `MARS/` directory:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\MARS.exe
```

For a Debug build, replace `Release` with `Debug` in the build, test, and run paths. If SFML 3.1.0 is installed in a location CMake can find, no FetchContent step is needed.

## Linux developer build (optional)

SFML's window layer requires the platform's normal graphics/window development packages. Install those with your distribution, then use:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/MARS
```

The application is aimed at Windows; Linux instructions are only for development/testing.
