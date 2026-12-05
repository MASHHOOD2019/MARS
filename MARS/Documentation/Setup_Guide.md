# Setup & Build Guide (Windows / Visual Studio 2022)

## Prerequisites

- **Windows 10 / 11 (64-bit)**
- **Microsoft Visual Studio 2022 Community Edition** with the **"Desktop development with C++"** workload installed (includes MSVC v143, Windows 10/11 SDK, and CMake tools).

---

## Option A — Recommended: Open Folder in Visual Studio 2022 (CMake Auto-Fetch)

This requires zero manual library downloads; Visual Studio automatically downloads and builds **raylib 5.5**:

1. Open **Visual Studio 2022**.
2. Click **Open a local folder** and select the `MARS/` directory.
3. Visual Studio detects `CMakeLists.txt` and automatically configures the project (fetching raylib 5.5 on first configure).
4. Wait for CMake generation to finish (`CMake generation finished`).
5. In the top toolbar, select `MARS.exe` as the startup item and press **F5** (or **Ctrl+F5**) to build and launch.

*Or from Developer PowerShell for VS 2022:*
```powershell
cd MARS
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
.\build\Release\MARS.exe
```

---

## Option B — Open `MARS.sln` Directly (with vcpkg or Local raylib)

### Using vcpkg (Built into Visual Studio 2022)
1. Enable vcpkg manifest mode (already configured in `MARS.vcxproj` via `<VcpkgEnableManifest>true</VcpkgEnableManifest>` and `vcpkg.json`).
2. Open `MARS.sln` in Visual Studio 2022.
3. Select **Debug | x64** or **Release | x64** and press **Ctrl+Shift+B** to build (`vcpkg` installs `raylib` automatically).

### Using Precompiled raylib 5.x Windows Binaries
1. Download the `raylib-5.5_win64_msvc16.zip` release from the official raylib GitHub releases page.
2. Extract it into `MARS/ThirdParty/raylib/` so that:
   - `MARS/ThirdParty/raylib/include/raylib.h` exists
   - `MARS/ThirdParty/raylib/lib/raylib.lib` exists
3. Open `MARS.sln`, choose **Release | x64**, and press **F5**.

---

## Verifying Offline Operation

After building, verify that `Assets/` and `Data/` exist next to `MARS.exe` (both `CMakeLists.txt` and `MARS.vcxproj` copy them automatically via post-build steps). No internet connection is required to run the application.
