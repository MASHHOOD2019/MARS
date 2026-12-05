#pragma once

#include <string>
#include <vector>

namespace mars {

// Compact facts model used by the native SFML screens.
struct Planet {
    std::string name;
    std::string category;
    std::string summary;
    std::string imagePath;
    double diameterKm{};
    double distanceAu{};
    double dayHours{};
    double orbitalDays{};
    double gravityMs2{};
    double averageTempC{};
    int knownMoons{};
};

struct Location {
    std::string name;
    std::string category;
    std::string description;
    std::string facts;
    float mapX{}; // normalized position on the illustrative 2D map
    float mapY{};
};

const std::vector<Planet>& getPlanets();
const std::vector<Location>& getLocations(const std::string& planetName);

} // namespace mars
