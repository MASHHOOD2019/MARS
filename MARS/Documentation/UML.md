# UML Class Architecture — MARS: Planet Explorer

```
                        +---------------------------+
                        |   <<abstract>>            |
                        |      CelestialBody        |
                        +---------------------------+
                        | # name_: string           |
                        | # radiusKm_: double       |
                        | # massEarth_: double      |
                        | # distanceFromSunMKm_     |
                        | # visualColor_: Color     |
                        | # totalBodiesCreated_: int| (static)
                        +---------------------------+
                        | + update(dt)*             |
                        | + draw()*                 |
                        | + displayInfo()*          |
                        | + getCategory()*          |
                        +---------------------------+
                           ^ (virtual)          ^ (virtual)
                  +--------+-----+        +-----+---------+
                  | RotatableBody|        | OrbitableBody |
                  +--------------+        +---------------+
                  | # axialTilt  |        | # orbitalDays |
                  | # rotPeriod  |        | # orbitSpeed  |
                  | # rotAngle   |        | # orbitAngle  |
                  +--------------+        +---------------+
                     ^        ^              ^
                     |        |              |
           +---------+--+   +-+--------------+--+      +-----------------+
           |    Star    |   |      Planet       |----->| <<interface>>   |
           +------------+   +-------------------+      |   Explorable    |
           | - tempK_   |   | - gravityMS2_     |      +-----------------+
           | - sunTex_  |   | - temperatureC_   |      | + getLocation.. |
           +------------+   | - locations_ <*>--+----->|   Location      |
                            | - favourite_      |      +-----------------+
                            +-------------------+      | - latitude_     |
                                    ^                  | - longitude_    |
                                    | (composition)    | + getSurfacePos |
                            +-------+-------+          +-----------------+
                            |  SolarSystem  |
                            +---------------+
                            | - sun_: Star  |
                            | - planets_[8] |
                            | - bodyPtrs_[9]| (polymorphic array)
                            +---------------+
                                    ^
                                    | (composition)
                            +-------+-------+
                            |  Application  |
                            +---------------+
                            | - fileHandler_|---> FileHandler ---> PlanetMapper
                            | - explorer_   |---> PlanetExplorer
                            | - uiManager_  |---> UIManager
                            +---------------+
```

## Relationships Summary

- **Virtual Inheritance (Diamond Resolution)**: `RotatableBody` and `OrbitableBody` both inherit `virtual public CelestialBody`; `Planet` inherits both without duplicating `CelestialBody` members.
- **Multiple Inheritance**: `Planet` inherits `RotatableBody`, `OrbitableBody`, and the `Explorable` interface.
- **Composition**:
  - `Application` owns `SolarSystem`, `PlanetExplorer`, `UIManager`, and `FileHandler`.
  - `SolarSystem` owns `Star` and `std::array<Planet, 8>`.
  - `Planet` owns `std::vector<Location>`.
- **Association**: `PlanetExplorer` points to the active `Planet*` owned by `SolarSystem`.
- **Friend / Mapper**: `PlanetMapper` and `FileHandler` are friends of `Planet` for clean serialization/deserialization without exposing mutable internal state publicly.
