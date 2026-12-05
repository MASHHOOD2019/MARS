# Active application structure

```text
main()
  └── SFMLApplication
       ├── sf::RenderWindow / sf::View / sf::RenderTexture
       ├── fonts and planet textures
       ├── Screen + selected planet + comparison + settings state
       ├── getPlanets() ── vector<Planet>
       └── getLocations(name) ── vector<Location>
```

`SFMLApplication::processEvents()` handles platform input. `handleClick()` changes the controller's state. `draw()` selects one screen drawing method, which uses the shared text, panel, button, and planet-image helpers. `Planet` and `Location` contain app data and do not draw themselves.

The existing raylib class hierarchy files are retained from the starter project but are not part of the active SFML CMake target. See `OOP_Explanation.md` for viva notes on the code that currently builds.
