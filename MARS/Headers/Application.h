#pragma once

#include "FileHandler.h"
#include "PlanetExplorer.h"
#include "SolarSystem.h"
#include "UIManager.h"

namespace mars {

// Top-level Application controller owning the window lifecycle, main loop, and subsystems.
// Demonstrates Composition (owns SolarSystem, PlanetExplorer, UIManager, FileHandler).
class Application {
public:
    Application();
    ~Application();

    void initialize();
    void run();
    void shutdown();

    Screen getCurrentScreen() const noexcept { return currentScreen_; }
    void setCurrentScreen(Screen screen) noexcept { currentScreen_ = screen; }

private:
    int windowWidth_{1920};
    int windowHeight_{1080};
    bool initialized_{false};

    Screen currentScreen_{Screen::HOME};
    AppSettings settings_;

    FileHandler fileHandler_;
    SolarSystem solarSystem_;
    PlanetExplorer planetExplorer_;
    UIManager uiManager_;

    void loadPersistentData();
};

} // namespace mars
