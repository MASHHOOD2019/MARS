#pragma once

#include "Location.h"
#include "Planet.h"
#include <string>
#include <vector>

namespace mars {

// Data Transfer Object used by UI cards on the landing page & summary panels
struct PlanetSummaryDTO {
    int index{0};
    std::string name;
    std::string tagline;
    std::string atmosphere;
    std::string climate;
    std::string gravity;
    std::string moons;
    std::string radius;
    std::string orbitalPeriod;
};

// Mapper class responsible for translating between raw text records, domain objects, and UI DTOs.
class PlanetMapper {
public:
    static Planet fromDelimitedLine(const std::string& line, int lineNumber);
    static std::string toDelimitedLine(const Planet& planet);

    static Location locationFromDelimitedLine(const std::string& line, int lineNumber);
    static std::string locationToDelimitedLine(const Location& loc);

    static PlanetSummaryDTO toSummaryDTO(const Planet& planet);

    static std::vector<std::string> split(const std::string& text, char delimiter);
    static Color parseHexColor(const std::string& hex);
    static std::string formatHexColor(Color color);
};

} // namespace mars
