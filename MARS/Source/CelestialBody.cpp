#include "CelestialBody.h"
#include "AppExceptions.h"

namespace mars {

int CelestialBody::totalBodiesCreated_ = 0;

CelestialBody::CelestialBody()
    : name_("Unknown"),
      radiusKm_(1000.0),
      massEarth_(1.0),
      distanceFromSunMKm_(149.6),
      visualColor_(WHITE) {
    ++totalBodiesCreated_;
}

CelestialBody::CelestialBody(const std::string& name,
                             double radiusKm,
                             double massEarth,
                             double distanceFromSunMKm,
                             Color visualColor)
    : name_(name),
      radiusKm_(radiusKm),
      massEarth_(massEarth),
      distanceFromSunMKm_(distanceFromSunMKm),
      visualColor_(visualColor) {
    if (radiusKm <= 0.0) {
        throw DataParseException("CelestialBody radius must be positive");
    }
    ++totalBodiesCreated_;
}

CelestialBody::CelestialBody(const CelestialBody& other)
    : name_(other.name_),
      radiusKm_(other.radiusKm_),
      massEarth_(other.massEarth_),
      distanceFromSunMKm_(other.distanceFromSunMKm_),
      visualColor_(other.visualColor_) {
    ++totalBodiesCreated_;
}

CelestialBody& CelestialBody::operator=(const CelestialBody& other) {
    if (this != &other) {
        name_ = other.name_;
        radiusKm_ = other.radiusKm_;
        massEarth_ = other.massEarth_;
        distanceFromSunMKm_ = other.distanceFromSunMKm_;
        visualColor_ = other.visualColor_;
    }
    return *this;
}

CelestialBody::~CelestialBody() {
    if (totalBodiesCreated_ > 0) {
        --totalBodiesCreated_;
    }
}

void CelestialBody::setName(const std::string& name) {
    if (name.empty()) {
        throw DataParseException("CelestialBody name cannot be empty");
    }
    name_ = name;
}

void CelestialBody::setRadiusKm(double radiusKm) {
    if (radiusKm <= 0.0) {
        throw DataParseException("Radius must be greater than zero");
    }
    radiusKm_ = radiusKm;
}

void CelestialBody::setMassEarth(double massEarth) {
    if (massEarth < 0.0) {
        throw DataParseException("Mass cannot be negative");
    }
    massEarth_ = massEarth;
}

void CelestialBody::setDistanceFromSunMKm(double distanceMKm) {
    if (distanceMKm < 0.0) {
        throw DataParseException("Distance from Sun cannot be negative");
    }
    distanceFromSunMKm_ = distanceMKm;
}

RotatableBody::RotatableBody(float axialTiltDeg, double rotationPeriodHours, float rotationSpeed)
    : axialTiltDeg_(axialTiltDeg),
      rotationPeriodHours_(rotationPeriodHours),
      rotationSpeed_(rotationSpeed) {}

OrbitableBody::OrbitableBody(double orbitalPeriodDays, float orbitSpeed, float initialOrbitAngle)
    : orbitalPeriodDays_(orbitalPeriodDays),
      orbitSpeed_(orbitSpeed),
      orbitAngle_(initialOrbitAngle) {}

} // namespace mars
