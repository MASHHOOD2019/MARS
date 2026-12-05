#include "PlanetData.h"

namespace mars {

const std::vector<Planet>& getPlanets() {
    // Values are rounded reference values; Venus/Uranus use sidereal rotation
    // (retrograde is indicated by a negative day length in this display model).
    static const std::vector<Planet> planets{
        {"MERCURY", "TERRESTRIAL", "A small, cratered world racing around the Sun.", "mercury.png", 4879.4, 0.387, 1407.6, 88.0, 3.70, 167.0, 0},
        {"VENUS", "TERRESTRIAL", "A cloud-covered world with an intense greenhouse atmosphere.", "venus.png", 12103.6, 0.723, -5832.5, 224.7, 8.87, 464.0, 0},
        {"EARTH", "TERRESTRIAL", "Our ocean world, and the only world known to host life.", "earth.png", 12742.0, 1.000, 23.9, 365.2, 9.81, 15.0, 1},
        {"MARS", "TERRESTRIAL", "A cold desert world with giant volcanoes and ancient valleys.", "mars.png", 6780.0, 1.524, 24.6, 687.0, 3.71, -65.0, 2},
        {"JUPITER", "GAS GIANT", "The largest planet, with deep cloud bands and powerful storms.", "jupiter.png", 139820.0, 5.203, 9.9, 4332.6, 24.79, -110.0, 95},
        {"SATURN", "GAS GIANT", "A giant planet surrounded by a broad system of icy rings.", "saturn.png", 116460.0, 9.537, 10.7, 10759.0, 10.44, -140.0, 146},
        {"URANUS", "ICE GIANT", "An ice giant that rotates at an extreme tilt.", "uranus.png", 50724.0, 19.191, -17.2, 30687.0, 8.69, -195.0, 28},
        {"NEPTUNE", "ICE GIANT", "A distant ice giant with fast winds and a dynamic atmosphere.", "neptune.png", 49244.0, 30.070, 16.1, 60190.0, 11.15, -200.0, 16}
    };
    return planets;
}

const std::vector<Location>& getLocations(const std::string& planetName) {
    // Selected educational points from the local data file. Locations are
    // schematic markers over a 2D texture, not geospatial/satellite imagery.
    static const std::vector<Location> mercury{
        {"Caloris Basin", "Impact basin", "One of Mercury's largest impact basins, about 1,550 km across.", "A vast ringed basin formed by an ancient impact.", 0.48f, 0.38f},
        {"Rembrandt Basin", "Impact basin", "A large, relatively young multi-ring basin in the southern hemisphere.", "Located in Mercury's southern hemisphere.", 0.74f, 0.68f},
        {"Kuiper Crater", "Crater", "A bright-rayed crater named for astronomer Gerard Kuiper.", "A prominent impact feature on Mercury.", 0.41f, 0.55f}
    };
    static const std::vector<Location> venus{
        {"Maxwell Montes", "Mountain range", "The highest mountain region on Venus, rising roughly 11 km above its surrounding plains.", "Part of Ishtar Terra in the northern hemisphere.", 0.51f, 0.26f},
        {"Ishtar Terra", "Highland", "A major northern highland region on Venus.", "Includes elevated terrain and broad volcanic plains.", 0.57f, 0.23f},
        {"Aphrodite Terra", "Highland", "A large equatorial highland region extending across Venus.", "A major area of elevated and fractured terrain.", 0.76f, 0.51f}
    };
    static const std::vector<Location> earth{
        {"Mount Everest", "Mountain", "Earth's highest mountain above sea level, in the Himalayas.", "Elevation: about 8.85 km above sea level.", 0.74f, 0.36f},
        {"Sahara Desert", "Desert", "A vast subtropical desert spanning much of North Africa.", "One of Earth's largest hot deserts.", 0.53f, 0.46f},
        {"Pacific Ocean", "Ocean", "The largest ocean basin on Earth.", "Contains the Mariana Trench, Earth's deepest known ocean trench.", 0.14f, 0.53f},
        {"Amazon Rainforest", "Biome", "A vast tropical rainforest region in South America.", "The Amazon Basin supports exceptional biodiversity.", 0.31f, 0.57f},
        {"Grand Canyon", "Canyon", "A steep-sided canyon carved by the Colorado River in Arizona.", "Its exposed rock layers record a long geological history.", 0.23f, 0.39f},
        {"Himalayan Region", "Mountain arc", "A high mountain arc north of the Indian subcontinent.", "Includes some of the world's highest peaks.", 0.76f, 0.38f}
    };
    static const std::vector<Location> mars{
        {"Olympus Mons", "Shield volcano", "A giant shield volcano rising about 22 km above the surrounding plains.", "The tallest known volcano in the Solar System.", 0.13f, 0.40f},
        {"Valles Marineris", "Canyon system", "A canyon system stretching thousands of kilometres near Mars's equator.", "Some sections reach several kilometres deep.", 0.34f, 0.53f},
        {"Gale Crater", "Impact crater", "A 154 km crater explored by NASA's Curiosity rover.", "Mount Sharp rises from the crater's central region.", 0.88f, 0.54f},
        {"Jezero Crater", "Ancient lake basin", "A crater containing an ancient river-delta environment explored by Perseverance.", "Delta deposits preserve clues about ancient water on Mars.", 0.72f, 0.39f},
        {"Polar Ice Caps", "Ice deposits", "Seasonal carbon-dioxide frost and water ice occur near both poles.", "The visible cap size changes with the seasons.", 0.50f, 0.12f}
    };
    static const std::vector<Location> jupiter{
        {"Great Red Spot", "Storm", "A long-lived anticyclonic storm in Jupiter's atmosphere.", "Its size and appearance change over time.", 0.70f, 0.49f},
        {"Equatorial Cloud Bands", "Cloud belts", "Alternating bright zones and darker belts encircle Jupiter.", "Powerful jet streams drive the banded appearance.", 0.35f, 0.53f},
        {"North Polar Region", "Polar storms", "A cluster of cyclones surrounds Jupiter's north polar region.", "Studied in detail by NASA's Juno spacecraft.", 0.52f, 0.13f}
    };
    static const std::vector<Location> saturn{
        {"Ring System", "Planetary rings", "Saturn's broad rings are made mostly of icy particles.", "The ring system is very wide but comparatively thin.", 0.55f, 0.49f},
        {"North Polar Hexagon", "Jet stream", "A persistent six-sided jet-stream pattern circles Saturn's north pole.", "Observed by the Cassini spacecraft.", 0.50f, 0.15f},
        {"Titan", "Moon", "Titan is Saturn's largest moon and has a dense nitrogen-rich atmosphere.", "It has lakes and seas of liquid hydrocarbons at its surface.", 0.78f, 0.58f}
    };
    static const std::vector<Location> uranus{
        {"Methane Atmosphere", "Atmosphere", "Methane in Uranus's atmosphere absorbs red light and contributes to its cyan colour.", "Uranus is an ice giant with a cold upper atmosphere.", 0.55f, 0.39f},
        {"Ring System", "Planetary rings", "Uranus has a set of narrow, dark rings.", "The planet's extreme axial tilt makes its seasons unusual.", 0.35f, 0.46f},
        {"Miranda", "Moon", "Miranda is an icy moon with a strikingly varied surface.", "It is one of Uranus's major moons.", 0.72f, 0.60f}
    };
    static const std::vector<Location> neptune{
        {"Great Dark Spot Region", "Storm system", "Neptune has hosted large, dark atmospheric vortices that change over time.", "Unlike Jupiter's Great Red Spot, dark vortices can appear and dissipate.", 0.63f, 0.46f},
        {"Cloud Bands", "Cloud bands", "Bright clouds and darker bands move through Neptune's atmosphere.", "Neptune has some of the fastest measured planetary winds.", 0.35f, 0.50f},
        {"Triton", "Moon", "Triton is Neptune's largest moon and follows a retrograde orbit.", "It is thought to be a captured Kuiper Belt object.", 0.77f, 0.64f}
    };
    if (planetName == "MERCURY") return mercury;
    if (planetName == "VENUS") return venus;
    if (planetName == "EARTH") return earth;
    if (planetName == "MARS") return mars;
    if (planetName == "JUPITER") return jupiter;
    if (planetName == "SATURN") return saturn;
    if (planetName == "URANUS") return uranus;
    if (planetName == "NEPTUNE") return neptune;
    static const std::vector<Location> none;
    return none;
}

} // namespace mars
