#include "Star.h"
#include <sstream>

namespace mars {

Star::Star()
    : CelestialBody("SUN", 696340.0, 333000.0, 0.0, Color{255, 195, 75, 255}),
      RotatableBody(7.25f, 609.12, 6.0f),
      surfaceTempK_(5778.0),
      texturePath_("Assets/Planets/sun.png") {}

Star::Star(const std::string& name,
           double radiusKm,
           double massEarth,
           double surfaceTempK,
           const std::string& texturePath)
    : CelestialBody(name, radiusKm, massEarth, 0.0, Color{255, 195, 75, 255}),
      RotatableBody(7.25f, 609.12, 6.0f),
      surfaceTempK_(surfaceTempK),
      texturePath_(texturePath) {}

Star::~Star() {
    unloadTextureAsset();
}

void Star::update(float deltaTime) {
    rotationAngle_ += rotationSpeed_ * deltaTime;
    if (rotationAngle_ >= 360.0f) {
        rotationAngle_ -= 360.0f;
    }
}

void Star::draw() const {
    // 2D fallback representation if called directly without SolarSystem viewport transform
    DrawCircle(0, 0, 32.0f, visualColor_);
}

std::string Star::displayInfo() const {
    std::ostringstream oss;
    oss << name_ << " | " << getCategory()
        << " | Radius: " << static_cast<long long>(radiusKm_) << " km"
        << " | Surface Temp: " << static_cast<int>(surfaceTempK_) << " K";
    return oss.str();
}

void Star::loadTextureAsset() {
    if (textureLoaded_) return;
    if (FileExists(texturePath_.c_str())) {
        sunTexture_ = LoadTexture(texturePath_.c_str());
        if (sunTexture_.id > 0) {
            SetTextureFilter(sunTexture_, TEXTURE_FILTER_BILINEAR);
            textureLoaded_ = true;
        }
    }
}

void Star::unloadTextureAsset() {
    if (textureLoaded_) {
        UnloadTexture(sunTexture_);
        sunTexture_ = Texture2D{};
        textureLoaded_ = false;
    }
}

} // namespace mars
