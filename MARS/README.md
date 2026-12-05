# MARS — Planet Explorer

A native **C++17** and **raylib 5.x** Windows desktop application for exploring all eight planets of the Solar System, featuring a cinematic showcase landing page, an interactive orbital solar system, and a Google Earth-inspired 3D planetary globe explorer.

## Key Features

- **Cinematic Planetary Showcase (Home)**: Reference-inspired dark space interface with twinkling starfield, real-time rotating 3D hero planet, smooth previous/next navigation across all 8 planets (default: Mars), side planet previews, and 6 dynamic telemetry widgets.
- **Interactive Solar System**: Animated Sun and 8 planets along orbital ellipses with speed control, pause/resume, orbit/label toggles, zoom, and click-to-inspect selection.
- **3D Planet Explorer**: Real-time textured 3D spheres with smooth left-drag rotation, inertia, scroll zoom, right-click/R camera reset, search/filterable discovery locations, and latitude/longitude 3D markers.
- **Special Earth Exploration Mode**: Detailed continents/oceans surface map, toggleable rotating cloud layer, and 6 curated geographical landmarks.
- **Saturn & Uranus Ring Systems**: Custom 3D radial ring meshes with alpha-blended ring textures.
- **Planet Information & Comparison**: 7 visual telemetry widgets (gravity, temperature, atmosphere, size vs Earth, distance, moons, facts) plus side-by-side comparison bars.
- **Offline Persistence**: Local text serialization for planets, discovery sites, favourites, and settings in `Data/`.

## Project Structure

- `MARS.sln` / `MARS.vcxproj` — Visual Studio 2022 Community Edition solution
- `CMakeLists.txt` — CMake build configuration with automatic raylib 5.5 FetchContent fallback
- `vcpkg.json` — Manifest for automatic raylib installation via vcpkg
- `Headers/` — C++17 OOP class declarations
- `Source/` — C++17 implementation files
- `Assets/` — Local offline planetary textures, clouds, rings, backdrop, and app icon
- `Data/` — Local delimited databases (`planets.txt`, `locations.txt`, `favourites.txt`, `settings.txt`)
- `Documentation/` — `UML.md`, `OOP_Explanation.md`, `Setup_Guide.md`
- `Tests/` — C++17 unit tests for OOP hierarchy, spherical math, mapper, and file handling

## Quick Start (Visual Studio 2022)

See `Documentation/Setup_Guide.md` for full step-by-step instructions using either **Visual Studio CMake**, **vcpkg**, or **manual raylib 5.x binaries**.
