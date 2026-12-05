#pragma once

#include "FileHandler.h"
#include "PlanetExplorer.h"
#include "SolarSystem.h"
#include "raylib.h"
#include <string>
#include <vector>

namespace mars {

// Application screens enum as specified
enum class Screen {
    HOME,
    SOLAR_SYSTEM,
    PLANET_EXPLORER,
    PLANET_INFO,
    COMPARISON,
    ABOUT,
    SETTINGS
};

struct StarParticle {
    float x;      // Normalized [0, 1]
    float y;      // Normalized [0, 1]
    float speed;
    float size;
    float phase;
    float brightness;
};

// Manages all UI screens, navigation, animations, widgets, and reference-matched landing view.
class UIManager {
public:
    UIManager();
    ~UIManager();

    void initializeAssets();
    void shutdownAssets();

    void update(float deltaTime,
                Screen& activeScreen,
                SolarSystem& solarSystem,
                PlanetExplorer& explorer,
                AppSettings& settings,
                const FileHandler& fileHandler);

    void draw(Screen& activeScreen,
              SolarSystem& solarSystem,
              PlanetExplorer& explorer,
              AppSettings& settings);

    void requestTransitionTo(Screen nextScreen, Screen& activeScreen);

private:
    // Animated starfield & screen transitions
    std::vector<StarParticle> stars_;
    float animClock_{0.0f};
    float screenFadeAlpha_{1.0f};
    float planetTransitionProgress_{1.0f};
    int lastHomePlanetIndex_{3};
    int prevHomePlanetIndex_{3};
    bool drawerOpen_{false};
    float drawerSlide_{0.0f};

    // Comparison screen state
    int compareIndexA_{2}; // EARTH
    int compareIndexB_{3}; // MARS

    // Explorer location search state
    std::string locationSearch_;
    bool searchBoxActive_{false};
    float settingsSavedBannerTimer_{0.0f};

    // Home 3D showcase render target for crisp rotating hero spheres
    RenderTexture2D heroSphereRT_{};
    RenderTexture2D sidePrevRT_{};
    RenderTexture2D sideNextRT_{};
    Model showcaseSphere_{};
    bool showcaseAssetsReady_{false};
    float heroSpinDeg_{0.0f};

    // Optional glow texture
    Texture2D glowTexture_{};
    bool glowTextureLoaded_{false};

    // Core UI helpers
    bool drawButton(Rectangle bounds, const char* label, Color baseColor, Color hoverColor, Color borderColor, Color textColor, int fontSize, bool rounded = true);
    bool drawCircleArrowButton(Vector2 center, float radius, bool pointRight);
    void drawStarfield(Rectangle area, float alpha = 1.0f) const;
    void drawTopHeader(Rectangle canvas, Screen activeScreen, Screen& nextScreen);
    void drawNavigationDrawer(Rectangle canvas, Screen activeScreen, Screen& nextScreen, SolarSystem& solarSystem, PlanetExplorer& explorer, const AppSettings& settings);
    void renderPlanetToTarget(RenderTexture2D& rt, const Planet& planet, float spinDeg, float pitchDeg, Color tint, bool rimGlow);

    // Screen renderers
    void drawHomeScreen(Rectangle canvas, SolarSystem& solarSystem, PlanetExplorer& explorer, Screen& nextScreen, const AppSettings& settings);
    void drawSolarSystemScreen(Rectangle canvas, SolarSystem& solarSystem, PlanetExplorer& explorer, Screen& nextScreen, const AppSettings& settings);
    void drawPlanetExplorerScreen(Rectangle canvas, SolarSystem& solarSystem, PlanetExplorer& explorer, Screen& nextScreen, const FileHandler& fileHandler);
    void drawPlanetInfoScreen(Rectangle canvas, SolarSystem& solarSystem, PlanetExplorer& explorer, Screen& nextScreen, const FileHandler& fileHandler);
    void drawComparisonScreen(Rectangle canvas, SolarSystem& solarSystem, PlanetExplorer& explorer, Screen& nextScreen);
    void drawAboutScreen(Rectangle canvas, Screen& nextScreen);
    void drawSettingsScreen(Rectangle canvas, AppSettings& settings, SolarSystem& solarSystem, PlanetExplorer& explorer, const FileHandler& fileHandler, Screen& nextScreen);
};

} // namespace mars
