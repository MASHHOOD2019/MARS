#include "FileHandler.h"
#include "AppExceptions.h"
#include "PlanetMapper.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace mars {

// ============================================================================
// PlanetMapper Implementation
// ============================================================================

std::vector<std::string> PlanetMapper::split(const std::string& text, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(text);
    std::string item;
    while (std::getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }
    return tokens;
}

Color PlanetMapper::parseHexColor(const std::string& hex) {
    if (hex.size() < 6) {
        return Color{180, 180, 195, 255};
    }
    try {
        unsigned int r = static_cast<unsigned int>(std::stoul(hex.substr(0, 2), nullptr, 16));
        unsigned int g = static_cast<unsigned int>(std::stoul(hex.substr(2, 2), nullptr, 16));
        unsigned int b = static_cast<unsigned int>(std::stoul(hex.substr(4, 2), nullptr, 16));
        return Color{static_cast<unsigned char>(r), static_cast<unsigned char>(g), static_cast<unsigned char>(b), 255};
    } catch (...) {
        return Color{180, 180, 195, 255};
    }
}

std::string PlanetMapper::formatHexColor(Color color) {
    std::ostringstream oss;
    oss << std::uppercase << std::hex << std::setfill('0')
        << std::setw(2) << static_cast<int>(color.r)
        << std::setw(2) << static_cast<int>(color.g)
        << std::setw(2) << static_cast<int>(color.b);
    return oss.str();
}

Planet PlanetMapper::fromDelimitedLine(const std::string& line, int lineNumber) {
    auto cols = split(line, '|');
    if (cols.size() < 22) {
        throw DataParseException("Expected 22 pipe-separated columns for Planet, found " + std::to_string(cols.size()), lineNumber);
    }

    try {
        int index = std::stoi(cols[0]);
        const std::string& name = cols[1];
        const std::string& tagline = cols[2];
        const std::string& type = cols[3];
        double radiusKm = std::stod(cols[4]);
        double massEarth = std::stod(cols[5]);
        double gravity = std::stod(cols[6]);
        double tempC = std::stod(cols[7]);
        const std::string& atmShort = cols[8];
        const std::string& atmDetail = cols[9];
        double distMKm = std::stod(cols[10]);
        double orbitalDays = std::stod(cols[11]);
        double rotationHours = std::stod(cols[12]);
        int moonCount = std::stoi(cols[13]);
        const std::string& moonsList = cols[14];
        float axialTilt = std::stof(cols[15]);
        float orbitSpeed = std::stof(cols[16]);
        Color color = parseHexColor(cols[17]);
        const std::string& texPath = cols[18];
        std::array<std::string, 3> facts{cols[19], cols[20], cols[21]};

        return Planet(index, name, tagline, type, radiusKm, massEarth, gravity, tempC,
                      atmShort, atmDetail, distMKm, orbitalDays, rotationHours,
                      moonCount, moonsList, axialTilt, orbitSpeed, color, texPath, facts);
    } catch (const AppException&) {
        throw;
    } catch (const std::exception& e) {
        throw DataParseException(std::string("Invalid numeric conversion: ") + e.what(), lineNumber);
    }
}

std::string PlanetMapper::toDelimitedLine(const Planet& planet) {
    std::ostringstream oss;
    oss << planet.index_ << "|"
        << planet.name_ << "|"
        << planet.tagline_ << "|"
        << planet.planetType_ << "|"
        << planet.radiusKm_ << "|"
        << planet.massEarth_ << "|"
        << planet.gravityMS2_ << "|"
        << planet.temperatureC_ << "|"
        << planet.atmosphereShort_ << "|"
        << planet.atmosphereDetail_ << "|"
        << planet.distanceFromSunMKm_ << "|"
        << planet.orbitalPeriodDays_ << "|"
        << planet.rotationPeriodHours_ << "|"
        << planet.moonCount_ << "|"
        << planet.moonsList_ << "|"
        << planet.axialTiltDeg_ << "|"
        << planet.orbitSpeed_ << "|"
        << formatHexColor(planet.visualColor_) << "|"
        << planet.texturePath_ << "|"
        << planet.facts_[0] << "|"
        << planet.facts_[1] << "|"
        << planet.facts_[2];
    return oss.str();
}

Location PlanetMapper::locationFromDelimitedLine(const std::string& line, int lineNumber) {
    auto cols = split(line, '|');
    if (cols.size() < 7) {
        throw DataParseException("Expected 7 pipe-separated columns for Location", lineNumber);
    }
    try {
        double lat = std::stod(cols[2]);
        double lon = std::stod(cols[3]);
        return Location(cols[0], cols[1], lat, lon, cols[4], cols[5], cols[6]);
    } catch (const AppException&) {
        throw;
    } catch (...) {
        throw DataParseException("Invalid lat/lon in Location record", lineNumber);
    }
}

std::string PlanetMapper::locationToDelimitedLine(const Location& loc) {
    std::ostringstream oss;
    oss << loc.getPlanetName() << "|"
        << loc.getName() << "|"
        << loc.getLatitude() << "|"
        << loc.getLongitude() << "|"
        << loc.getCategory() << "|"
        << loc.getShortDescription() << "|"
        << loc.getFacts();
    return oss.str();
}

PlanetSummaryDTO PlanetMapper::toSummaryDTO(const Planet& planet) {
    PlanetSummaryDTO dto;
    dto.index = planet.getIndex();
    dto.name = planet.getName();
    dto.tagline = planet.getTagline();
    dto.atmosphere = planet.getAtmosphereShort();

    std::ostringstream clim;
    clim << "Avg " << static_cast<int>(planet.getTemperatureC()) << " C";
    dto.climate = clim.str();

    std::ostringstream grav;
    grav << std::fixed << std::setprecision(2) << planet.getGravity() << " m/s^2";
    dto.gravity = grav.str();

    if (planet.getMoonCount() == 0) {
        dto.moons = "None";
    } else if (planet.getMoonCount() <= 2) {
        dto.moons = planet.getMoonsList();
    } else {
        dto.moons = std::to_string(planet.getMoonCount()) + " Known";
    }

    // Format radius with comma grouping
    long long rInt = static_cast<long long>(planet.getRadiusKm() + 0.5);
    std::string rStr = std::to_string(rInt);
    for (int pos = static_cast<int>(rStr.size()) - 3; pos > 0; pos -= 3) {
        rStr.insert(static_cast<std::size_t>(pos), ",");
    }
    dto.radius = rStr + " KM";

    std::ostringstream orb;
    if (planet.getOrbitalPeriodDays() >= 1000.0) {
        double years = planet.getOrbitalPeriodDays() / 365.25;
        orb << std::fixed << std::setprecision(1) << years << " Years";
    } else {
        orb << static_cast<long long>(planet.getOrbitalPeriodDays() + 0.5) << " Days";
    }
    dto.orbitalPeriod = orb.str();

    return dto;
}

// ============================================================================
// FileHandler Implementation
// ============================================================================

FileHandler::FileHandler(const std::string& dataDirectory)
    : dataDirectory_(dataDirectory) {}

std::string FileHandler::buildPath(const std::string& filename) const {
    if (dataDirectory_.empty()) return filename;
    char last = dataDirectory_.back();
    if (last == '/' || last == '\\') return dataDirectory_ + filename;
    return dataDirectory_ + "/" + filename;
}

static std::string trimLine(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

std::vector<Planet> FileHandler::loadPlanets(const std::string& filename) const {
    const std::string path = buildPath(filename);
    std::ifstream in(path);
    if (!in.is_open()) {
        throw FileIOException(path, "Unable to open planet database file");
    }

    std::vector<Planet> result;
    std::string line;
    int lineNum = 0;
    while (std::getline(in, line)) {
        ++lineNum;
        std::string trimmed = trimLine(line);
        if (trimmed.empty() || trimmed[0] == '#') continue;
        result.push_back(PlanetMapper::fromDelimitedLine(trimmed, lineNum));
    }
    return result;
}

std::vector<Location> FileHandler::loadLocations(const std::string& filename) const {
    const std::string path = buildPath(filename);
    std::ifstream in(path);
    if (!in.is_open()) {
        throw FileIOException(path, "Unable to open locations database file");
    }

    std::vector<Location> result;
    std::string line;
    int lineNum = 0;
    while (std::getline(in, line)) {
        ++lineNum;
        std::string trimmed = trimLine(line);
        if (trimmed.empty() || trimmed[0] == '#') continue;
        result.push_back(PlanetMapper::locationFromDelimitedLine(trimmed, lineNum));
    }
    return result;
}

std::vector<std::string> FileHandler::loadFavourites(const std::string& filename) const {
    const std::string path = buildPath(filename);
    std::ifstream in(path);
    if (!in.is_open()) {
        throw FileIOException(path, "Unable to open favourites file");
    }

    std::vector<std::string> favs;
    std::string line;
    while (std::getline(in, line)) {
        std::string trimmed = trimLine(line);
        if (!trimmed.empty() && trimmed[0] != '#') {
            favs.push_back(trimmed);
        }
    }
    return favs;
}

AppSettings FileHandler::loadSettings(const std::string& filename) const {
    const std::string path = buildPath(filename);
    std::ifstream in(path);
    if (!in.is_open()) {
        throw FileIOException(path, "Unable to open settings file");
    }

    AppSettings settings;
    std::string line;
    while (std::getline(in, line)) {
        std::string trimmed = trimLine(line);
        if (trimmed.empty() || trimmed[0] == '#') continue;
        auto eq = trimmed.find('=');
        if (eq == std::string::npos) continue;
        std::string key = trimLine(trimmed.substr(0, eq));
        std::string val = trimLine(trimmed.substr(eq + 1));

        try {
            if (key == "starfield") settings.starfieldEnabled = (val == "1" || val == "true");
            else if (key == "autoRotate") settings.autoRotateEnabled = (val == "1" || val == "true");
            else if (key == "rotationSpeed") settings.defaultRotationSpeed = std::clamp(std::stof(val), 0.0f, 2.0f);
            else if (key == "earthClouds") settings.earthCloudsEnabled = (val == "1" || val == "true");
            else if (key == "showLabels") settings.showLabels = (val == "1" || val == "true");
            else if (key == "showOrbits") settings.showOrbits = (val == "1" || val == "true");
        } catch (...) {
            // Skip malformed individual setting values gracefully
        }
    }
    return settings;
}

void FileHandler::save(const std::vector<std::string>& favourites, const std::string& filename) const {
    const std::string path = buildPath(filename);
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        throw FileIOException(path, "Unable to write favourites file");
    }
    for (const auto& fav : favourites) {
        out << fav << '\n';
    }
}

void FileHandler::save(const AppSettings& settings, const std::string& filename) const {
    const std::string path = buildPath(filename);
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        throw FileIOException(path, "Unable to write settings file");
    }
    out << "starfield=" << (settings.starfieldEnabled ? 1 : 0) << '\n';
    out << "autoRotate=" << (settings.autoRotateEnabled ? 1 : 0) << '\n';
    out << "rotationSpeed=" << std::fixed << std::setprecision(2) << settings.defaultRotationSpeed << '\n';
    out << "earthClouds=" << (settings.earthCloudsEnabled ? 1 : 0) << '\n';
    out << "showLabels=" << (settings.showLabels ? 1 : 0) << '\n';
    out << "showOrbits=" << (settings.showOrbits ? 1 : 0) << '\n';
}

void FileHandler::save(const std::vector<Planet>& planets, const std::string& filename) const {
    const std::string path = buildPath(filename);
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        throw FileIOException(path, "Unable to export planets file");
    }
    for (const auto& planet : planets) {
        out << planet << '\n';
    }
}

} // namespace mars
