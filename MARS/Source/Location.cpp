#include "Location.h"
#include "AppExceptions.h"
#include <cmath>
#include <iomanip>
#include <sstream>

namespace mars {

Location::Location()
    : planetName_("MARS"),
      name_("Unnamed Site"),
      latitude_(0.0),
      longitude_(0.0),
      category_("Landmark"),
      shortDescription_(""),
      facts_("") {}

Location::Location(const std::string& planetName,
                   const std::string& name,
                   double latitudeDeg,
                   double longitudeDeg,
                   const std::string& category,
                   const std::string& shortDesc,
                   const std::string& facts)
    : planetName_(planetName),
      name_(name),
      latitude_(0.0),
      longitude_(0.0),
      category_(category),
      shortDescription_(shortDesc),
      facts_(facts) {
    setCoordinates(latitudeDeg, longitudeDeg);
}

Vector3 Location::getSurfacePosition(float sphereRadius) const {
    const float latRad = static_cast<float>(latitude_) * DEG2RAD;
    const float lonRad = static_cast<float>(longitude_) * DEG2RAD;

    const float x = sphereRadius * std::cos(latRad) * std::sin(lonRad);
    const float y = sphereRadius * std::sin(latRad);
    const float z = sphereRadius * std::cos(latRad) * std::cos(lonRad);
    return Vector3{x, y, z};
}

void Location::setCoordinates(double latitudeDeg, double longitudeDeg) {
    if (latitudeDeg < -90.0 || latitudeDeg > 90.0) {
        throw DataParseException("Latitude out of range [-90, 90]");
    }
    if (longitudeDeg < -180.0 || longitudeDeg > 180.0) {
        throw DataParseException("Longitude out of range [-180, 180]");
    }
    latitude_ = latitudeDeg;
    longitude_ = longitudeDeg;
}

void Location::setCoordinates(const std::string& latLonCsv) {
    const std::size_t comma = latLonCsv.find(',');
    if (comma == std::string::npos) {
        throw DataParseException("Expected 'lat,lon' coordinate format");
    }
    try {
        double lat = std::stod(latLonCsv.substr(0, comma));
        double lon = std::stod(latLonCsv.substr(comma + 1));
        setCoordinates(lat, lon);
    } catch (const AppException&) {
        throw;
    } catch (...) {
        throw DataParseException("Invalid numeric coordinate string: " + latLonCsv);
    }
}

std::string Location::getFormattedCoordinates() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << std::fabs(latitude_) << (latitude_ >= 0.0 ? " N, " : " S, ")
        << std::fabs(longitude_) << (longitude_ >= 0.0 ? " E" : " W");
    return oss.str();
}

std::string Location::displayInfo() const {
    std::ostringstream oss;
    oss << name_ << " (" << category_ << ") [" << getFormattedCoordinates() << "]\n"
        << shortDescription_ << "\nFact: " << facts_;
    return oss.str();
}

bool Location::operator==(const Location& other) const {
    return planetName_ == other.planetName_ && name_ == other.name_;
}

std::ostream& operator<<(std::ostream& os, const Location& loc) {
    os << loc.planetName_ << " | " << loc.name_ << " (" << loc.getFormattedCoordinates() << ")";
    return os;
}

} // namespace mars
