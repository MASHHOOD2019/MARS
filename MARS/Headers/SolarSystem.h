#pragma once

#include "CelestialBody.h"
#include "Planet.h"
#include "Star.h"
#include <array>
#include <string>
#include <vector>

namespace mars {

// Manages the Sun and all 8 planets, orbital animation, and polymorphic iteration.
// Demonstrates composition (owns Star and Planet array), polymorphism (CelestialBody*),
// and built-in fallback data if Data/planets.txt is missing.
class SolarSystem {
public:
    static constexpr int PLANET_COUNT = 8;

    SolarSystem();
    ~SolarSystem();

    void initializeDefaults();
    void loadAssets();
    void unloadAssets();

    void update(float deltaTime);
    void drawOrbitView(Rectangle viewport, Vector2 mousePos, bool mouseClicked, int& outClickedPlanetIndex);

    // Selection helpers
    void selectPlanet(int index);
    void selectPlanetByName(const std::string& name);
    void nextPlanet();
    void previousPlanet();

    int getSelectedIndex() const noexcept { return selectedIndex_; }
    Planet& getSelectedPlanet();
    const Planet& getSelectedPlanet() const;

    Planet& getPlanet(int index);
    const Planet& getPlanet(int index) const;
    int getPlanetCount() const noexcept { return PLANET_COUNT; }

    Star& getSun() noexcept { return sun_; }
    const Star& getSun() const noexcept { return sun_; }

    // Playback controls for Solar System screen
    bool isPaused() const noexcept { return paused_; }
    void setPaused(bool p) noexcept { paused_ = p; }
    void togglePaused() noexcept { paused_ = !paused_; }

    float getTimeScale() const noexcept { return timeScale_; }
    void setTimeScale(float scale) noexcept { timeScale_ = scale; }

    bool getShowOrbits() const noexcept { return showOrbits_; }
    void setShowOrbits(bool show) noexcept { showOrbits_ = show; }

    bool getShowLabels() const noexcept { return showLabels_; }
    void setShowLabels(bool show) noexcept { showLabels_ = show; }

    float getViewZoom() const noexcept { return viewZoom_; }
    void setViewZoom(float z) noexcept { viewZoom_ = z; }

    void applyLoadedPlanets(const std::vector<Planet>& loadedPlanets);
    void attachLocations(const std::vector<Location>& allLocations);
    void applyFavourites(const std::vector<std::string>& favNames);
    std::vector<std::string> collectFavouriteNames() const;

    // Demonstrates runtime polymorphism & dynamic_cast across CelestialBody* array
    void printSystemTelemetryToStream(std::ostream& os) const;

private:
    Star sun_;
    std::array<Planet, PLANET_COUNT> planets_;
    std::array<CelestialBody*, PLANET_COUNT + 1> bodyPointers_{}; // Polymorphic base array

    int selectedIndex_{3}; // Default: MARS (index 3 -> 04)
    bool paused_{false};
    float timeScale_{1.0f};
    bool showOrbits_{true};
    bool showLabels_{true};
    float viewZoom_{1.0f};
    Vector2 panOffset_{0.0f, 0.0f};
    int hoveredPlanetIndex_{-1};

    void rebuildBodyPointers();
};

} // namespace mars
