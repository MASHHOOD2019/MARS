# Planet data sources and definitions

These NASA pages are the intended primary reference material for the rounded facts displayed by the application:

- NASA Solar System exploration — planets: https://science.nasa.gov/solar-system/planets/
- NASA Solar System facts: https://science.nasa.gov/solar-system/solar-system-facts/
- NASA planet sizes and locations: https://science.nasa.gov/solar-system/planet-sizes-and-locations-in-our-solar-system/
- NASA NSSDC Planetary Fact Sheet: https://nssdc.gsfc.nasa.gov/planetary/factsheet/
- Individual overviews: https://science.nasa.gov/mercury/ , https://science.nasa.gov/venus/ , https://science.nasa.gov/earth/ , https://science.nasa.gov/mars/ , https://science.nasa.gov/jupiter/ , https://science.nasa.gov/saturn/ , https://science.nasa.gov/uranus/ , https://science.nasa.gov/neptune/

## Field conventions

- **Diameter:** rounded equatorial diameter, kilometres in the local model.
- **Distance:** mean distance from the Sun, expressed in astronomical units (AU); imperial display converts the same AU value to miles.
- **Day length:** sidereal rotation period in hours. Venus and Uranus are retrograde in the source dataset; the UI displays the magnitude in hours rather than a negative duration.
- **Orbital period:** rounded Earth days.
- **Gravity:** surface gravity in metres per second squared; imperial display converts to feet per second squared.
- **Average temperature:** approximate Celsius value; imperial display applies the Celsius-to-Fahrenheit formula.
- **Known moons:** counts retained from the starter project's `Data/planets.txt` snapshot (Jupiter 95, Saturn 146, Uranus 28, Neptune 16, Earth 1, Mars 2; Mercury and Venus 0). These counts are date-sensitive, are not live, and should be updated from an authoritative current source before being used as a current census.

The UI data is in `Source/PlanetData.cpp`; original records remain in `Data/planets.txt`. The planet intros and explorer descriptions are short educational summaries, not quotations. The supplied original data was reorganized and rounded for this native UI; the current values were **not live-verified against the linked pages during this implementation**. Treat this file as traceability guidance and verify individual values against the NASA pages before a formal science presentation.
