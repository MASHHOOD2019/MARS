#include "SFMLApplication.h"

#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <iomanip>
#include <sstream>

#ifndef MARS_ASSET_DIR
#define MARS_ASSET_DIR "Assets"
#endif

namespace mars {
namespace {
constexpr sf::Color slate(47, 57, 73);
constexpr sf::Color canvas(5, 7, 11);
constexpr sf::Color accent(207, 91, 67);
constexpr sf::Color cyan(87, 207, 220);
constexpr sf::Color muted(150, 163, 180);
constexpr float pi = 3.14159265358979323846f;

sf::FloatRect rect(float x, float y, float w, float h) {
    return sf::FloatRect({x, y}, {w, h});
}

std::string upper(const std::string& source) {
    std::string result = source;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
        return static_cast<char>(std::toupper(ch));
    });
    return result;
}

std::string fixed(double number, int precision = 1) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(precision) << number;
    return stream.str();
}
} // namespace

SFMLApplication::SFMLApplication()
    : window_(sf::VideoMode({1440u, 900u}), "MARS - Planet Explorer", sf::Style::Default),
      view_(sf::FloatRect({0.0f, 0.0f}, {designWidth, designHeight})) {
    window_.setMinimumSize(sf::Vector2u{900u, 620u});
    window_.setVerticalSyncEnabled(true);
    explorerMapReady_ = explorerMap_.resize({654u, 445u});
    loadAssets();
    updateView(window_.getSize().x, window_.getSize().y);
}

void SFMLApplication::loadAssets() {
    const std::array<std::string, 6> fonts{
        "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/freefont/FreeSans.ttf", "Assets/Fonts/DejaVuSans.ttf"
    };
    for (const auto& path : fonts) {
        if (font_.openFromFile(path)) {
            fontReady_ = true;
            break;
        }
    }

    std::filesystem::path assetRoot("Assets");
    if (!std::filesystem::exists(assetRoot / "Planets" / "mars.png")) assetRoot = MARS_ASSET_DIR;
    const std::string base = assetRoot.string();
    for (const auto& planet : getPlanets()) {
        sf::Texture texture;
        if (texture.loadFromFile(base + "/Planets/" + planet.imagePath)) {
            texture.setSmooth(true);
            textures_.emplace(planet.name, std::move(texture));
        }
    }
    sf::Texture clouds;
    if (clouds.loadFromFile(base + "/Planets/earth_clouds.png")) {
        clouds.setSmooth(true);
        textures_.emplace("EARTH_CLOUDS", std::move(clouds));
    }
}

int SFMLApplication::run() {
    sf::Clock clock;
    while (window_.isOpen()) {
        const float elapsed = clock.restart().asSeconds();
        if (animationEnabled_ && !(screen_ == Screen::SolarSystem && orbitPaused_)) animationTime_ += std::min(elapsed, 0.05f);
        processEvents();
        draw();
    }
    return 0;
}

void SFMLApplication::updateView(unsigned width, unsigned height) {
    if (width == 0 || height == 0) return;
    const float windowRatio = static_cast<float>(width) / static_cast<float>(height);
    const float designRatio = designWidth / designHeight;
    sf::FloatRect viewport({0.0f, 0.0f}, {1.0f, 1.0f});
    if (windowRatio > designRatio) {
        viewport.size.x = designRatio / windowRatio;
        viewport.position.x = (1.0f - viewport.size.x) * 0.5f;
    } else {
        viewport.size.y = windowRatio / designRatio;
        viewport.position.y = (1.0f - viewport.size.y) * 0.5f;
    }
    view_.setViewport(viewport);
    window_.setView(view_);
}

void SFMLApplication::processEvents() {
    while (const auto event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) window_.close();
        if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            updateView(resized->size.x, resized->size.y);
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) {
                if (menuOpen_) menuOpen_ = false;
                else if (screen_ != Screen::Home) screen_ = Screen::Home;
                else window_.close();
            } else if (screen_ == Screen::Home && key->code == sf::Keyboard::Key::Right) {
                selectPlanet((selectedPlanet_ + 1) % getPlanets().size());
            } else if (screen_ == Screen::Home && key->code == sf::Keyboard::Key::Left) {
                selectPlanet((selectedPlanet_ + getPlanets().size() - 1) % getPlanets().size());
            } else if (screen_ == Screen::Home && key->code == sf::Keyboard::Key::Enter) {
                screen_ = Screen::Dossier;
            } else if (screen_ == Screen::Explorer && searchActive_ && key->code == sf::Keyboard::Key::Backspace && !searchText_.empty()) {
                searchText_.pop_back();
            } else if (key->code == sf::Keyboard::Key::Space && screen_ == Screen::SolarSystem) {
                orbitPaused_ = !orbitPaused_;
            }
        }
        if (const auto* typed = event->getIf<sf::Event::TextEntered>()) {
            if (screen_ == Screen::Explorer && searchActive_ && typed->unicode >= 32 && typed->unicode < 127 && searchText_.size() < 32) {
                searchText_.push_back(static_cast<char>(typed->unicode));
            }
        }
        if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
            if (screen_ == Screen::Explorer && wheel->wheel == sf::Mouse::Wheel::Vertical) {
                explorerZoom_ = std::clamp(explorerZoom_ + wheel->delta * 0.05f, 0.8f, 1.1f);
            }
        }
        if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouse->button == sf::Mouse::Button::Left) {
                handleClick(window_.mapPixelToCoords(mouse->position, view_));
            }
        }
    }
}

bool SFMLApplication::contains(sf::FloatRect area, sf::Vector2f point) const {
    return area.contains(point);
}

void SFMLApplication::selectPlanet(std::size_t index) {
    if (index >= getPlanets().size()) return;
    selectedPlanet_ = index;
    selectedLocation_ = 0;
    searchText_.clear();
    explorerZoom_ = 1.0f;
    explorerOffset_ = {0.0f, 0.0f};
}

void SFMLApplication::handleClick(sf::Vector2f p) {
    if (menuOpen_) {
        const std::array<std::pair<sf::FloatRect, Screen>, 5> entries{{
            {rect(1190, 92, 190, 45), Screen::SolarSystem}, {rect(1190, 140, 190, 45), Screen::Explorer},
            {rect(1190, 188, 190, 45), Screen::Dossier}, {rect(1190, 236, 190, 45), Screen::Compare},
            {rect(1190, 284, 190, 45), Screen::Settings}
        }};
        for (const auto& item : entries) if (contains(item.first, p)) { screen_ = item.second; menuOpen_ = false; return; }
        menuOpen_ = false;
    }
    if (contains(rect(430, 25, 95, 58), p)) { screen_ = Screen::Home; return; }
    if (contains(rect(535, 25, 100, 58), p)) { screen_ = Screen::About; return; }
    if (contains(rect(645, 25, 105, 58), p)) { screen_ = Screen::SolarSystem; return; }
    if (contains(rect(760, 25, 120, 58), p)) { screen_ = Screen::Compare; return; }
    if (contains(rect(885, 25, 105, 58), p)) { screen_ = Screen::Explorer; return; }
    if (contains(rect(1300, 28, 70, 48), p)) { menuOpen_ = true; return; }

    const auto& planets = getPlanets();
    switch (screen_) {
    case Screen::Home:
        if (contains(rect(388, 345, 54, 48), p)) { selectPlanet((selectedPlanet_ + 7) % 8); return; }
        if (contains(rect(1000, 345, 54, 48), p)) { selectPlanet((selectedPlanet_ + 1) % 8); return; }
        if (contains(rect(72, 208, 250, 315), p)) { selectPlanet((selectedPlanet_ + 7) % 8); return; }
        if (contains(rect(1118, 208, 250, 315), p)) { selectPlanet((selectedPlanet_ + 1) % 8); return; }
        if (contains(rect(622, 600, 196, 58), p)) { screen_ = Screen::Dossier; return; }
        if (contains(rect(610, 670, 220, 42), p)) { screen_ = Screen::Explorer; return; }
        break;
    case Screen::SolarSystem: {
        if (contains(rect(980, 700, 140, 48), p)) { orbitPaused_ = !orbitPaused_; return; }
        if (contains(rect(1130, 700, 70, 48), p)) { orbitSpeed_ = std::max(0.25f, orbitSpeed_ - 0.25f); return; }
        if (contains(rect(1210, 700, 70, 48), p)) { orbitSpeed_ = std::min(3.0f, orbitSpeed_ + 0.25f); return; }
        if (contains(rect(1040, 800, 230, 44), p)) { screen_ = Screen::Dossier; return; }
        const float cx = 500.0f, cy = 470.0f;
        for (std::size_t i = 0; i < planets.size(); ++i) {
            const float radius = 80.0f + static_cast<float>(i) * 47.0f;
            const float angle = animationTime_ * orbitSpeed_ * (i % 2 == 0 ? 0.35f : -0.22f) + static_cast<float>(i) * 0.8f;
            const sf::Vector2f pos(cx + std::cos(angle) * radius, cy + std::sin(angle) * radius * 0.58f);
            if (std::hypot(p.x - pos.x, p.y - pos.y) < 24.0f) { selectPlanet(i); return; }
        }
        break;
    }
    case Screen::Dossier:
        if (contains(rect(1010, 700, 180, 54), p)) { screen_ = Screen::Explorer; return; }
        if (contains(rect(1200, 700, 180, 54), p)) { compareA_ = selectedPlanet_; compareB_ = (selectedPlanet_ + 1) % 8; screen_ = Screen::Compare; return; }
        if (contains(rect(610, 655, 180, 46), p)) { selectPlanet((selectedPlanet_ + 7) % 8); return; }
        if (contains(rect(800, 655, 180, 46), p)) { selectPlanet((selectedPlanet_ + 1) % 8); return; }
        break;
    case Screen::Explorer: {
        const auto& locations = getLocations(planets[selectedPlanet_].name);
        searchActive_ = contains(rect(65, 236, 292, 45), p);
        const std::string filter = upper(searchText_);
        std::size_t row = 0;
        for (std::size_t i = 0; i < locations.size(); ++i) {
            if (!filter.empty() && upper(locations[i].name).find(filter) == std::string::npos) continue;
            sf::FloatRect rowRect = rect(65, 296 + static_cast<float>(row) * 69, 292, 58);
            if (contains(rowRect, p)) { selectedLocation_ = i; explorerOffset_ = {0.0f, 0.0f}; return; }
            ++row;
        }
        const float mapW = 586.0f * explorerZoom_, mapH = 330.0f * explorerZoom_;
        const sf::Vector2f origin(424.0f + (586.0f - mapW) * 0.5f + explorerOffset_.x, 260.0f + (330.0f - mapH) * 0.5f + explorerOffset_.y);
        if (contains(rect(390, 185, 654, 445), p)) {
            for (std::size_t i = 0; i < locations.size(); ++i) {
                const sf::Vector2f marker(origin.x + locations[i].mapX * mapW, origin.y + locations[i].mapY * mapH);
                if (std::hypot(p.x - marker.x, p.y - marker.y) < 22.0f) { selectedLocation_ = i; return; }
            }
        }
        if (contains(rect(845, 670, 52, 44), p)) explorerZoom_ = std::min(1.1f, explorerZoom_ + 0.08f);
        else if (contains(rect(902, 670, 52, 44), p)) explorerZoom_ = std::max(0.8f, explorerZoom_ - 0.08f);
        else if (contains(rect(960, 670, 64, 44), p)) { explorerZoom_ = 1.0f; explorerOffset_ = {0.0f, 0.0f}; }
        else if (contains(rect(1100, 708, 240, 55), p) && !locations.empty()) {
            explorerZoom_ = 1.1f;
            const Location& focus = locations[std::min(selectedLocation_, locations.size() - 1)];
            const float mapW = 586.0f * explorerZoom_, mapH = 330.0f * explorerZoom_;
            const float baseX = 424.0f + (586.0f - mapW) * 0.5f;
            const float baseY = 260.0f + (330.0f - mapH) * 0.5f;
            explorerOffset_ = {717.0f - baseX - focus.mapX * mapW, 407.5f - baseY - focus.mapY * mapH};
        }
        break;
    }
    case Screen::Compare:
        if (contains(rect(245, 275, 145, 44), p)) compareA_ = (compareA_ + 1) % 8;
        else if (contains(rect(925, 275, 145, 44), p)) compareB_ = (compareB_ + 1) % 8;
        else if (contains(rect(1100, 275, 145, 44), p)) compareB_ = (compareB_ + 1) % 8;
        if (compareA_ == compareB_) compareB_ = (compareA_ + 1) % 8;
        break;
    case Screen::Settings:
        if (contains(rect(500, 240, 440, 58), p)) animationEnabled_ = !animationEnabled_;
        else if (contains(rect(500, 320, 440, 58), p)) metricUnits_ = !metricUnits_;
        else if (contains(rect(500, 400, 440, 58), p)) cloudLayer_ = !cloudLayer_;
        else if (contains(rect(500, 480, 440, 58), p)) nightDisplay_ = !nightDisplay_;
        break;
    case Screen::About: break;
    }
}

void SFMLApplication::text(const std::string& value, float x, float y, unsigned size, sf::Color color, bool centered) {
    if (!fontReady_) return;
    sf::Text drawable(font_, value, size);
    drawable.setFillColor(color);
    if (centered) {
        const auto bounds = drawable.getLocalBounds();
        x -= bounds.size.x * 0.5f;
    }
    drawable.setPosition({x, y});
    window_.draw(drawable);
}

void SFMLApplication::wrappedText(const std::string& value, sf::FloatRect area, unsigned size, sf::Color color) {
    std::istringstream words(value);
    std::string word, line;
    float y = area.position.y;
    while (words >> word) {
        const std::string candidate = line.empty() ? word : line + " " + word;
        sf::Text measure(font_, candidate, size);
        if (fontReady_ && measure.getLocalBounds().size.x > area.size.x && !line.empty()) {
            text(line, area.position.x, y, size, color);
            y += static_cast<float>(size) * 1.45f;
            line = word;
            if (y + static_cast<float>(size) > area.position.y + area.size.y) return;
        } else line = candidate;
    }
    if (!line.empty() && y + static_cast<float>(size) <= area.position.y + area.size.y) text(line, area.position.x, y, size, color);
}

void SFMLApplication::panel(sf::FloatRect area, sf::Color fill) {
    sf::RectangleShape shape(area.size);
    shape.setPosition(area.position);
    shape.setFillColor(fill);
    shape.setOutlineThickness(1.0f);
    shape.setOutlineColor(sf::Color(110, 128, 150, 55));
    window_.draw(shape);
}

void SFMLApplication::button(const std::string& label, sf::FloatRect area, bool active) {
    const sf::Vector2i mousePixel = sf::Mouse::getPosition(window_);
    const auto mouse = window_.mapPixelToCoords(mousePixel, view_);
    const bool hovered = area.contains(mouse);
    sf::RectangleShape shape(area.size);
    shape.setPosition(area.position);
    shape.setFillColor(active ? sf::Color(38, 72, 83) : (hovered ? sf::Color(37, 45, 58) : sf::Color(15, 19, 27)));
    shape.setOutlineThickness(1.2f);
    shape.setOutlineColor(active ? cyan : (hovered ? accent : sf::Color(97, 108, 124)));
    window_.draw(shape);
    text(label, area.position.x + area.size.x * 0.5f, area.position.y + (area.size.y - 23.0f) * 0.5f, 15, sf::Color::White, true);
}

void SFMLApplication::planetImage(const Planet& planet, sf::FloatRect area, bool round, float angle) {
    const auto found = textures_.find(planet.name);
    const float side = std::min(area.size.x, area.size.y);
    const sf::Vector2f center(area.position.x + area.size.x * 0.5f, area.position.y + area.size.y * 0.5f);
    sf::CircleShape halo(round ? side * 0.5f + 8.0f : side * 0.48f);
    halo.setOrigin({halo.getRadius(), halo.getRadius()});
    halo.setPosition(center);
    halo.setFillColor(sf::Color(15, 20, 29, 0));
    halo.setOutlineThickness(2.0f);
    halo.setOutlineColor(planet.name == "MARS" ? sf::Color(207, 91, 67, 170) : sf::Color(94, 161, 186, 130));
    window_.draw(halo);
    if (found == textures_.end()) {
        sf::CircleShape fallback(round ? side * 0.40f : side * 0.42f);
        fallback.setOrigin({fallback.getRadius(), fallback.getRadius()});
        fallback.setPosition(center);
        fallback.setFillColor(sf::Color(74, 81, 91));
        window_.draw(fallback);
        text("IMAGE UNAVAILABLE", center.x, center.y, 13, muted, true);
        return;
    }
    const auto textureSize = found->second.getSize();
    if (round) {
        sf::CircleShape globe(side * 0.44f, 96);
        globe.setOrigin({globe.getRadius(), globe.getRadius()});
        globe.setPosition(center);
        globe.setTexture(&found->second);
        globe.setRotation(sf::degrees(angle));
        window_.draw(globe);
        if (planet.name == "SATURN") {
            sf::CircleShape ring(side * 0.52f, 96);
            ring.setOrigin({ring.getRadius(), ring.getRadius()}); ring.setPosition(center);
            ring.setScale({1.7f, 0.34f}); ring.setFillColor(sf::Color(211, 186, 145, 125));
            ring.setOutlineThickness(2.0f); ring.setOutlineColor(sf::Color(225, 208, 169, 160));
            window_.draw(ring);
            window_.draw(globe);
        }
    } else {
        sf::Sprite sprite(found->second);
        const float scale = std::min(area.size.x / static_cast<float>(textureSize.x), area.size.y / static_cast<float>(textureSize.y));
        sprite.setScale({scale, scale});
        sprite.setOrigin({static_cast<float>(textureSize.x) * 0.5f, static_cast<float>(textureSize.y) * 0.5f});
        sprite.setPosition(center);
        sprite.setRotation(sf::degrees(angle));
        window_.draw(sprite);
    }
}

std::string SFMLApplication::value(double number, int precision) const { return fixed(number, precision); }
std::string SFMLApplication::distanceValue(const Planet& planet) const {
    if (metricUnits_) return value(planet.distanceAu, 3) + " AU";
    return value(planet.distanceAu * 92955807.3, 0) + " mi";
}
std::string SFMLApplication::diameterValue(const Planet& planet) const {
    return metricUnits_ ? value(planet.diameterKm, 0) + " km" : value(planet.diameterKm * 0.621371, 0) + " mi";
}

void SFMLApplication::draw() {
    window_.clear(slate);
    // Fixed logical canvas with letterboxing preserves the layout at all window sizes.
    sf::RectangleShape space({1380.0f, 840.0f});
    space.setPosition({30.0f, 30.0f});
    space.setFillColor(canvas);
    window_.draw(space);
    for (int i = 0; i < 74; ++i) {
        const float x = 48.0f + static_cast<float>((i * 197 + 31) % 1340);
        const float y = 92.0f + static_cast<float>((i * 113 + 17) % 750);
        sf::CircleShape star((i % 11 == 0) ? 1.4f : 0.75f);
        star.setPosition({x, y}); star.setFillColor(sf::Color(181, 197, 215, static_cast<std::uint8_t>(45 + (i % 4) * 20)));
        window_.draw(star);
    }
    drawHeader();
    switch (screen_) {
    case Screen::Home: drawHome(); break;
    case Screen::SolarSystem: drawSolarSystem(); break;
    case Screen::Dossier: drawDossier(); break;
    case Screen::Explorer: drawExplorer(); break;
    case Screen::Compare: drawComparison(); break;
    case Screen::Settings: drawSettings(); break;
    case Screen::About: drawAbout(); break;
    }
    if (!fontReady_) {
        panel(rect(400, 812, 640, 38), sf::Color(52, 30, 27, 240));
        // This message becomes visible automatically when a supported fallback font exists.
        text("Font missing: install Segoe UI or DejaVu Sans to display labels.", 420, 819, 14, sf::Color(255, 215, 205));
    }
    window_.display();
}

void SFMLApplication::drawHeader() {
    text("O", 57, 43, 29, accent);
    text("PLANET", 86, 43, 13, sf::Color(234, 239, 245));
    text("EXPLORE", 86, 58, 13, sf::Color(234, 239, 245));
    const std::array<std::pair<const char*, Screen>, 5> nav{{
        {"HOME", Screen::Home}, {"ABOUT", Screen::About}, {"PLAN", Screen::SolarSystem},
        {"CONNECT", Screen::Compare}, {"PLANETS", Screen::Explorer}
    }};
    const std::array<float, 5> xs{{430, 535, 645, 760, 885}};
    for (std::size_t i = 0; i < nav.size(); ++i) {
        text(nav[i].first, xs[i], 49, 12, screen_ == nav[i].second ? cyan : sf::Color(221, 226, 233), true);
        if (screen_ == nav[i].second) {
            sf::CircleShape marker(2.4f); marker.setPosition({xs[i] - 2.4f, 72.0f}); marker.setFillColor(accent); window_.draw(marker);
        }
    }
    button("MENU  =", rect(1280, 40, 95, 38), menuOpen_);
    if (menuOpen_) {
        panel(rect(1185, 88, 195, 250), sf::Color(14, 19, 28, 245));
        const std::array<const char*, 5> labels{{"SOLAR SYSTEM", "EXPLORER", "PLANET INFO", "COMPARE", "SETTINGS"}};
        for (std::size_t i = 0; i < labels.size(); ++i) text(labels[i], 1200, 101 + static_cast<float>(i) * 48, 13, sf::Color(235, 239, 245));
    }
}

void SFMLApplication::drawHome() {
    const auto& planets = getPlanets();
    const Planet& current = planets[selectedPlanet_];
    const std::size_t prev = (selectedPlanet_ + 7) % 8, next = (selectedPlanet_ + 1) % 8;
    // Dark panels around previews give the hero artwork the visual emphasis of the supplied screenshot.
    planetImage(planets[prev], rect(35, 205, 300, 315), true);
    planetImage(planets[next], rect(1105, 205, 300, 315), true);
    text(planets[prev].name, 177, 390, 15, sf::Color::White, true);
    text(planets[next].name, 1260, 390, 15, sf::Color::White, true);

    text((selectedPlanet_ + 1 < 10 ? "0" : "") + std::to_string(selectedPlanet_ + 1) + "  -  PLANET  -  08", 720, 190, 14, muted, true);
    sf::RectangleShape lineA({76.0f, 1.0f}); lineA.setPosition({574.0f, 201.0f}); lineA.setFillColor(muted); window_.draw(lineA);
    sf::RectangleShape lineB({76.0f, 1.0f}); lineB.setPosition({790.0f, 201.0f}); lineB.setFillColor(muted); window_.draw(lineB);
    text(current.name, 720, 222, 62, sf::Color(245, 244, 242), true);
    text(current.category, 720, 291, 17, muted, true);
    button("<", rect(390, 340, 48, 44)); button(">", rect(1002, 340, 48, 44));

    const float bob = animationEnabled_ ? std::sin(animationTime_ * 0.45f) * 5.0f : 0.0f;
    const float heroSize = 470.0f;
    planetImage(current, rect(485, 300 + bob, heroSize, heroSize), true, animationEnabled_ ? animationTime_ * 4.0f : 0.0f);
    button("VIEW MORE", rect(622, 600, 196, 58));
    button("EXPLORE LOCATIONS", rect(610, 670, 220, 42));
    const std::array<std::pair<std::string, std::string>, 6> facts{{
        {"DIAMETER", diameterValue(current)}, {"FROM SUN", distanceValue(current)},
        {"DAY LENGTH", value(std::abs(current.dayHours), 1) + " h"},
        {"ORBIT", value(current.orbitalDays, 0) + " days"},
        {"GRAVITY", value(metricUnits_ ? current.gravityMs2 : current.gravityMs2 * 3.28084, 2) + (metricUnits_ ? " m/s2" : " ft/s2")},
        {"MOONS", std::to_string(current.knownMoons) + " known"}
    }};
    for (std::size_t i = 0; i < facts.size(); ++i) {
        const float x = 150.0f + static_cast<float>(i) * 225.0f;
        text(facts[i].first, x, 765, 11, muted, true);
        text(facts[i].second, x, 788, 16, sf::Color(235, 239, 245), true);
    }
}

void SFMLApplication::drawSolarSystem() {
    const auto& planets = getPlanets();
    text("SOLAR SYSTEM", 78, 112, 31, sf::Color::White);
    text("Orbital distances and planet sizes are schematic, not to scale.", 80, 153, 15, muted);
    const float cx = 500.0f, cy = 475.0f;
    sf::CircleShape sun(26.0f); sun.setOrigin({26, 26}); sun.setPosition({cx, cy}); sun.setFillColor(sf::Color(246, 175, 75)); window_.draw(sun);
    for (std::size_t i = 0; i < planets.size(); ++i) {
        const float radius = 80.0f + static_cast<float>(i) * 47.0f;
        sf::CircleShape orbit(radius, 96); orbit.setOrigin({radius, radius}); orbit.setPosition({cx, cy}); orbit.setScale({1.0f, 0.58f}); orbit.setFillColor(sf::Color(0, 0, 0, 0)); orbit.setOutlineThickness(1.0f); orbit.setOutlineColor(sf::Color(87, 101, 120, 95)); window_.draw(orbit);
        const float angle = animationTime_ * orbitSpeed_ * (i % 2 == 0 ? 0.35f : -0.22f) + static_cast<float>(i) * 0.8f;
        const sf::Vector2f pos(cx + std::cos(angle) * radius, cy + std::sin(angle) * radius * 0.58f);
        const float planetR = (i == selectedPlanet_) ? 15.0f : 10.0f;
        sf::CircleShape body(planetR, 32); body.setOrigin({planetR, planetR}); body.setPosition(pos);
        const auto found = textures_.find(planets[i].name); if (found != textures_.end()) body.setTexture(&found->second);
        body.setOutlineThickness(i == selectedPlanet_ ? 2.0f : 0.0f); body.setOutlineColor(cyan); window_.draw(body);
        text(planets[i].name, pos.x, pos.y + 17.0f, 10, i == selectedPlanet_ ? cyan : muted, true);
    }
    panel(rect(970, 205, 370, 440));
    text("SELECTED WORLD", 1000, 232, 13, muted);
    text(planets[selectedPlanet_].name, 1000, 261, 28, sf::Color::White);
    planetImage(planets[selectedPlanet_], rect(1030, 310, 245, 180), false);
    text(distanceValue(planets[selectedPlanet_]) + " mean orbit", 1000, 515, 17, sf::Color(232, 236, 243));
    wrappedText(planets[selectedPlanet_].summary, rect(1000, 548, 310, 60), 14);
    button(orbitPaused_ ? "RESUME" : "PAUSE", rect(980, 700, 140, 48), orbitPaused_);
    button("SLOWER", rect(1130, 700, 70, 48)); button("FASTER", rect(1210, 700, 70, 48));
    text("SPEED  " + value(orbitSpeed_, 2) + "x", 1100, 764, 14, muted, true);
    button("OPEN PLANET DOSSIER", rect(1040, 800, 230, 44));
}

void SFMLApplication::drawDossier() {
    const auto& p = getPlanets()[selectedPlanet_];
    text("PLANET DOSSIER", 75, 112, 31);
    text(p.category + "  /  PLANET " + std::to_string(selectedPlanet_ + 1) + " OF 8", 77, 157, 14, muted);
    panel(rect(70, 205, 500, 510));
    planetImage(p, rect(116, 245, 410, 350), false, animationEnabled_ ? animationTime_ * 2.0f : 0.0f);
    text(p.name, 115, 606, 31);
    text(p.category, 116, 650, 14, cyan);
    panel(rect(610, 205, 730, 430));
    wrappedText(p.summary, rect(650, 235, 640, 65), 19, sf::Color(226, 232, 241));
    const std::array<std::pair<std::string, std::string>, 7> facts{{
        {"DIAMETER", diameterValue(p)}, {"MEAN DISTANCE", distanceValue(p)},
        {"DAY LENGTH", value(std::abs(p.dayHours), 1) + " hours"},
        {"ORBITAL PERIOD", value(p.orbitalDays, 1) + " Earth days"},
        {"GRAVITY", value(metricUnits_ ? p.gravityMs2 : p.gravityMs2 * 3.28084, 2) + (metricUnits_ ? " m/s2" : " ft/s2")},
        {"AVERAGE TEMPERATURE", value(metricUnits_ ? p.averageTempC : p.averageTempC * 9.0 / 5.0 + 32.0, 0) + (metricUnits_ ? " C" : " F")},
        {"KNOWN MOONS", std::to_string(p.knownMoons) + " (counts can change)"}
    }};
    for (std::size_t i = 0; i < facts.size(); ++i) {
        const float y = 333.0f + static_cast<float>(i) * 40.0f;
        text(facts[i].first, 650, y, 12, muted);
        text(facts[i].second, 880, y - 2, 16, sf::Color(237, 241, 247));
    }
    button("< PREVIOUS", rect(610, 655, 180, 46));
    button("NEXT >", rect(800, 655, 180, 46));
    button("EXPLORE THIS WORLD", rect(1010, 700, 180, 54));
    button("COMPARE", rect(1200, 700, 180, 54));
    // Dossier navigation is deliberately represented by visible prev/next buttons.
    text("Day lengths show duration; Venus and Uranus rotate retrograde. Moon counts can change.", 650, 765, 13, muted);
}

void SFMLApplication::drawExplorer() {
    const auto& planet = getPlanets()[selectedPlanet_];
    const auto& locations = getLocations(planet.name);
    text("PLANET EXPLORER", 68, 108, 28);
    text(planet.name + "  /  ILLUSTRATIVE 2D EXPLORER", 70, 147, 13, muted);
    panel(rect(52, 185, 320, 610));
    text("LOCATIONS", 72, 201, 15, cyan);
    sf::RectangleShape search(rect(65, 236, 292, 45).size); search.setPosition({65, 236}); search.setFillColor(sf::Color(7, 10, 15)); search.setOutlineThickness(1); search.setOutlineColor(searchActive_ ? cyan : sf::Color(83, 97, 116)); window_.draw(search);
    text(searchText_.empty() ? "Search locations..." : searchText_, 78, 247, 14, searchText_.empty() ? muted : sf::Color::White);
    std::size_t row = 0;
    const std::string filter = upper(searchText_);
    for (std::size_t i = 0; i < locations.size(); ++i) {
        if (!filter.empty() && upper(locations[i].name).find(filter) == std::string::npos) continue;
        const float y = 296.0f + static_cast<float>(row) * 69.0f;
        panel(rect(65, y, 292, 58), i == selectedLocation_ ? sf::Color(29, 53, 63) : sf::Color(12, 16, 23));
        text(locations[i].name, 78, y + 7, 14, sf::Color::White);
        text(locations[i].category, 78, y + 31, 11, muted);
        ++row;
    }
    panel(rect(390, 185, 654, 610));
    const float mapW = 586.0f * explorerZoom_, mapH = 330.0f * explorerZoom_;
    const sf::Vector2f mapPos(34.0f + (586.0f - mapW) * 0.5f + explorerOffset_.x, 75.0f + (330.0f - mapH) * 0.5f + explorerOffset_.y);
    if (explorerMapReady_) {
        explorerMap_.clear(sf::Color(7, 10, 15));
        const auto texture = textures_.find(planet.name);
        if (texture != textures_.end()) {
            sf::Sprite image(texture->second);
            const auto sz = texture->second.getSize();
            image.setScale({mapW / static_cast<float>(sz.x), mapH / static_cast<float>(sz.y)});
            image.setPosition(mapPos);
            explorerMap_.draw(image);
        } else {
            sf::RectangleShape placeholder({mapW, mapH}); placeholder.setPosition(mapPos); placeholder.setFillColor(sf::Color(40, 46, 54)); explorerMap_.draw(placeholder);
        }
        if (planet.name == "EARTH" && cloudLayer_) {
            const auto cloudTexture = textures_.find("EARTH_CLOUDS");
            if (cloudTexture != textures_.end()) {
                sf::Sprite clouds(cloudTexture->second); const auto sz = cloudTexture->second.getSize();
                clouds.setScale({mapW / static_cast<float>(sz.x), mapH / static_cast<float>(sz.y)}); clouds.setPosition(mapPos); clouds.setColor(sf::Color(255, 255, 255, 115)); explorerMap_.draw(clouds);
            }
        }
        if (nightDisplay_) { sf::RectangleShape night({mapW, mapH}); night.setPosition(mapPos); night.setFillColor(sf::Color(2, 7, 25, 105)); explorerMap_.draw(night); }
        for (std::size_t i = 0; i < locations.size(); ++i) {
            sf::CircleShape marker(i == selectedLocation_ ? 9.0f : 6.0f);
            marker.setOrigin({marker.getRadius(), marker.getRadius()});
            marker.setPosition({mapPos.x + locations[i].mapX * mapW, mapPos.y + locations[i].mapY * mapH});
            marker.setFillColor(i == selectedLocation_ ? cyan : accent);
            marker.setOutlineThickness(2); marker.setOutlineColor(sf::Color(3, 5, 8)); explorerMap_.draw(marker);
        }
        explorerMap_.display();
        sf::Sprite mapImage(explorerMap_.getTexture());
        mapImage.setPosition({390.0f, 185.0f});
        window_.draw(mapImage);
    }
    text("MAP VIEW  -  SCHEMATIC MARKERS", 412, 201, 13, muted);
    button("+", rect(845, 670, 52, 44)); button("-", rect(902, 670, 52, 44)); button("RESET", rect(960, 670, 64, 44));
    panel(rect(1065, 185, 315, 610));
    if (!locations.empty()) {
        const std::size_t selected = std::min(selectedLocation_, locations.size() - 1);
        text(locations[selected].category, 1090, 211, 12, cyan);
        wrappedText(locations[selected].name, rect(1090, 239, 270, 70), 23, sf::Color::White);
        wrappedText(locations[selected].description, rect(1090, 330, 270, 150), 15, sf::Color(202, 211, 223));
        text("QUICK FACT", 1090, 500, 12, muted);
        wrappedText(locations[selected].facts, rect(1090, 526, 265, 98), 14);
        button("FOCUS LOCATION", rect(1100, 708, 240, 55));
    } else text("No locations are available.", 1090, 235, 15, muted);
    text("Zoom " + value(explorerZoom_, 2) + "x  |  Wheel or +/- controls", 415, 735, 13, muted);
    if (planet.name == "EARTH") text(std::string("Cloud layer: ") + (cloudLayer_ ? "ON" : "OFF") + "  /  Night: " + (nightDisplay_ ? "ON" : "OFF"), 415, 762, 12, muted);
    text("Illustrative 2D texture; points are educational references, not live map data.", 415, 780, 11, muted);
}

void SFMLApplication::drawComparison() {
    const auto& a = getPlanets()[compareA_]; const auto& b = getPlanets()[compareB_];
    text("PLANET COMPARISON", 75, 112, 30);
    text("Select two different planets. Each bar uses the same scale within its row.", 77, 154, 14, muted);
    panel(rect(70, 190, 620, 176)); panel(rect(750, 190, 620, 176));
    planetImage(a, rect(90, 207, 130, 136), true);
    planetImage(b, rect(770, 207, 130, 136), true);
    text(a.name, 245, 220, 25); text(b.name, 925, 220, 25);
    button("CHANGE A", rect(245, 275, 145, 44)); button("CHANGE B", rect(925, 275, 145, 44));
    button("NEXT B", rect(1100, 275, 145, 44));
    struct Metric { const char* label; double av; double bv; std::string au; std::string bu; };
    const std::array<Metric, 7> rows{{
        {"DIAMETER", a.diameterKm, b.diameterKm, diameterValue(a), diameterValue(b)},
        {"DISTANCE FROM SUN", a.distanceAu, b.distanceAu, distanceValue(a), distanceValue(b)},
        {"DAY LENGTH (HOURS)", std::abs(a.dayHours), std::abs(b.dayHours), value(std::abs(a.dayHours), 1) + " h", value(std::abs(b.dayHours), 1) + " h"},
        {"ORBITAL PERIOD (DAYS)", a.orbitalDays, b.orbitalDays, value(a.orbitalDays, 0) + " days", value(b.orbitalDays, 0) + " days"},
        {"GRAVITY", a.gravityMs2, b.gravityMs2, value(metricUnits_ ? a.gravityMs2 : a.gravityMs2 * 3.28084, 2) + (metricUnits_ ? " m/s2" : " ft/s2"), value(metricUnits_ ? b.gravityMs2 : b.gravityMs2 * 3.28084, 2) + (metricUnits_ ? " m/s2" : " ft/s2")},
        {"AVERAGE TEMPERATURE", a.averageTempC, b.averageTempC, value(metricUnits_ ? a.averageTempC : a.averageTempC * 9.0 / 5.0 + 32.0, 0) + (metricUnits_ ? " C" : " F"), value(metricUnits_ ? b.averageTempC : b.averageTempC * 9.0 / 5.0 + 32.0, 0) + (metricUnits_ ? " C" : " F")},
        {"KNOWN MOONS", static_cast<double>(a.knownMoons), static_cast<double>(b.knownMoons), std::to_string(a.knownMoons) + " known", std::to_string(b.knownMoons) + " known"}
    }};
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const float y = 390.0f + static_cast<float>(i) * 51.0f;
        text(rows[i].label, 720, y, 12, muted, true);
        const double maximum = std::max(std::abs(rows[i].av), std::abs(rows[i].bv));
        const float widthA = maximum == 0 ? 0.0f : static_cast<float>(std::abs(rows[i].av) / maximum * 390.0);
        const float widthB = maximum == 0 ? 0.0f : static_cast<float>(std::abs(rows[i].bv) / maximum * 390.0);
        sf::RectangleShape barA({widthA, 12}); barA.setPosition({170, y + 23}); barA.setFillColor(accent); window_.draw(barA);
        sf::RectangleShape barB({widthB, 12}); barB.setPosition({880, y + 23}); barB.setFillColor(cyan); window_.draw(barB);
        text(rows[i].au, 175, y + 37, 12, sf::Color(232, 235, 240));
        text(rows[i].bu, 885, y + 37, 12, sf::Color(232, 235, 240));
    }
    text("Venus/Uranus rotate retrograde; moon counts are snapshot values and can change.", 720, 790, 12, muted, true);
}

void SFMLApplication::drawSettings() {
    text("SETTINGS & KEYBOARD HELP", 78, 112, 30);
    text("These preferences apply to this session only; they are not saved to disk.", 80, 155, 14, muted);
    panel(rect(385, 205, 670, 480));
    button(std::string("ANIMATION  /  ") + (animationEnabled_ ? "ON" : "OFF"), rect(500, 240, 440, 58), animationEnabled_);
    button(std::string("UNITS  /  ") + (metricUnits_ ? "METRIC" : "IMPERIAL"), rect(500, 320, 440, 58), metricUnits_);
    button(std::string("EARTH CLOUD LAYER  /  ") + (cloudLayer_ ? "ON" : "OFF"), rect(500, 400, 440, 58), cloudLayer_);
    button(std::string("NIGHT DISPLAY  /  ") + (nightDisplay_ ? "ON" : "OFF"), rect(500, 480, 440, 58), nightDisplay_);
    text("KEYS", 430, 730, 13, cyan);
    text("Left / Right: change planet on Home     Enter: open dossier", 430, 758, 14, sf::Color(225, 231, 239));
    text("Space: pause solar orbits     Escape: back (or close from Home)", 430, 784, 14, sf::Color(225, 231, 239));
}

void SFMLApplication::drawAbout() {
    text("ABOUT MARS", 80, 112, 31);
    panel(rect(220, 220, 1000, 460));
    text("MARS - PLANET EXPLORER", 280, 266, 25, accent);
    wrappedText("A native C++17 desktop learning project for exploring the eight planets. The interface uses a local model and bundled planet artwork; it does not need a server or network connection at runtime.", rect(280, 320, 860, 105), 19, sf::Color(222, 229, 238));
    wrappedText("The central explorer view is an illustrative 2D image with selected educational points of interest. It is not a live satellite map or a true 3D terrain model. Scientific values are rounded reference values; moon counts can change.", rect(280, 445, 860, 105), 17, muted);
    text("OOP: controller-owned state, Planet / Location structs, enum navigation, reusable drawing functions, local collections.", 280, 585, 15, cyan);
}

} // namespace mars
