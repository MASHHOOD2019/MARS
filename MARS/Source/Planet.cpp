#include "Planet.h"
#include "AppExceptions.h"
#include "PlanetMapper.h"
#include <algorithm>
#include <iomanip>
#include <sstream>

namespace mars {

int Planet::totalPlanetsCount_ = 0;

Planet::Planet()
    : CelestialBody("MARS", 3390.0, 0.107, 227.9, Color{201, 90, 58, 255}),
      RotatableBody(25.19f, 24.6, 12.0f),
      OrbitableBody(687.0, 0.8f, 0.0f),
      index_(4),
      tagline_("RED PLANET"),
      planetType_("Terrestrial Planet") {
    ++totalPlanetsCount_;
}

Planet::Planet(int index,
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
               const std::array<std::string, 3>& facts)
    : CelestialBody(name, radiusKm, massEarth, distanceFromSunMKm, visualColor),
      RotatableBody(axialTiltDeg, rotationPeriodHours, 14.0f),
      OrbitableBody(orbitalPeriodDays, orbitSpeed, static_cast<float>(index) * 0.78f),
      index_(index),
      tagline_(tagline),
      planetType_(planetType),
      gravityMS2_(gravityMS2),
      temperatureC_(temperatureC),
      atmosphereShort_(atmosphereShort),
      atmosphereDetail_(atmosphereDetail),
      moonCount_(moonCount),
      moonsList_(moonsList),
      texturePath_(texturePath),
      facts_(facts) {
    ++totalPlanetsCount_;
}

Planet::Planet(const Planet& other)
    : CelestialBody(other),
      RotatableBody(other),
      OrbitableBody(other),
      index_(other.index_),
      tagline_(other.tagline_),
      planetType_(other.planetType_),
      gravityMS2_(other.gravityMS2_),
      temperatureC_(other.temperatureC_),
      atmosphereShort_(other.atmosphereShort_),
      atmosphereDetail_(other.atmosphereDetail_),
      moonCount_(other.moonCount_),
      moonsList_(other.moonsList_),
      texturePath_(other.texturePath_),
      facts_(other.facts_),
      locations_(other.locations_),
      favourite_(other.favourite_),
      surfaceTexture_{},
      textureLoaded_(false) {
    ++totalPlanetsCount_;
}

Planet& Planet::operator=(const Planet& other) {
    if (this != &other) {
        unloadTextureAsset();
        CelestialBody::operator=(other);
        axialTiltDeg_ = other.axialTiltDeg_;
        rotationPeriodHours_ = other.rotationPeriodHours_;
        rotationSpeed_ = other.rotationSpeed_;
        rotationAngle_ = other.rotationAngle_;
        orbitalPeriodDays_ = other.orbitalPeriodDays_;
        orbitSpeed_ = other.orbitSpeed_;
        orbitAngle_ = other.orbitAngle_;
        index_ = other.index_;
        tagline_ = other.tagline_;
        planetType_ = other.planetType_;
        gravityMS2_ = other.gravityMS2_;
        temperatureC_ = other.temperatureC_;
        atmosphereShort_ = other.atmosphereShort_;
        atmosphereDetail_ = other.atmosphereDetail_;
        moonCount_ = other.moonCount_;
        moonsList_ = other.moonsList_;
        texturePath_ = other.texturePath_;
        facts_ = other.facts_;
        locations_ = other.locations_;
        favourite_ = other.favourite_;
    }
    return *this;
}

Planet::~Planet() {
    unloadTextureAsset();
    if (totalPlanetsCount_ > 0) {
        --totalPlanetsCount_;
    }
}

void Planet::update(float deltaTime) {
    orbitAngle_ += orbitSpeed_ * 0.25f * deltaTime;
    if (orbitAngle_ > 2.0f * PI) {
        orbitAngle_ -= 2.0f * PI;
    }
    rotationAngle_ += rotationSpeed_ * deltaTime;
    if (rotationAngle_ >= 360.0f) {
        rotationAngle_ -= 360.0f;
    }
}

void Planet::draw() const {
    DrawCircle(0, 0, 14.0f, visualColor_);
}

std::string Planet::displayInfo() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << index_ << ". " << name_ << " (" << planetType_ << ") | "
        << "Radius: " << radiusKm_ << " km | Gravity: " << gravityMS2_
        << " m/s^2 | Temp: " << temperatureC_ << " C | Moons: " << moonCount_;
    return oss.str();
}

const Location* Planet::findLocationByName(const std::string& name) const {
    for (const auto& loc : locations_) {
        if (loc.getName() == name) {
            return &loc;
        }
    }
    return nullptr;
}

void Planet::addLocation(const Location& location) {
    locations_.push_back(location);
}

void Planet::loadTextureAsset() {
    if (textureLoaded_) return;
    if (FileExists(texturePath_.c_str())) {
        surfaceTexture_ = LoadTexture(texturePath_.c_str());
        if (surfaceTexture_.id > 0) {
            SetTextureFilter(surfaceTexture_, TEXTURE_FILTER_BILINEAR);
            textureLoaded_ = true;
        }
    }
}

void Planet::unloadTextureAsset() {
    if (textureLoaded_) {
        UnloadTexture(surfaceTexture_);
        surfaceTexture_ = Texture2D{};
        textureLoaded_ = false;
    }
}

void Planet::setTemperatureC(double tempC) {
    if (tempC < -273.15) {
        throw DataParseException("Temperature below absolute zero");
    }
    temperatureC_ = tempC;
}

void Planet::setGravity(double g) {
    if (g <= 0.0) {
        throw DataParseException("Surface gravity must be positive");
    }
    gravityMS2_ = g;
}

std::string Planet::serialize() const {
    return PlanetMapper::toDelimitedLine(*this);
}

bool Planet::operator==(const Planet& other) const {
    return name_ == other.name_;
}

bool Planet::operator<(const Planet& other) const {
    return distanceFromSunMKm_ < other.distanceFromSunMKm_;
}

std::ostream& operator<<(std::ostream& os, const Planet& planet) {
    os << planet.serialize();
    return os;
}

std::istream& operator>>(std::istream& is, Planet& planet) {
    std::string line;
    if (std::getline(is, line)) {
        planet = PlanetMapper::fromDelimitedLine(line, 1);
    }
    return is;
}

} // namespace mars
