#include "Application.h"
#include "AppExceptions.h"
#include "raylib.h"
#include <iostream>

namespace mars {

Application::Application()
    : fileHandler_("Data") {}

Application::~Application() {
    shutdown();
}

void Application::loadPersistentData() {
    try {
        auto planets = fileHandler_.loadPlanets();
        solarSystem_.applyLoadedPlanets(planets);
    } catch (const AppException& ex) {
        std::cerr << "[Warning] Using built-in planets: " << ex.what() << '\n';
    }

    try {
        auto locations = fileHandler_.loadLocations();
        solarSystem_.attachLocations(locations);
    } catch (const AppException& ex) {
        std::cerr << "[Warning] Locations load skipped: " << ex.what() << '\n';
    }

    try {
        auto favs = fileHandler_.loadFavourites();
        solarSystem_.applyFavourites(favs);
    } catch (const AppException& ex) {
        std::cerr << "[Warning] Favourites load skipped: " << ex.what() << '\n';
    }

    try {
        settings_ = fileHandler_.loadSettings();
    } catch (const AppException& ex) {
        std::cerr << "[Warning] Using default settings: " << ex.what() << '\n';
    }

    solarSystem_.setShowOrbits(settings_.showOrbits);
    solarSystem_.setShowLabels(settings_.showLabels);
}

void Application::initialize() {
    if (initialized_) return;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(windowWidth_, windowHeight_, "MARS - Planet Explorer");
    SetExitKey(KEY_NULL); // Handle Escape cleanly inside screens instead of abrupt exit
    SetTargetFPS(60);

    if (FileExists("Assets/Icons/app_icon.png")) {
        Image icon = LoadImage("Assets/Icons/app_icon.png");
        if (icon.data != nullptr) {
            SetWindowIcon(icon);
            UnloadImage(icon);
        }
    }

    loadPersistentData();
    solarSystem_.loadAssets();
    planetExplorer_.initializeGeometry();
    uiManager_.initializeAssets();

    // Default selected planet is MARS (index 3)
    solarSystem_.selectPlanetByName("MARS");
    planetExplorer_.setPlanet(&solarSystem_.getSelectedPlanet(),
                              settings_.autoRotateEnabled,
                              settings_.defaultRotationSpeed);
    planetExplorer_.setShowClouds(settings_.earthCloudsEnabled);

    initialized_ = true;
}

void Application::run() {
    if (!initialized_) {
        initialize();
    }

    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();

        uiManager_.update(dt, currentScreen_, solarSystem_, planetExplorer_, settings_, fileHandler_);

        BeginDrawing();
        ClearBackground(Color{6, 8, 12, 255});
        uiManager_.draw(currentScreen_, solarSystem_, planetExplorer_, settings_);
        EndDrawing();
    }
}

void Application::shutdown() {
    if (!initialized_) return;

    try {
        fileHandler_.save(solarSystem_.collectFavouriteNames());
        fileHandler_.save(settings_);
    } catch (const AppException&) {
        // Ignore shutdown write issues if disk is read-only
    }

    uiManager_.shutdownAssets();
    planetExplorer_.shutdownGeometry();
    solarSystem_.unloadAssets();
    CloseWindow();
    initialized_ = false;
}

} // namespace mars
