#pragma once

#include "CelestialBody.h"
#include "Explorable.h"
#include "Location.h"
#include <array>
#include <istream>
#include <ostream>
#include <string>
#include <vector>

namespace mars {

class PlanetMapper;
class FileHandler;

// Represents a major planet in the Solar System.
// Demonstrates:
//  - Multiple Inheritance (RotatableBody + OrbitableBody + Explorable)
//  - Diamond Problem Resolution via virtual inheritance of CelestialBody
//  - Composition (owns std::vector<Location> discovery points)
//  - Operator overloading (==, <, <<, >>)
//  - Friend class/function relationships
class Planet : public RotatableBody, public OrbitableBody, public Explorable {
public:
    static constexpr double EARTH_GRAVITY_MS2 = 9.81;
    static constexpr double AU_IN_MILLION_KM = 149.6;

    Planet();
    Planet(int index,
           const std::string& name,
           const std::string& tagline,
           const std::string& planetType,
           double radiusKm,
           double massEarth,
           double gravityMS2,
           double temperatureC,
           const std::string& atmosphereShort,
           const std::string& atmosphereDetail,
           double distanceFromSunMKm,
           double orbitalPeriodDays,
           double rotationPeriodHours,
           int moonCount,
           const std::string& moonsList,
           float axialTiltDeg,
           float orbitSpeed,
           Color visualColor,
           const std::string& texturePath,
           const std::array<std::string, 3>& facts);
    Planet(const Planet& other);
    Planet& operator=(const Planet& other);
    ~Planet() override;

    // Overridden polymorphic methods from CelestialBody
    void update(float deltaTime) override;
    void draw() const override;
    std::string displayInfo() const override;
    std::string getCategory() const override { return planetType_; }

    // Explorable interface implementation
    std::size_t getLocationCount() const override { return locations_.size(); }
    const Location* findLocationByName(const std::string& name) const override;
    void addLocation(const Location& location) override;

    // Texture lifecycle (never copies GPU Texture2D ownership casually)
    void loadTextureAsset();
    void unloadTextureAsset();
    bool hasTexture() const noexcept { return textureLoaded_; }
    const Texture2D& getTexture() const noexcept { return surfaceTexture_; }

    // Accessors
    int getIndex() const noexcept { return index_; }
    const std::string& getTagline() const noexcept { return tagline_; }
    const std::string& getPlanetType() const noexcept { return planetType_; }
    double getGravity() const noexcept { return gravityMS2_; }
    double getTemperatureC() const noexcept { return temperatureC_; }
    const std::string& getAtmosphereShort() const noexcept { return atmosphereShort_; }
    const std::string& getAtmosphereDetail() const noexcept { return atmosphereDetail_; }
    int getMoonCount() const noexcept { return moonCount_; }
    const std::string& getMoonsList() const noexcept { return moonsList_; }
    const std::string& getTexturePath() const noexcept { return texturePath_; }
    const std::array<std::string, 3>& getFacts() const noexcept { return facts_; }
    const std::vector<Location>& getLocations() const noexcept { return locations_; }
    bool isFavourite() const noexcept { return favourite_; }

    void setFavourite(bool fav) noexcept { favourite_ = fav; }
    void toggleFavourite() noexcept { favourite_ = !favourite_; }
    void setTemperatureC(double tempC);
    void setGravity(double g);

    // Serialization helper
    std::string serialize() const;

    // Operator overloading
    bool operator==(const Planet& other) const;
    bool operator<(const Planet& other) const;

    static int getTotalPlanetsCount() noexcept { return totalPlanetsCount_; }

    friend class PlanetMapper;
    friend class FileHandler;
    friend std::ostream& operator<<(std::ostream& os, const Planet& planet);
    friend std::istream& operator>>(std::istream& is, Planet& planet);

private:
    int index_{0};
    std::string tagline_;
    std::string planetType_;
    double gravityMS2_{9.81};
    double temperatureC_{15.0};
    std::string atmosphereShort_;
    std::string atmosphereDetail_;
    int moonCount_{0};
    std::string moonsList_;
    std::string texturePath_;
    std::array<std::string, 3> facts_{};
    std::vector<Location> locations_;
    bool favourite_{false};

    Texture2D surfaceTexture_{};
    bool textureLoaded_{false};

    static int totalPlanetsCount_;
};

} // namespace mars
