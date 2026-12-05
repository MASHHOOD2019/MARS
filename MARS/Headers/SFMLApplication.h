#pragma once

#include "PlanetData.h"

#include <SFML/Graphics.hpp>
#include <array>
#include <map>
#include <string>
#include <vector>

namespace mars {

enum class Screen { Home, SolarSystem, Explorer, Dossier, Compare, Settings, About };

// Owns the SFML window and all user-facing application state.
class SFMLApplication {
public:
    SFMLApplication();
    int run();

private:
    static constexpr float designWidth = 1440.0f;
    static constexpr float designHeight = 900.0f;
    sf::RenderWindow window_;
    sf::View view_;
    sf::RenderTexture explorerMap_;
    bool explorerMapReady_{false};
    sf::Font font_;
    bool fontReady_{false};
    std::map<std::string, sf::Texture> textures_;
    Screen screen_{Screen::Home};
    std::size_t selectedPlanet_{3};
    std::size_t compareA_{3};
    std::size_t compareB_{4};
    std::size_t selectedLocation_{0};
    bool menuOpen_{false};
    bool searchActive_{false};
    std::string searchText_;
    bool animationEnabled_{true};
    bool metricUnits_{true};
    bool cloudLayer_{true};
    bool nightDisplay_{false};
    float animationTime_{0.0f};
    float orbitSpeed_{1.0f};
    float explorerZoom_{1.0f};
    sf::Vector2f explorerOffset_{0.0f, 0.0f};
    bool orbitPaused_{false};

    void loadAssets();
    void processEvents();
    void handleClick(sf::Vector2f point);
    void draw();
    void drawHeader();
    void drawHome();
    void drawSolarSystem();
    void drawDossier();
    void drawExplorer();
    void drawComparison();
    void drawSettings();
    void drawAbout();

    void text(const std::string& value, float x, float y, unsigned size,
              sf::Color color = sf::Color::White, bool centered = false);
    void wrappedText(const std::string& value, sf::FloatRect area, unsigned size,
                     sf::Color color = sf::Color(185, 196, 211));
    void panel(sf::FloatRect area, sf::Color fill = sf::Color(13, 18, 27, 232));
    void button(const std::string& label, sf::FloatRect area, bool active = false);
    void planetImage(const Planet& planet, sf::FloatRect area, bool round = false, float angle = 0.0f);
    bool contains(sf::FloatRect area, sf::Vector2f point) const;
    void selectPlanet(std::size_t index);
    std::string value(double number, int precision = 1) const;
    std::string distanceValue(const Planet& planet) const;
    std::string diameterValue(const Planet& planet) const;
    void updateView(unsigned width, unsigned height);
};

} // namespace mars
