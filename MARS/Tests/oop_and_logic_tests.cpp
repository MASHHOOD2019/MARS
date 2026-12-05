#include "AppExceptions.h"
#include "CelestialBody.h"
#include "FileHandler.h"
#include "Location.h"
#include "Planet.h"
#include "PlanetMapper.h"
#include "SolarSystem.h"
#include "Star.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>

using namespace mars;

static bool approxEqual(double a, double b, double eps = 1e-3) {
    return std::fabs(a - b) <= eps;
}

int main() {
    // 1. Test Diamond Problem & Virtual Inheritance: single CelestialBody subobject in Planet
    {
        Planet mars;
        CelestialBody* basePtr = &mars;
        RotatableBody* rotPtr = &mars;
        OrbitableBody* orbPtr = &mars;
        assert(static_cast<CelestialBody*>(rotPtr) == basePtr);
        assert(static_cast<CelestialBody*>(orbPtr) == basePtr);
        assert(mars.getName() == "MARS");
    }

    // 2. Test Static Counters & RAII Destructors
    {
        int before = CelestialBody::getTotalBodiesCreated();
        {
            Star sun;
            assert(CelestialBody::getTotalBodiesCreated() == before + 1);
        }
        assert(CelestialBody::getTotalBodiesCreated() == before);
    }

    // 3. Test Location Lat/Lon -> 3D Surface Position math & Overloaded setters
    {
        Location eq("EARTH", "Equator Prime", 0.0, 0.0, "Test", "Desc", "Fact");
        Vector3 p0 = eq.getSurfacePosition(1.0f);
        assert(approxEqual(p0.x, 0.0) && approxEqual(p0.y, 0.0) && approxEqual(p0.z, 1.0));

        Location northPole("EARTH", "North Pole", 90.0, 0.0, "Pole", "Desc", "Fact");
        Vector3 pN = northPole.getSurfacePosition(2.0f);
        assert(approxEqual(pN.x, 0.0) && approxEqual(pN.y, 2.0) && approxEqual(pN.z, 0.0));

        eq.setCoordinates("18.65,-133.80");
        assert(approxEqual(eq.getLatitude(), 18.65));
        assert(approxEqual(eq.getLongitude(), -133.80));
    }

    // 4. Test Custom Exception Handling on invalid inputs
    {
        bool caughtRange = false;
        try {
            Location bad("MARS", "Bad", 120.0, 0.0, "X", "Y", "Z");
        } catch (const DataParseException&) {
            caughtRange = true;
        }
        assert(caughtRange);

        bool caughtMissingFile = false;
        try {
            FileHandler fh("NonExistentDir_XYZ");
            (void)fh.loadPlanets("missing.txt");
        } catch (const FileIOException&) {
            caughtMissingFile = true;
        }
        assert(caughtMissingFile);
    }

    // 5. Test FileHandler + PlanetMapper + Serialization round-trip on real Data/ files
    {
        FileHandler fh("Data");
        auto planets = fh.loadPlanets();
        assert(planets.size() == 8);
        assert(planets[3].getName() == "MARS");
        assert(planets[2].getName() == "EARTH");

        auto locations = fh.loadLocations();
        assert(locations.size() >= 25);

        std::string line = PlanetMapper::toDelimitedLine(planets[3]);
        Planet roundTrip = PlanetMapper::fromDelimitedLine(line, 1);
        assert(roundTrip == planets[3]);
        assert(approxEqual(roundTrip.getGravity(), planets[3].getGravity()));

        PlanetSummaryDTO dto = PlanetMapper::toSummaryDTO(planets[3]);
        assert(dto.name == "MARS");
        assert(dto.radius == "3,390 KM");
    }

    // 6. Test SolarSystem polymorphic update & dynamic_cast telemetry
    {
        SolarSystem ss;
        FileHandler fh("Data");
        ss.applyLoadedPlanets(fh.loadPlanets());
        ss.attachLocations(fh.loadLocations());

        assert(ss.getSelectedPlanet().getName() == "MARS");
        assert(ss.getPlanet(2).getLocations().size() == 6); // Earth has 6 landmarks
        assert(ss.getPlanet(3).getLocations().size() == 5); // Mars has 5 landmarks

        ss.nextPlanet();
        assert(ss.getSelectedPlanet().getName() == "JUPITER");
        ss.previousPlanet();
        assert(ss.getSelectedPlanet().getName() == "MARS");

        double oldAngle = ss.getSelectedPlanet().getOrbitAngle();
        ss.update(1.0f);
        assert(ss.getSelectedPlanet().getOrbitAngle() > oldAngle);

        std::ostringstream oss;
        ss.printSystemTelemetryToStream(oss);
        std::string out = oss.str();
        assert(out.find("[STAR]") != std::string::npos);
        assert(out.find("[PLANET]") != std::string::npos);
        assert(out.find("MARS") != std::string::npos);
    }

    std::cout << "All MARS C++17 OOP, Mapper, FileHandler, and Math tests PASSED!\n";
    return 0;
}
