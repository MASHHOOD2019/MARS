#pragma once

#include "CelestialBody.h"
#include <string>

namespace mars {

// Represents the Sun at the center of the Solar System.
// Inherits RotatableBody (and virtually CelestialBody).
class Star : public RotatableBody {
public:
    Star();
    Star(const std::string& name,
         double radiusKm,
         double massEarth,
         double surfaceTempK,
         const std::string& texturePath);
    ~Star() override;

    void update(float deltaTime) override;
    void draw() const override;
    std::string displayInfo() const override;
    std::string getCategory() const override { return "G-Type Main-Sequence Star"; }

    void loadTextureAsset();
    void unloadTextureAsset();

    double getSurfaceTemperatureK() const noexcept { return surfaceTempK_; }
    bool hasTexture() const noexcept { return textureLoaded_; }
    const Texture2D& getTexture() const noexcept { return sunTexture_; }
    const std::string& getTexturePath() const noexcept { return texturePath_; }

private:
    double surfaceTempK_{5778.0};
    std::string texturePath_{"Assets/Planets/sun.png"};
    Texture2D sunTexture_{};
    bool textureLoaded_{false};
};

} // namespace mars
