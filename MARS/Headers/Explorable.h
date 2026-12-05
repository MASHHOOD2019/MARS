#pragma once

#include <cstddef>
#include <string>

namespace mars {

class Location;

// Pure abstract interface for celestial bodies that host surface discovery locations
class Explorable {
public:
    virtual ~Explorable() = default;

    virtual std::size_t getLocationCount() const = 0;
    virtual const Location* findLocationByName(const std::string& name) const = 0;
    virtual void addLocation(const Location& location) = 0;
};

} // namespace mars
