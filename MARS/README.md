# MARS — Planet Explorer

A native **Windows desktop application** written in **C++17** with **SFML 3.1.0**. It is a local, offline-at-runtime learning project; it has no web view, server, login, or network data service.

The landing screen follows the supplied Mars menu screenshot stored at `../public/assets/aistudio/Mars_b82fd755.jpg`. The existing planet texture artwork is reused from `Assets/Planets/`.

## What works in this version

- **Home:** Mars is selected on launch; use the arrow keys or the on-screen previews/arrows to change planets. `VIEW MORE` opens the dossier.
- **Solar System:** click a planet, pause/resume its schematic orbit animation, and change its speed. Planet sizes and distances are explicitly schematic.
- **Planet dossier:** switch planets, read the same set of facts for each planet, and open its explorer or a comparison.
- **Planet explorer:** search each world's local list of educational points, select list entries or map markers, focus a location, zoom, reset, and use the mouse wheel. It is an illustrative 2D texture view, not a live map or 3D terrain model.
- **Comparison:** choose two different planets and compare aligned measurements and labelled bars.
- **Settings/About:** animation, metric/imperial display, Earth cloud overlay, night tint, keyboard help, and an explanation of the simplified explorer. Settings last for the current session only.
- **Resizing:** a fixed logical layout is letterboxed rather than stretched. The app tries Segoe UI/Arial on Windows and common sans-serif fonts on Linux.

Use the top navigation or the `MENU` control to move between screens. Press `Escape` to return Home; from Home it closes the window. On Home, `Left`/`Right` change planets and `Enter` opens the dossier. Press `Space` in the solar-system screen to pause/resume.

## Build with Visual Studio 2022+

1. Install Visual Studio with **Desktop development with C++**, CMake tools (CMake 3.28+), and a Windows SDK.
2. Open the `MARS/` folder in Visual Studio (**Open a local folder**). Do not open the old solution as the recommended workflow; the project uses CMake.
3. Select the `MARS` startup target and a configuration (for example, `x64-Release`), then build and run.
4. On first CMake configure, if exact SFML 3.1.0 is not already available, CMake fetches the pinned SFML 3.1.0 release. The first configure therefore needs internet access. Running the built app does not.

From a Developer PowerShell in the `MARS/` directory:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\MARS.exe
```

CMake copies `Assets/` beside the executable. Asset lookup also has a source-tree fallback. To use an existing package, CMake accepts **exactly SFML 3.1.0**; otherwise it fetches that release. See `Documentation/Setup_Guide.md` for details.

## Project layout

- `CMakeLists.txt` — C++17 CMake target, exact SFML release, tests, and asset copying.
- `Source/main.cpp`, `SFMLApplication.cpp` — native window, controller state, event handling, and screen drawing.
- `Headers/PlanetData.h`, `Source/PlanetData.cpp` — the `Planet` and `Location` models and the local collections.
- `Assets/Planets/` — supplied local planet textures and Earth cloud layer.
- `Data/` — original editable delimited data and settings files retained from the starter project.
- `Documentation/` — build, data-source, and OOP notes.
- `Tests/planet_data_tests.cpp` — small checks for the local model.

The original raylib-based implementation files remain in the repository as preserved project history, but are **not compiled by the current SFML CMake target**. The active target is the new SFML application described above.

## Scientific data and image notes

The model uses rounded reference values. Distances are mean orbital distances in AU; diameters are equatorial diameters; day lengths are hours (absolute values are displayed, and retrograde rotation is noted in the source data); orbital periods are Earth days; temperature values are approximate Celsius averages. Moon counts are a dated starter-data snapshot and can change. Source URLs and cautions are in [`DATA_SOURCES.md`](DATA_SOURCES.md).

The existing planet maps are credited in [`Assets/ASSET_CREDITS.md`](Assets/ASSET_CREDITS.md); they are not represented as NASA imagery. The landing screenshot is used as a layout reference only. No new third-party image was downloaded.
