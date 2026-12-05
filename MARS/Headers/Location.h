#pragma once

#include "raylib.h"
#include <ostream>
#include <string>

namespace mars {

// Represents a selectable surface discovery point on a planet.
// Demonstrates encapsulation, constructors, function overloading, and 3D spherical math.
class Location {
public:
    Location();
    Location(const std::string& planetName,
             const std::string& name,
             double latitudeDeg,
             double longitudeDeg,
             const std::string& category,
             const std::string& shortDesc,
             const std::string& facts);
    Location(const Location& other) = default;
    Location& operator=(const Location& other) = default;
    ~Location() = default;

    // Converts geographic (latitude, longitude) into a 3D point on a sphere of radius R.
    // Matches standard equirectangular UV projection (+Y north pole, +Z prime meridian).
    Vector3 getSurfacePosition(float sphereRadius) const;

    // Overloaded coordinate setters (compile-time polymorphism)
    void setCoordinates(double latitudeDeg, double longitudeDeg);
    void setCoordinates(const std::string& latLonCsv);

    // Getters & validated setters
    const std::string& getPlanetName() const noexcept { return planetName_; }
    const std::string& getName() const noexcept { return name_; }
    double getLatitude() const noexcept { return latitude_; }
    double getLongitude() const noexcept { return longitude_; }
    const std::string& getCategory() const noexcept { return category_; }
    const std::string& getShortDescription() const noexcept { return shortDescription_; }
    const std::string& getFacts() const noexcept { return facts_; }

    void setPlanetName(const std::string& planetName) { planetName_ = planetName; }
    void setName(const std::string& name) { name_ = name; }
    void setCategory(const std::string& category) { category_ = category; }
    void setShortDescription(const std::string& desc) { shortDescription_ = desc; }
    void setFacts(const std::string& facts) { facts_ = facts; }

    std::string getFormattedCoordinates() const;
    std::string displayInfo() const;

    bool operator==(const Location& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Location& loc);

private:
    std::string planetName_;
    std::string name_;
    double latitude_;
    double longitude_;
    std::string category_;
    std::string shortDescription_;
    std::string facts_;
};

} // namespace mars
