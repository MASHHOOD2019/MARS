#include "SolarSystem.h"
#include "AppExceptions.h"
#include "rlgl.h"
#include <algorithm>
#include <cmath>
#include <sstream>

namespace mars {

SolarSystem::SolarSystem() {
    initializeDefaults();
}

SolarSystem::~SolarSystem() {
    unloadAssets();
}

void SolarSystem::initializeDefaults() {
    sun_ = Star("SUN", 696340.0, 333000.0, 5778.0, "Assets/Planets/sun.png");

    planets_[0] = Planet(1, "MERCURY", "SWIFT PLANET", "Terrestrial Planet",
                         2439.7, 0.055, 3.70, 167.0, "98% O2/Na",
                         "Oxygen 42%, Sodium 29%, Hydrogen 22%, Helium 6%",
                         57.9, 88.0, 1407.6, 0, "None", 0.03f, 1.60f,
                         Color{166, 162, 154, 255}, "Assets/Planets/mercury.png",
                         {"Smallest planet in the Solar System and closest to the Sun.",
                          "A single solar day on Mercury lasts 176 Earth days.",
                          "Its iron core makes up nearly 85 percent of its radius."});

    planets_[1] = Planet(2, "VENUS", "MORNING STAR", "Terrestrial Planet",
                         6051.8, 0.815, 8.87, 464.0, "96% CO2",
                         "Carbon Dioxide 96.5%, Nitrogen 3.5%, Trace Sulfur Dioxide",
                         108.2, 224.7, -5832.5, 0, "None", 177.4f, 1.18f,
                         Color{217, 179, 124, 255}, "Assets/Planets/venus.png",
                         {"Hottest planet in our Solar System due to runaway greenhouse gases.",
                          "Rotates backwards compared to almost all other planets.",
                          "Surface atmospheric pressure is 92 times greater than Earth's."});

    planets_[2] = Planet(3, "EARTH", "BLUE MARBLE", "Terrestrial Planet",
                         6371.0, 1.000, 9.81, 15.0, "78% N2",
                         "Nitrogen 78%, Oxygen 21%, Argon 0.9%, CO2 0.04%",
                         149.6, 365.2, 23.9, 1, "Moon", 23.44f, 1.00f,
                         Color{62, 130, 196, 255}, "Assets/Planets/earth.png",
                         {"Only known world with stable liquid surface oceans and confirmed life.",
                          "Protected from solar wind by a dynamic dipole magnetic field.",
                          "Over 71 percent of Earth's surface is covered by oceans."});

    planets_[3] = Planet(4, "MARS", "RED PLANET", "Terrestrial Planet",
                         3390.0, 0.107, 3.69, -67.0, "95% CO2",
                         "Carbon Dioxide 95%, Nitrogen 3%, Argon 1.6%",
                         227.9, 687.0, 24.6, 2, "Phobos, Deimos", 25.19f, 0.80f,
                         Color{201, 90, 58, 255}, "Assets/Planets/mars.png",
                         {"Home to Olympus Mons, the tallest volcano in the Solar System.",
                          "Valles Marineris stretches over 4,000 km along the Martian equator.",
                          "Reddish color comes from widespread iron oxide dust across the regolith."});

    planets_[4] = Planet(5, "JUPITER", "GAS GIANT", "Gas Giant",
                         69911.0, 317.8, 24.79, -110.0, "90% H2",
                         "Hydrogen 90%, Helium 10%, Trace Ammonia & Methane",
                         778.5, 4332.6, 9.9, 95, "Io, Europa, Ganymede, Callisto", 3.13f, 0.44f,
                         Color{212, 164, 118, 255}, "Assets/Planets/jupiter.png",
                         {"Largest planet in the Solar System, more massive than all others combined.",
                          "The Great Red Spot is a persistent anticyclonic storm wider than Earth.",
                          "Completes a full rotation in less than 10 hours."});

    planets_[5] = Planet(6, "SATURN", "RINGED JEWEL", "Gas Giant",
                         58232.0, 95.16, 10.44, -140.0, "96% H2",
                         "Hydrogen 96.3%, Helium 3.25%, Trace Methane",
                         1434.0, 10759.0, 10.7, 146, "Titan, Enceladus, Rhea, Mimas", 26.73f, 0.32f,
                         Color{226, 200, 142, 255}, "Assets/Planets/saturn.png",
                         {"Adorned with a vast ring system made of water ice and rocky debris.",
                          "Average density is lower than liquid water.",
                          "A giant hexagonal jet stream circles its north polar vortex."});

    planets_[6] = Planet(7, "URANUS", "ICE GIANT", "Ice Giant",
                         25362.0, 14.54, 8.69, -195.0, "83% H2",
                         "Hydrogen 82.5%, Helium 15.2%, Methane 2.3%",
                         2871.0, 30687.0, -17.2, 28, "Titania, Oberon, Miranda, Ariel", 97.77f, 0.22f,
                         Color{126, 203, 212, 255}, "Assets/Planets/uranus.png",
                         {"Rotates on its side with an extreme axial tilt of nearly 98 degrees.",
                          "Methane gas in the upper atmosphere gives its pale cyan hue.",
                          "First planet discovered with a telescope, by William Herschel in 1781."});

    planets_[7] = Planet(8, "NEPTUNE", "WINDY GIANT", "Ice Giant",
                         24622.0, 17.15, 11.15, -200.0, "80% H2",
                         "Hydrogen 80%, Helium 19%, Methane 1.5%",
                         4495.0, 60190.0, 16.1, 16, "Triton, Proteus, Nereid", 28.32f, 0.18f,
                         Color{70, 110, 230, 255}, "Assets/Planets/neptune.png",
                         {"Supersonic winds exceed 2,000 km/h across its upper cloud decks.",
                          "Triton, its largest moon, orbits backwards and erupts nitrogen geysers.",
                          "First planet predicted by mathematics before being seen by telescope."});

    selectedIndex_ = 3; // Default MARS
    rebuildBodyPointers();
}

void SolarSystem::rebuildBodyPointers() {
    bodyPointers_[0] = &sun_;
    for (int i = 0; i < PLANET_COUNT; ++i) {
        bodyPointers_[static_cast<std::size_t>(i + 1)] = &planets_[static_cast<std::size_t>(i)];
    }
}

void SolarSystem::loadAssets() {
    sun_.loadTextureAsset();
    for (auto& planet : planets_) {
        planet.loadTextureAsset();
    }
}

void SolarSystem::unloadAssets() {
    sun_.unloadTextureAsset();
    for (auto& planet : planets_) {
        planet.unloadTextureAsset();
    }
}

void SolarSystem::update(float deltaTime) {
    if (paused_) return;

    const float scaledDt = deltaTime * timeScale_;
    // Polymorphic update over CelestialBody* array
    for (CelestialBody* body : bodyPointers_) {
        if (body != nullptr) {
            body->update(scaledDt);
        }
    }
}

void SolarSystem::drawOrbitView(Rectangle viewport, Vector2 mousePos, bool mouseClicked, int& outClickedPlanetIndex) {
    outClickedPlanetIndex = -1;
    hoveredPlanetIndex_ = -1;

    // Mouse wheel zoom inside solar system viewport
    if (CheckCollisionPointRec(mousePos, viewport)) {
        float wheel = GetMouseWheelMove();
        if (std::fabs(wheel) > 0.01f) {
            viewZoom_ = std::clamp(viewZoom_ + wheel * 0.08f, 0.65f, 1.85f);
        }
    }

    const float cx = viewport.x + viewport.width * 0.5f + panOffset_.x;
    const float cy = viewport.y + viewport.height * 0.5f + panOffset_.y;
    const float maxRadiusX = (viewport.width * 0.43f) * viewZoom_;
    const float maxRadiusY = (viewport.height * 0.40f) * viewZoom_;

    // Visually spaced orbit radii & visual planet radii (clearly labeled as visual model)
    static constexpr float orbitFractions[PLANET_COUNT] = {
        0.16f, 0.24f, 0.34f, 0.44f, 0.58f, 0.72f, 0.85f, 0.96f
    };
    static constexpr float visualRadii[PLANET_COUNT] = {
        7.5f, 10.5f, 11.5f, 9.5f, 22.0f, 18.5f, 14.0f, 13.5f
    };

    BeginScissorMode(static_cast<int>(viewport.x), static_cast<int>(viewport.y),
                     static_cast<int>(viewport.width), static_cast<int>(viewport.height));

    // Sun radial glow
    const float sunRadius = 30.0f * viewZoom_;
    DrawCircleGradient(static_cast<int>(cx), static_cast<int>(cy), sunRadius * 3.1f,
                       Color{255, 170, 45, 75}, Color{255, 140, 20, 0});
    DrawCircleGradient(static_cast<int>(cx), static_cast<int>(cy), sunRadius * 1.7f,
                       Color{255, 220, 120, 150}, Color{255, 160, 40, 0});
    if (sun_.hasTexture()) {
        const Texture2D& tex = sun_.getTexture();
        Rectangle src{0, 0, static_cast<float>(tex.width), static_cast<float>(tex.height)};
        Rectangle dst{cx - sunRadius, cy - sunRadius, sunRadius * 2.0f, sunRadius * 2.0f};
        DrawCircle(static_cast<int>(cx), static_cast<int>(cy), sunRadius, Color{255, 200, 80, 255});
        DrawTexturePro(tex, src, dst, Vector2{0, 0}, 0.0f, Color{255, 240, 200, 180});
    } else {
        DrawCircle(static_cast<int>(cx), static_cast<int>(cy), sunRadius, Color{255, 195, 75, 255});
    }
    if (showLabels_) {
        DrawText("SUN", static_cast<int>(cx - MeasureText("SUN", 13) * 0.5f),
                 static_cast<int>(cy + sunRadius + 8), 13, Color{255, 220, 145, 220});
    }

    // Orbit ellipses & planets
    for (int i = 0; i < PLANET_COUNT; ++i) {
        const Planet& p = planets_[static_cast<std::size_t>(i)];
        const float rx = maxRadiusX * orbitFractions[i];
        const float ry = maxRadiusY * orbitFractions[i];

        if (showOrbits_) {
            Color orbitCol = (i == selectedIndex_)
                ? Color{201, 74, 56, 175}
                : Color{120, 145, 175, 58};
            DrawEllipseLines(static_cast<int>(cx), static_cast<int>(cy), rx, ry, orbitCol);
        }

        const float angle = p.getOrbitAngle();
        const float px = cx + rx * std::cos(angle);
        const float py = cy + ry * std::sin(angle);
        const float pr = visualRadii[i] * std::clamp(viewZoom_, 0.8f, 1.45f);

        const float distToMouse = std::hypot(mousePos.x - px, mousePos.y - py);
        const bool hovered = distToMouse <= std::max(pr + 10.0f, 18.0f) && CheckCollisionPointRec(mousePos, viewport);
        if (hovered) {
            hoveredPlanetIndex_ = i;
            if (mouseClicked) {
                outClickedPlanetIndex = i;
            }
        }

        // Selection / hover halo
        if (i == selectedIndex_) {
            DrawCircleLines(static_cast<int>(px), static_cast<int>(py), pr + 8.0f, Color{201, 74, 56, 230});
            DrawCircleGradient(static_cast<int>(px), static_cast<int>(py), pr + 14.0f,
                               Color{201, 74, 56, 70}, Color{201, 74, 56, 0});
        } else if (hovered) {
            DrawCircleLines(static_cast<int>(px), static_cast<int>(py), pr + 6.0f, Color{110, 195, 245, 220});
        }

        // Planet body + subtle terminator shading
        DrawCircle(static_cast<int>(px), static_cast<int>(py), pr, p.getVisualColor());
        DrawCircleGradient(static_cast<int>(px - pr * 0.25f), static_cast<int>(py - pr * 0.25f),
                           pr * 1.05f, Color{255, 255, 255, 55}, Color{0, 0, 0, 110});

        // Rings for Saturn and Uranus
        if (p.getName() == "SATURN") {
            DrawEllipseLines(static_cast<int>(px), static_cast<int>(py), pr * 1.95f, pr * 0.55f, Color{230, 208, 155, 210});
            DrawEllipseLines(static_cast<int>(px), static_cast<int>(py), pr * 1.68f, pr * 0.46f, Color{205, 180, 130, 160});
        } else if (p.getName() == "URANUS") {
            DrawEllipseLines(static_cast<int>(px), static_cast<int>(py), pr * 0.42f, pr * 1.65f, Color{150, 220, 230, 145});
        }

        if (showLabels_) {
            const char* label = p.getName().c_str();
            const int tw = MeasureText(label, 12);
            Color labelCol = (i == selectedIndex_) ? WHITE : Color{195, 208, 224, 215};
            DrawText(label, static_cast<int>(px - tw * 0.5f), static_cast<int>(py + pr + 7), 12, labelCol);
        }
    }

    EndScissorMode();
}

void SolarSystem::selectPlanet(int index) {
    if (index < 0 || index >= PLANET_COUNT) {
        throw InvalidSelectionException("Planet index out of range: " + std::to_string(index));
    }
    selectedIndex_ = index;
}

void SolarSystem::selectPlanetByName(const std::string& name) {
    for (int i = 0; i < PLANET_COUNT; ++i) {
        if (planets_[static_cast<std::size_t>(i)].getName() == name) {
            selectedIndex_ = i;
            return;
        }
    }
    throw InvalidSelectionException("Unknown planet name: " + name);
}

void SolarSystem::nextPlanet() {
    selectedIndex_ = (selectedIndex_ + 1) % PLANET_COUNT;
}

void SolarSystem::previousPlanet() {
    selectedIndex_ = (selectedIndex_ - 1 + PLANET_COUNT) % PLANET_COUNT;
}

Planet& SolarSystem::getSelectedPlanet() {
    return planets_[static_cast<std::size_t>(selectedIndex_)];
}

const Planet& SolarSystem::getSelectedPlanet() const {
    return planets_[static_cast<std::size_t>(selectedIndex_)];
}

Planet& SolarSystem::getPlanet(int index) {
    if (index < 0 || index >= PLANET_COUNT) {
        throw InvalidSelectionException("Planet index out of bounds");
    }
    return planets_[static_cast<std::size_t>(index)];
}

const Planet& SolarSystem::getPlanet(int index) const {
    if (index < 0 || index >= PLANET_COUNT) {
        throw InvalidSelectionException("Planet index out of bounds");
    }
    return planets_[static_cast<std::size_t>(index)];
}

void SolarSystem::applyLoadedPlanets(const std::vector<Planet>& loadedPlanets) {
    if (loadedPlanets.size() != PLANET_COUNT) {
        return; // Keep deterministic built-in defaults if file is incomplete
    }
    for (int i = 0; i < PLANET_COUNT; ++i) {
        planets_[static_cast<std::size_t>(i)] = loadedPlanets[static_cast<std::size_t>(i)];
    }
    rebuildBodyPointers();
}

void SolarSystem::attachLocations(const std::vector<Location>& allLocations) {
    for (const auto& loc : allLocations) {
        for (auto& planet : planets_) {
            if (planet.getName() == loc.getPlanetName()) {
                planet.addLocation(loc);
                break;
            }
        }
    }
}

void SolarSystem::applyFavourites(const std::vector<std::string>& favNames) {
    for (auto& planet : planets_) {
        bool isFav = std::find(favNames.begin(), favNames.end(), planet.getName()) != favNames.end();
        planet.setFavourite(isFav);
    }
}

std::vector<std::string> SolarSystem::collectFavouriteNames() const {
    std::vector<std::string> favs;
    for (const auto& planet : planets_) {
        if (planet.isFavourite()) {
            favs.push_back(planet.getName());
        }
    }
    return favs;
}

void SolarSystem::printSystemTelemetryToStream(std::ostream& os) const {
    for (const CelestialBody* body : bodyPointers_) {
        if (body == nullptr) continue;
        // Demonstrates dynamic_cast runtime type inspection
        if (const auto* star = dynamic_cast<const Star*>(body)) {
            os << "[STAR] " << star->displayInfo() << '\n';
        } else if (const auto* planet = dynamic_cast<const Planet*>(body)) {
            os << "[PLANET] " << planet->displayInfo() << '\n';
        }
    }
}

} // namespace mars
