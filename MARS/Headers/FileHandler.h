#pragma once

#include "Location.h"
#include "Planet.h"
#include <string>
#include <vector>

namespace mars {

// Persistent user preferences stored in Data/settings.txt
struct AppSettings {
    bool starfieldEnabled{true};
    bool autoRotateEnabled{true};
    float defaultRotationSpeed{0.35f};
    bool earthCloudsEnabled{true};
    bool showLabels{true};
    bool showOrbits{true};
};

// Handles local file I/O, serialization, favourites, and settings persistence.
// Demonstrates exception handling, custom exceptions, and overloaded save methods.
class FileHandler {
public:
    explicit FileHandler(const std::string& dataDirectory = "Data");

    std::vector<Planet> loadPlanets(const std::string& filename = "planets.txt") const;
    std::vector<Location> loadLocations(const std::string& filename = "locations.txt") const;
    std::vector<std::string> loadFavourites(const std::string& filename = "favourites.txt") const;
    AppSettings loadSettings(const std::string& filename = "settings.txt") const;

    // Overloaded save functions (compile-time polymorphism)
    void save(const std::vector<std::string>& favourites, const std::string& filename = "favourites.txt") const;
    void save(const AppSettings& settings, const std::string& filename = "settings.txt") const;
    void save(const std::vector<Planet>& planets, const std::string& filename = "planets_export.txt") const;

    const std::string& getDataDirectory() const noexcept { return dataDirectory_; }

private:
    std::string buildPath(const std::string& filename) const;
    std::string dataDirectory_;
};

} // namespace mars
