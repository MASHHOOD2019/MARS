#include "PlanetData.h"

#include <cassert>
#include <iostream>

int main() {
    const auto& planets = mars::getPlanets();
    assert(planets.size() == 8);
    assert(planets[0].name == "MERCURY");
    assert(planets[3].name == "MARS");
    assert(planets[7].name == "NEPTUNE");
    for (const auto& planet : planets) {
        assert(!planet.imagePath.empty());
        assert(planet.diameterKm > 0.0);
        assert(planet.orbitalDays > 0.0);
    }
    assert(mars::getLocations("MARS").size() >= 3);
    assert(mars::getLocations("EARTH").size() >= 3);
    std::cout << "Planet data checks passed.\n";
}
