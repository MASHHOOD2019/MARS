# OOP Concepts & Viva Notes — active SFML application

The active CMake target is the native SFML app in `Source/main.cpp`, `Source/SFMLApplication.cpp`, and `Source/PlanetData.cpp`. Older raylib-oriented examples remain in the repository, but CMake does not compile them.

| Concept | Where to point | Simple explanation |
|---|---|---|
| Classes and objects | `SFMLApplication`, `Planet`, `Location` | The app controller is an object; each planet/location record is a model object. |
| Encapsulation | `SFMLApplication` private members | Current screen, selected planet, settings, assets, and window stay inside the controller. Other code uses its public `run()` entry point. |
| Composition | `SFMLApplication` has an `sf::RenderWindow`, `sf::View`, fonts, textures, and state | The app is built from smaller owned parts. |
| Structs / data models | `PlanetData.h` | `Planet` stores scientific display facts and its image path; `Location` stores a point's description and schematic normalized map position. |
| Enum navigation | `enum class Screen` | The active screen is one of a fixed set of named values, avoiding magic numbers. |
| Collections | `getPlanets()` / `getLocations()` | Vectors hold the eight planets and per-world locations, which the screens iterate over. |
| Reusable functions | `text`, `panel`, `button`, `planetImage`, and screen draw methods | Shared visual parts are drawn consistently rather than duplicated in each screen. |
| Input and state | `processEvents`, `handleClick`, `selectPlanet` | Events are translated into state changes; drawing reads that state. |
| Asset fallback | `loadAssets`, `planetImage` | Font files are tried in order; absent planet images get a visible shape/text fallback rather than an exception. |

## Walk-through for a viva

1. `main()` creates one `SFMLApplication` and calls `run()`.
2. The controller owns the SFML window, current `Screen`, selected planet, settings, and loaded textures.
3. `PlanetData.cpp` returns the local planet and location collections. No server or runtime download is involved.
4. The event loop handles window, keyboard, text-entry, wheel, and mouse events; `handleClick()` changes controller state.
5. `draw()` dispatches to a screen-specific drawing function. Shared helpers handle labels, panels, buttons, and contained planet images.
6. `Planet` and `Location` are simple domain models rather than UI widgets. This makes the educational data easy to replace or test.

The map-like explorer is an illustrative 2D texture with schematic markers, not a real satellite map or 3D terrain engine. Settings are session-only.
