#pragma once

#include "raylib.h"
#include <string>

namespace mars {

// Abstract base class representing any astronomical body.
// Demonstrates abstraction, pure virtual functions, static members, and virtual destructors.
class CelestialBody {
public:
    CelestialBody();
    CelestialBody(const std::string& name,
                  double radiusKm,
                  double massEarth,
                  double distanceFromSunMKm,
                  Color visualColor);
    CelestialBody(const CelestialBody& other);
    CelestialBody& operator=(const CelestialBody& other);
    virtual ~CelestialBody();

    // Pure virtual interface (runtime polymorphism)
    virtual void update(float deltaTime) = 0;
    virtual void draw() const = 0;
    virtual std::string displayInfo() const = 0;
    virtual std::string getCategory() const = 0;

    // Encapsulated accessors
    const std::string& getName() const noexcept { return name_; }
    double getRadiusKm() const noexcept { return radiusKm_; }
    double getMassEarth() const noexcept { return massEarth_; }
    double getDistanceFromSunMKm() const noexcept { return distanceFromSunMKm_; }
    Color getVisualColor() const noexcept { return visualColor_; }

    void setName(const std::string& name);
    void setRadiusKm(double radiusKm);
    void setMassEarth(double massEarth);
    void setDistanceFromSunMKm(double distanceMKm);
    void setVisualColor(Color color) { visualColor_ = color; }

    // Static counter tracking active CelestialBody instances
    static int getTotalBodiesCreated() noexcept { return totalBodiesCreated_; }

protected:
    std::string name_;
    double radiusKm_;
    double massEarth_;
    double distanceFromSunMKm_;
    Color visualColor_;

    static int totalBodiesCreated_;
};

// Virtual inheritance leg 1: adds axial rotation state without duplicating CelestialBody
class RotatableBody : public virtual CelestialBody {
public:
    RotatableBody() = default;
    RotatableBody(float axialTiltDeg, double rotationPeriodHours, float rotationSpeed);
    ~RotatableBody() override = default;

    float getAxialTiltDeg() const noexcept { return axialTiltDeg_; }
    double getRotationPeriodHours() const noexcept { return rotationPeriodHours_; }
    float getRotationSpeed() const noexcept { return rotationSpeed_; }
    float getRotationAngle() const noexcept { return rotationAngle_; }

    void setAxialTiltDeg(float tilt) { axialTiltDeg_ = tilt; }
    void setRotationPeriodHours(double hours) { rotationPeriodHours_ = hours; }
    void setRotationSpeed(float speed) { rotationSpeed_ = speed; }
    void setRotationAngle(float angleDeg) { rotationAngle_ = angleDeg; }

protected:
    float axialTiltDeg_{0.0f};
    double rotationPeriodHours_{24.0};
    float rotationSpeed_{12.0f};
    float rotationAngle_{0.0f};
};

// Virtual inheritance leg 2: adds orbital state without duplicating CelestialBody
class OrbitableBody : public virtual CelestialBody {
public:
    OrbitableBody() = default;
    OrbitableBody(double orbitalPeriodDays, float orbitSpeed, float initialOrbitAngle);
    ~OrbitableBody() override = default;

    double getOrbitalPeriodDays() const noexcept { return orbitalPeriodDays_; }
    float getOrbitSpeed() const noexcept { return orbitSpeed_; }
    float getOrbitAngle() const noexcept { return orbitAngle_; }

    void setOrbitalPeriodDays(double days) { orbitalPeriodDays_ = days; }
    void setOrbitSpeed(float speed) { orbitSpeed_ = speed; }
    void setOrbitAngle(float angleRad) { orbitAngle_ = angleRad; }

protected:
    double orbitalPeriodDays_{365.25};
    float orbitSpeed_{1.0f};
    float orbitAngle_{0.0f};
};

} // namespace mars
