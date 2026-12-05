#pragma once

#include "Location.h"
#include "Planet.h"
#include "raylib.h"
#include <string>
#include <vector>

namespace mars {

// Interactive Google Earth-inspired 3D planetary globe explorer.
// Supports smooth mouse drag rotation, scroll zoom, smooth camera interpolation,
// lat/lon surface marker projection, Earth cloud/day-night modes, and Saturn/Uranus rings.
class PlanetExplorer {
public:
    PlanetExplorer();
    ~PlanetExplorer();

    void initializeGeometry();
    void shutdownGeometry();

    // Switch explorer target planet (smooth transition)
    void setPlanet(Planet* planet, bool autoRotateDefault = true, float defaultSpeed = 0.35f);
    Planet* getPlanet() const noexcept { return currentPlanet_; }

    // Overloaded focus methods (compile-time polymorphism)
    void focusOn(const Location& location);
    void focusOn(float yawDeg, float pitchDeg, float distance = 2.45f);
    void resetCamera();

    void update(float deltaTime, Rectangle viewport);
    void render3DGlobe(Rectangle viewport);
    void drawMarkerOverlay(Rectangle viewport, const std::string& searchFilter);

    // Location state
    int getSelectedLocationIndex() const noexcept { return selectedLocationIndex_; }
    void selectLocation(int index, bool focusCamera = true);
    void clearLocationSelection() noexcept { selectedLocationIndex_ = -1; }
    const Location* getSelectedLocation() const;

    // Explorer controls
    void zoomIn();
    void zoomOut();
    bool isAutoRotating() const noexcept { return autoRotate_; }
    void setAutoRotating(bool rotate) noexcept { autoRotate_ = rotate; }
    void toggleAutoRotate() noexcept { autoRotate_ = !autoRotate_; }

    float getAutoRotateSpeed() const noexcept { return autoRotateSpeed_; }
    void setAutoRotateSpeed(float speed) noexcept { autoRotateSpeed_ = speed; }

    bool getShowMarkers() const noexcept { return showMarkers_; }
    void setShowMarkers(bool show) noexcept { showMarkers_ = show; }
    void toggleMarkers() noexcept { showMarkers_ = !showMarkers_; }

    bool getShowClouds() const noexcept { return showClouds_; }
    void setShowClouds(bool show) noexcept { showClouds_ = show; }
    void toggleClouds() noexcept { showClouds_ = !showClouds_; }

    bool getDayNightLighting() const noexcept { return dayNightLighting_; }
    void setDayNightLighting(bool enabled) noexcept { dayNightLighting_ = enabled; }
    void toggleDayNightLighting() noexcept { dayNightLighting_ = !dayNightLighting_; }

    float getCameraDistance() const noexcept { return currentDistance_; }

private:
    Planet* currentPlanet_{nullptr}; // Non-owning association

    // Custom equirectangular sphere & ring meshes
    Mesh sphereMesh_{};
    Model sphereModel_{};
    Mesh cloudMesh_{};
    Model cloudModel_{};
    Mesh ringMesh_{};
    Model ringModel_{};
    bool geometryReady_{false};

    // Extra textures for Earth clouds & planetary rings
    Texture2D earthCloudsTex_{};
    bool earthCloudsLoaded_{false};
    Texture2D saturnRingTex_{};
    bool saturnRingLoaded_{false};
    Texture2D uranusRingTex_{};
    bool uranusRingLoaded_{false};

    // Smooth camera orbit state (in planet-local spherical coordinates)
    float currentYawDeg_{0.0f};
    float targetYawDeg_{0.0f};
    float currentPitchDeg_{14.0f};
    float targetPitchDeg_{14.0f};
    float currentDistance_{3.2f};
    float targetDistance_{3.2f};
    float yawVelocity_{0.0f};
    float pitchVelocity_{0.0f};

    bool autoRotate_{true};
    float autoRotateSpeed_{0.35f};
    float cloudRotationDeg_{0.0f};
    bool showMarkers_{true};
    bool showClouds_{true};
    bool dayNightLighting_{true};
    bool isDragging_{false};
    Vector2 lastMousePos_{0.0f, 0.0f};

    int selectedLocationIndex_{-1};
    int hoveredLocationIndex_{-1};
    double lastClickTime_{-1.0};
    int lastClickedMarker_{-1};
    float transitionAlpha_{1.0f};

    Camera3D buildRaylibCamera() const;
    Mesh createEquirectangularSphereMesh(float radius, int rings, int slices);
    Mesh createPlanetaryRingMesh(float innerRadius, float outerRadius, int segments);
    bool isMarkerVisible(const Vector3& worldPos, const Camera3D& cam, float& outDot) const;
};

} // namespace mars
