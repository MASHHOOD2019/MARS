# MARS - Planet Explorer

A native C++17 and raylib 5.5 Windows desktop app for exploring all eight planets of the Solar System, with a showcase home screen, an animated orbital solar system view, and a 3D globe explorer with real place markers.

This repo has two parts. The real app is the C++ project in `MARS/` (solution, CMake, headers, source, textures, data files). The files at the repo root are a React + Vite web shell whose `src/App.tsx` renders an empty `<div>` - it shows nothing. Everything below describes the C++ app in `MARS/`, unless it says otherwise.

## Screenshots

Both screenshots below are real frames of the app running on Linux on 11 Dec 2026, captured from the window itself. One catch, stated plainly: the Release build (`-O3`, the CMake default) hangs at startup on this Linux machine before it opens a window, so these frames come from an `-O0` build of the exact same code and the repo's own `main.cpp`. The Windows build is untested here. See Build and run for the details.

![Home screen: Mars, with Earth and Jupiter beside it](screenshots/mars/mars-home.png)

*Home screen. Mars is the default selected planet, with the stats row at the bottom: Atmosphere 95% CO2, Climate Avg -63 C, Gravity 3.69 m/s^2, Moons Phobos, Deimos, Radius 3,390 KM, Orbital Period 687 Days.*

![Planet explorer: the 3D Mars globe with discovery points](screenshots/mars/mars-planet-explorer.png)

*Planet explorer after pressing ENTER on the home screen. The 3D Mars globe fills the screen, with the Discovery Points list on the left: Olympus Mons, Valles Marineris, Gale Crater, Jezero Crater, Polar Ice Caps, each with coordinates.*

![Mars texture, bundled with the app](MARS/Assets/Planets/mars.png)

*The Mars texture above is a file shipped in the repo (`MARS/Assets/Planets/mars.png`, 1024x512). It is not a screenshot of the app. It is a stylised orange map, not a photograph.*

![Earth texture, bundled with the app](MARS/Assets/Planets/earth.png)

*Same for Earth (`MARS/Assets/Planets/earth.png`, 1024x512): a simplified flat-colour world map - green land, blue sea, tan desert patches - not photographic imagery. Both images were opened and checked on 11 Dec 2026.*

## What is real, and what is not

Real: the app is C++17 with raylib 5.5, about 4,000 lines of code across `Source/`, `Headers/` and `Tests/` (measured with `wc -l`). It loads 8 planets and 30 discovery locations from plain text files in `MARS/Data/` (`planets.txt`, `locations.txt`, `favourites.txt`, `settings.txt`). The planet numbers in those files are the values the app shows: Mars gravity 3.69, radius 3,390 km, 2 moons (Phobos, Deimos); Earth 9.81, 6,371 km, 1 moon; Jupiter 95 moons listed in the data file as 95. The globe view draws textured 3D spheres, Saturn and Uranus get ring meshes, and the Earth view has a separate rotating cloud layer (`earth_clouds.png`). Favourites and settings are saved back to the same text files, so the app works fully offline. The window is 1920x1080 and the code asks for 60 FPS and 4x MSAA.

Not real: the planet pictures are stylised maps, not telescope or NASA photos. The solar system view is a visual model, not a live ephemeris: planets move on ellipses at fixed per-planet speeds from the data file (Mercury 1.60 down to Neptune 0.18), not at real orbital positions for today's date. The 60 FPS is a target set in the code (`SetTargetFPS(60)`), not a measured frame rate - no frame rate was measured on any machine for this README. The web shell at the repo root is empty and is not a working version of the app.

## Controls

Verified by reading `Source/UIManager.cpp` and `Source/PlanetExplorer.cpp`:

| Key / Mouse | What it does |
|---|---|
| Left / Right arrow | Previous / next planet on the home screen |
| ENTER | Open the selected planet |
| ESC | Back (from a sub-screen; Escape is handled inside the screens, not as a quit key) |
| Left mouse drag | Rotate the 3D globe (yaw and pitch) |
| Mouse wheel | Zoom the globe |
| Right mouse button | Reset the camera |
| R | Reset the camera |
| SPACE | Spin the globe |
| Double-click a marker | Focus that discovery location |
| Search box | Type to filter discovery locations by name |

The home screen also has 6 statistics widgets at the bottom - Atmosphere, Climate, Gravity, Moons, Radius and Orbital Period (the `stats[6]` array in `drawHomeScreen`) - and a comparison screen with gravity, size-vs-Earth and distance bars.

## How it works

Seven screens, one enum (`Screen` in `Headers/UIManager.h`): HOME, SOLAR_SYSTEM, PLANET_EXPLORER, PLANET_INFO, COMPARISON, ABOUT, SETTINGS. `Application` owns the window loop and the four subsystems (`SolarSystem`, `PlanetExplorer`, `UIManager`, `FileHandler`) by composition.

The class design is the point of the project, and it is all in the code:

- `CelestialBody` - abstract base with pure virtual `update`, `draw`, `displayInfo`, `getCategory`, and a static counter of bodies created.
- `RotatableBody` and `OrbitableBody` - both inherit `virtual public CelestialBody`, so the diamond is resolved with virtual inheritance.
- `Planet` - inherits both of those plus the `Explorable` interface (multiple inheritance). It owns its discovery locations (`std::vector<Location>`).
- `Star` - the Sun, a separate subclass of `RotatableBody`.
- `SolarSystem` - owns the Sun and an array of 8 `Planet`s, plus a polymorphic array of 9 body pointers.
- `PlanetExplorer` - the 3D globe: sphere meshes, textures, ring meshes for Saturn and Uranus, cloud layer for Earth, latitude/longitude markers from `Location::getSurfacePosition`.
- `FileHandler` + `PlanetMapper` - plain-text `|`-delimited loading and saving of planets, locations, favourites and settings. Friends of `Planet` so they can serialise without exposing mutable state.
- `AppExceptions.h` - custom exception types, caught in `main`, which prints the error and returns 1 instead of crashing.
- `Tests/oop_and_logic_tests.cpp` - 129 lines of `assert` tests for the diamond (one shared `CelestialBody` subobject), the static counter, and the lat/lon to 3D position maths (equator prime maps to (0, 0, 1), north pole to (0, 2, 0) at radius 2).

Settings live in `Data/settings.txt`, plain `key=value`:

    starfield=1
    autoRotate=1
    rotationSpeed=0.35
    earthClouds=1
    showLabels=1
    showOrbits=1

Favourites in `Data/favourites.txt` currently list MARS, EARTH and SATURN. Mars is the default selected planet on startup.

## Build and run

These steps come from the repo's own `MARS/Documentation/Setup_Guide.md`. The Linux steps were verified on this machine on 11 Dec 2026, with the Release-build problem noted below. The Windows steps are the project's own instructions, not tested here.

### Windows - Visual Studio 2022 (the real build)

1. Install Visual Studio 2022 Community Edition with the "Desktop development with C++" workload.
2. Open the `MARS/` folder in Visual Studio. It reads `CMakeLists.txt` and fetches raylib 5.5 automatically on first configure (needs internet once).
3. Select `MARS.exe` as the startup item and press F5 (or Ctrl+F5).
4. Or from a Developer PowerShell:

```powershell
cd MARS
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
.\build\Release\MARS.exe
```

Alternative: open `MARS.sln` directly. That route uses the vcpkg manifest (`vcpkg.json`) to install raylib, or precompiled raylib 5.x binaries placed in `MARS/ThirdParty/raylib/`. Full details are in `Setup_Guide.md`.

### Linux - CMake (built and run here, with one real problem)

Built and run on Ubuntu 24.04 on 11 Dec 2026. Configure took about 8 minutes, most of it fetching raylib 5.5, and the build finished with no errors. The VM needed the X11 and OpenGL development libraries first (`libx11-dev`, `libxrandr-dev`, `libxcursor-dev`, `libxi-dev`, `libxinerama-dev`, `libgl1-mesa-dev`), plus an X server with GLX support for running it. Without the dev libraries, configure fails; without GLX, the app cannot open a window.

```bash
cd MARS
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/MARS
```

The problem: the Release build (`-O3`, the CMake default) hangs at startup on this Linux machine. It compiles clean and the binary runs, but it spins with no window and no output, and has to be killed. This was reproduced several times. The same code built at `-O0` runs correctly and produced the screenshots above, and a minimal raylib test program runs fine on the same machine, so the hang is in this app's Release build, not in the machine or in raylib. The Windows build is untested here and may not have this problem.

After building, `Assets/` and `Data/` are copied next to the exe automatically. The app needs them there to run. No internet connection is needed to run it.

## Requirements

- Windows 10 / 11, 64-bit (for the real build), or Linux with CMake and OpenGL (verified path, with the Release-build problem noted above)
- Visual Studio 2022 with the Desktop development with C++ workload, or CMake 3.20+
- raylib 5.5 (fetched automatically on first configure; needs internet once)
- OpenGL with 4x MSAA support (the app asks for `FLAG_MSAA_4X_HINT`)
- The `Assets/` and `Data/` folders next to the exe
