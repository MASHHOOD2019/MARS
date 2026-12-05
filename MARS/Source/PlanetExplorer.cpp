#include "PlanetExplorer.h"
#include "rlgl.h"
#include "raymath.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>

namespace mars {

PlanetExplorer::PlanetExplorer() = default;

PlanetExplorer::~PlanetExplorer() {
    shutdownGeometry();
}

Mesh PlanetExplorer::createEquirectangularSphereMesh(float radius, int rings, int slices) {
    Mesh mesh{};
    const int vertexCount = (rings + 1) * (slices + 1);
    const int triangleCount = rings * slices * 2;

    mesh.vertexCount = vertexCount;
    mesh.triangleCount = triangleCount;
    mesh.vertices = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vertexCount) * 3 * sizeof(float)));
    mesh.texcoords = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vertexCount) * 2 * sizeof(float)));
    mesh.normals = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vertexCount) * 3 * sizeof(float)));
    mesh.indices = static_cast<unsigned short*>(RL_MALLOC(static_cast<std::size_t>(triangleCount) * 3 * sizeof(unsigned short)));

    int vIdx = 0;
    for (int i = 0; i <= rings; ++i) {
        const float v = static_cast<float>(i) / static_cast<float>(rings);
        const float lat = (90.0f - v * 180.0f) * DEG2RAD;
        const float cosLat = std::cos(lat);
        const float sinLat = std::sin(lat);

        for (int j = 0; j <= slices; ++j) {
            const float u = static_cast<float>(j) / static_cast<float>(slices);
            const float lon = (-180.0f + u * 360.0f) * DEG2RAD;

            const float nx = cosLat * std::sin(lon);
            const float ny = sinLat;
            const float nz = cosLat * std::cos(lon);

            mesh.vertices[vIdx * 3 + 0] = radius * nx;
            mesh.vertices[vIdx * 3 + 1] = radius * ny;
            mesh.vertices[vIdx * 3 + 2] = radius * nz;

            mesh.normals[vIdx * 3 + 0] = nx;
            mesh.normals[vIdx * 3 + 1] = ny;
            mesh.normals[vIdx * 3 + 2] = nz;

            mesh.texcoords[vIdx * 2 + 0] = u;
            mesh.texcoords[vIdx * 2 + 1] = v;
            ++vIdx;
        }
    }

    int idx = 0;
    for (int i = 0; i < rings; ++i) {
        for (int j = 0; j < slices; ++j) {
            const unsigned short v00 = static_cast<unsigned short>(i * (slices + 1) + j);
            const unsigned short v10 = static_cast<unsigned short>((i + 1) * (slices + 1) + j);
            const unsigned short v01 = static_cast<unsigned short>(i * (slices + 1) + (j + 1));
            const unsigned short v11 = static_cast<unsigned short>((i + 1) * (slices + 1) + (j + 1));

            // Outward CCW winding
            mesh.indices[idx++] = v00;
            mesh.indices[idx++] = v10;
            mesh.indices[idx++] = v11;

            mesh.indices[idx++] = v00;
            mesh.indices[idx++] = v11;
            mesh.indices[idx++] = v01;
        }
    }

    UploadMesh(&mesh, false);
    return mesh;
}

Mesh PlanetExplorer::createPlanetaryRingMesh(float innerRadius, float outerRadius, int segments) {
    Mesh mesh{};
    const int vertexCount = (segments + 1) * 2;
    const int triangleCount = segments * 2;

    mesh.vertexCount = vertexCount;
    mesh.triangleCount = triangleCount;
    mesh.vertices = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vertexCount) * 3 * sizeof(float)));
    mesh.texcoords = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vertexCount) * 2 * sizeof(float)));
    mesh.normals = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vertexCount) * 3 * sizeof(float)));
    mesh.indices = static_cast<unsigned short*>(RL_MALLOC(static_cast<std::size_t>(triangleCount) * 3 * sizeof(unsigned short)));

    for (int i = 0; i <= segments; ++i) {
        const float angle = (static_cast<float>(i) / static_cast<float>(segments)) * 2.0f * PI;
        const float c = std::cos(angle);
        const float s = std::sin(angle);

        const int innerV = i * 2;
        const int outerV = i * 2 + 1;

        mesh.vertices[innerV * 3 + 0] = innerRadius * c;
        mesh.vertices[innerV * 3 + 1] = 0.0f;
        mesh.vertices[innerV * 3 + 2] = innerRadius * s;
        mesh.normals[innerV * 3 + 0] = 0.0f;
        mesh.normals[innerV * 3 + 1] = 1.0f;
        mesh.normals[innerV * 3 + 2] = 0.0f;
        mesh.texcoords[innerV * 2 + 0] = 0.0f;
        mesh.texcoords[innerV * 2 + 1] = static_cast<float>(i) / static_cast<float>(segments);

        mesh.vertices[outerV * 3 + 0] = outerRadius * c;
        mesh.vertices[outerV * 3 + 1] = 0.0f;
        mesh.vertices[outerV * 3 + 2] = outerRadius * s;
        mesh.normals[outerV * 3 + 0] = 0.0f;
        mesh.normals[outerV * 3 + 1] = 1.0f;
        mesh.normals[outerV * 3 + 2] = 0.0f;
        mesh.texcoords[outerV * 2 + 0] = 1.0f;
        mesh.texcoords[outerV * 2 + 1] = static_cast<float>(i) / static_cast<float>(segments);
    }

    int idx = 0;
    for (int i = 0; i < segments; ++i) {
        const unsigned short i0 = static_cast<unsigned short>(i * 2);
        const unsigned short o0 = static_cast<unsigned short>(i * 2 + 1);
        const unsigned short i1 = static_cast<unsigned short>((i + 1) * 2);
        const unsigned short o1 = static_cast<unsigned short>((i + 1) * 2 + 1);

        mesh.indices[idx++] = i0;
        mesh.indices[idx++] = o0;
        mesh.indices[idx++] = o1;

        mesh.indices[idx++] = i0;
        mesh.indices[idx++] = o1;
        mesh.indices[idx++] = i1;
    }

    UploadMesh(&mesh, false);
    return mesh;
}

void PlanetExplorer::initializeGeometry() {
    if (geometryReady_) return;

    sphereMesh_ = createEquirectangularSphereMesh(1.0f, 56, 72);
    sphereModel_ = LoadModelFromMesh(sphereMesh_);

    cloudMesh_ = createEquirectangularSphereMesh(1.022f, 48, 64);
    cloudModel_ = LoadModelFromMesh(cloudMesh_);

    ringMesh_ = createPlanetaryRingMesh(1.28f, 2.35f, 96);
    ringModel_ = LoadModelFromMesh(ringMesh_);

    if (FileExists("Assets/Planets/earth_clouds.png")) {
        earthCloudsTex_ = LoadTexture("Assets/Planets/earth_clouds.png");
        if (earthCloudsTex_.id > 0) {
            SetTextureFilter(earthCloudsTex_, TEXTURE_FILTER_BILINEAR);
            earthCloudsLoaded_ = true;
        }
    }
    if (FileExists("Assets/Planets/saturn_ring.png")) {
        saturnRingTex_ = LoadTexture("Assets/Planets/saturn_ring.png");
        if (saturnRingTex_.id > 0) {
            SetTextureFilter(saturnRingTex_, TEXTURE_FILTER_BILINEAR);
            saturnRingLoaded_ = true;
        }
    }
    if (FileExists("Assets/Planets/uranus_ring.png")) {
        uranusRingTex_ = LoadTexture("Assets/Planets/uranus_ring.png");
        if (uranusRingTex_.id > 0) {
            SetTextureFilter(uranusRingTex_, TEXTURE_FILTER_BILINEAR);
            uranusRingLoaded_ = true;
        }
    }

    geometryReady_ = true;
}

void PlanetExplorer::shutdownGeometry() {
    if (!geometryReady_) return;

    UnloadModel(sphereModel_);
    UnloadModel(cloudModel_);
    UnloadModel(ringModel_);

    if (earthCloudsLoaded_) { UnloadTexture(earthCloudsTex_); earthCloudsLoaded_ = false; }
    if (saturnRingLoaded_) { UnloadTexture(saturnRingTex_); saturnRingLoaded_ = false; }
    if (uranusRingLoaded_) { UnloadTexture(uranusRingTex_); uranusRingLoaded_ = false; }

    geometryReady_ = false;
}

void PlanetExplorer::setPlanet(Planet* planet, bool autoRotateDefault, float defaultSpeed) {
    currentPlanet_ = planet;
    selectedLocationIndex_ = -1;
    hoveredLocationIndex_ = -1;
    autoRotate_ = autoRotateDefault;
    autoRotateSpeed_ = defaultSpeed;
    transitionAlpha_ = 0.0f;

    // Frame Saturn wider so its full ring disk stays comfortably in view
    const float defaultDist = (planet != nullptr && planet->getName() == "SATURN") ? 3.85f : 3.05f;
    targetYawDeg_ = (planet != nullptr && planet->getName() == "MARS") ? -90.0f : 15.0f;
    targetPitchDeg_ = 16.0f;
    targetDistance_ = defaultDist;
    currentDistance_ = defaultDist + 0.55f;
}

void PlanetExplorer::focusOn(const Location& location) {
    const float lon = static_cast<float>(location.getLongitude());
    const float lat = static_cast<float>(location.getLatitude());
    focusOn(lon, std::clamp(lat, -78.0f, 78.0f), 2.15f);
}

void PlanetExplorer::focusOn(float yawDeg, float pitchDeg, float distance) {
    targetYawDeg_ = yawDeg;
    targetPitchDeg_ = std::clamp(pitchDeg, -82.0f, 82.0f);
    targetDistance_ = std::clamp(distance, 1.55f, 6.20f);
    autoRotate_ = false;
}

void PlanetExplorer::resetCamera() {
    const float defaultDist = (currentPlanet_ != nullptr && currentPlanet_->getName() == "SATURN") ? 3.85f : 3.05f;
    targetYawDeg_ = 0.0f;
    targetPitchDeg_ = 14.0f;
    targetDistance_ = defaultDist;
    yawVelocity_ = 0.0f;
    pitchVelocity_ = 0.0f;
    selectedLocationIndex_ = -1;
}

void PlanetExplorer::selectLocation(int index, bool focusCamera) {
    if (currentPlanet_ == nullptr) return;
    const auto& locs = currentPlanet_->getLocations();
    if (index < 0 || index >= static_cast<int>(locs.size())) return;

    selectedLocationIndex_ = index;
    if (focusCamera) {
        focusOn(locs[static_cast<std::size_t>(index)]);
    }
}

const Location* PlanetExplorer::getSelectedLocation() const {
    if (currentPlanet_ == nullptr || selectedLocationIndex_ < 0) return nullptr;
    const auto& locs = currentPlanet_->getLocations();
    if (selectedLocationIndex_ >= static_cast<int>(locs.size())) return nullptr;
    return &locs[static_cast<std::size_t>(selectedLocationIndex_)];
}

void PlanetExplorer::zoomIn() {
    targetDistance_ = std::clamp(targetDistance_ - 0.35f, 1.55f, 6.20f);
}

void PlanetExplorer::zoomOut() {
    targetDistance_ = std::clamp(targetDistance_ + 0.35f, 1.55f, 6.20f);
}

Camera3D PlanetExplorer::buildRaylibCamera() const {
    const float yawRad = currentYawDeg_ * DEG2RAD;
    const float pitchRad = currentPitchDeg_ * DEG2RAD;

    const float x = currentDistance_ * std::cos(pitchRad) * std::sin(yawRad);
    const float y = currentDistance_ * std::sin(pitchRad);
    const float z = currentDistance_ * std::cos(pitchRad) * std::cos(yawRad);

    Camera3D cam{};
    cam.position = Vector3{x, y, z};
    cam.target = Vector3{0.0f, 0.0f, 0.0f};
    cam.up = Vector3{0.0f, 1.0f, 0.0f};
    cam.fovy = 42.0f;
    cam.projection = CAMERA_PERSPECTIVE;
    return cam;
}

bool PlanetExplorer::isMarkerVisible(const Vector3& worldPos, const Camera3D& cam, float& outDot) const {
    Vector3 toCam = Vector3Normalize(Vector3Subtract(cam.position, worldPos));
    Vector3 normal = Vector3Normalize(worldPos);
    outDot = Vector3DotProduct(normal, toCam);
    return outDot > 0.08f;
}

void PlanetExplorer::update(float deltaTime, Rectangle viewport) {
    transitionAlpha_ = std::min(1.0f, transitionAlpha_ + deltaTime * 3.2f);
    cloudRotationDeg_ += deltaTime * 2.4f;
    if (cloudRotationDeg_ >= 360.0f) cloudRotationDeg_ -= 360.0f;

    const Vector2 mouse = GetMousePosition();
    const bool inViewport = CheckCollisionPointRec(mouse, viewport);

    // Keyboard shortcuts
    if (IsKeyPressed(KEY_R)) resetCamera();
    if (IsKeyPressed(KEY_SPACE)) toggleAutoRotate();
    if (IsKeyDown(KEY_EQUAL) || IsKeyDown(KEY_KP_ADD)) {
        targetDistance_ = std::clamp(targetDistance_ - 1.8f * deltaTime, 1.55f, 6.20f);
    }
    if (IsKeyDown(KEY_MINUS) || IsKeyDown(KEY_KP_SUBTRACT)) {
        targetDistance_ = std::clamp(targetDistance_ + 1.8f * deltaTime, 1.55f, 6.20f);
    }

    // Mouse wheel zoom
    if (inViewport) {
        float wheel = GetMouseWheelMove();
        if (std::fabs(wheel) > 0.01f) {
            targetDistance_ = std::clamp(targetDistance_ - wheel * 0.28f, 1.55f, 6.20f);
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            resetCamera();
        }
    }

    // Left mouse drag rotation
    if (inViewport && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        isDragging_ = true;
        lastMousePos_ = mouse;
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        isDragging_ = false;
    }
    if (isDragging_ && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 delta{mouse.x - lastMousePos_.x, mouse.y - lastMousePos_.y};
        lastMousePos_ = mouse;

        if (std::fabs(delta.x) > 0.2f || std::fabs(delta.y) > 0.2f) {
            autoRotate_ = false;
            const float sens = 0.26f;
            targetYawDeg_ -= delta.x * sens;
            targetPitchDeg_ = std::clamp(targetPitchDeg_ + delta.y * sens, -82.0f, 82.0f);
            yawVelocity_ = -delta.x * sens * 14.0f;
            pitchVelocity_ = delta.y * sens * 14.0f;
        }
    } else {
        // Gentle inertia when released
        targetYawDeg_ += yawVelocity_ * deltaTime;
        targetPitchDeg_ = std::clamp(targetPitchDeg_ + pitchVelocity_ * deltaTime, -82.0f, 82.0f);
        const float damp = std::exp(-7.5f * deltaTime);
        yawVelocity_ *= damp;
        pitchVelocity_ *= damp;

        if (autoRotate_) {
            targetYawDeg_ += autoRotateSpeed_ * 22.0f * deltaTime;
        }
    }

    // Frame-rate independent smooth exponential interpolation
    const float smooth = 1.0f - std::exp(-11.0f * deltaTime);
    currentYawDeg_ += (targetYawDeg_ - currentYawDeg_) * smooth;
    currentPitchDeg_ += (targetPitchDeg_ - currentPitchDeg_) * smooth;
    currentDistance_ += (targetDistance_ - currentDistance_) * smooth;
}

void PlanetExplorer::render3DGlobe(Rectangle viewport) {
    if (!geometryReady_ || currentPlanet_ == nullptr) return;

    const Camera3D cam = buildRaylibCamera();

    // Assign active planet texture to sphere model
    if (currentPlanet_->hasTexture()) {
        sphereModel_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = currentPlanet_->getTexture();
        sphereModel_.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = WHITE;
    } else {
        sphereModel_.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = currentPlanet_->getVisualColor();
    }

    // Subtle atmospheric halo behind globe
    const Vector2 center2D = GetWorldToScreen(Vector3{0, 0, 0}, cam);
    const Vector2 edge2D = GetWorldToScreen(Vector3{cam.position.z >= 0 ? 1.0f : -1.0f, 0, 0}, cam);
    const float approxRadius = std::max(80.0f, Vector2Distance(center2D, edge2D));
    Color atmoColor = currentPlanet_->getVisualColor();
    atmoColor.a = 68;
    DrawCircleGradient(static_cast<int>(center2D.x), static_cast<int>(center2D.y),
                       approxRadius * 1.32f, atmoColor, Color{0, 0, 0, 0});

    BeginScissorMode(static_cast<int>(viewport.x), static_cast<int>(viewport.y),
                     static_cast<int>(viewport.width), static_cast<int>(viewport.height));
    BeginMode3D(cam);

    // Draw planet sphere
    DrawModel(sphereModel_, Vector3{0, 0, 0}, 1.0f, WHITE);

    // Optional Earth cloud layer
    if (currentPlanet_->getName() == "EARTH" && showClouds_ && earthCloudsLoaded_) {
        cloudModel_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = earthCloudsTex_;
        DrawModelEx(cloudModel_, Vector3{0, 0, 0}, Vector3{0, 1, 0}, cloudRotationDeg_, Vector3{1, 1, 1}, WHITE);
    }

    // Planetary ring systems (Saturn & Uranus)
    if (currentPlanet_->getName() == "SATURN" && saturnRingLoaded_) {
        ringModel_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = saturnRingTex_;
        rlDisableBackfaceCulling();
        DrawModelEx(ringModel_, Vector3{0, 0, 0}, Vector3{0.22f, 0.0f, 1.0f}, 14.0f, Vector3{1, 1, 1}, WHITE);
        rlEnableBackfaceCulling();
    } else if (currentPlanet_->getName() == "URANUS" && uranusRingLoaded_) {
        ringModel_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = uranusRingTex_;
        rlDisableBackfaceCulling();
        DrawModelEx(ringModel_, Vector3{0, 0, 0}, Vector3{0.0f, 0.0f, 1.0f}, 82.0f, Vector3{0.88f, 0.88f, 0.88f}, WHITE);
        rlEnableBackfaceCulling();
    }

    // Draw subtle latitude/longitude graticule wireframe when zoomed in or on Earth
    if (currentPlanet_->getName() == "EARTH" && dayNightLighting_) {
        // Soft night-side shadow hemisphere indicator ring (subtle directional cue)
        DrawSphereWires(Vector3{0, 0, 0}, 1.003f, 12, 24, Color{120, 190, 240, 18});
    }

    EndMode3D();
    EndScissorMode();
}

void PlanetExplorer::drawMarkerOverlay(Rectangle viewport, const std::string& searchFilter) {
    if (!showMarkers_ || currentPlanet_ == nullptr) return;

    const Camera3D cam = buildRaylibCamera();
    const auto& locations = currentPlanet_->getLocations();
    const Vector2 mouse = GetMousePosition();
    const bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, viewport);

    std::string filterLower = searchFilter;
    std::transform(filterLower.begin(), filterLower.end(), filterLower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    hoveredLocationIndex_ = -1;

    BeginScissorMode(static_cast<int>(viewport.x), static_cast<int>(viewport.y),
                     static_cast<int>(viewport.width), static_cast<int>(viewport.height));

    for (int i = 0; i < static_cast<int>(locations.size()); ++i) {
        const Location& loc = locations[static_cast<std::size_t>(i)];

        if (!filterLower.empty()) {
            std::string nameLower = loc.getName();
            std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(),
                           [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            if (nameLower.find(filterLower) == std::string::npos) continue;
        }

        const Vector3 surfacePos = loc.getSurfacePosition(1.015f);
        float dot = 0.0f;
        if (!isMarkerVisible(surfacePos, cam, dot)) continue;

        const Vector2 screenPos = GetWorldToScreen(surfacePos, cam);
        if (!CheckCollisionPointRec(screenPos, viewport)) continue;

        const bool isSelected = (i == selectedLocationIndex_);
        const float alphaFactor = std::clamp((dot - 0.08f) / 0.35f, 0.25f, 1.0f);
        const bool isHovered = Vector2Distance(mouse, screenPos) <= 18.0f;
        if (isHovered) hoveredLocationIndex_ = i;

        const unsigned char alpha = static_cast<unsigned char>(255.0f * alphaFactor);
        Color pinOuter = isSelected ? Color{201, 74, 56, alpha}
                       : (isHovered ? Color{95, 200, 245, alpha} : Color{240, 245, 255, alpha});
        Color pinInner = isSelected ? Color{255, 210, 195, alpha} : Color{20, 28, 42, alpha};

        // Pulse ring for selected marker
        if (isSelected) {
            float pulse = 10.0f + 5.0f * std::sin(static_cast<float>(GetTime()) * 4.5f);
            DrawCircleLines(static_cast<int>(screenPos.x), static_cast<int>(screenPos.y), pulse, Color{201, 74, 56, 200});
        }

        DrawCircle(static_cast<int>(screenPos.x), static_cast<int>(screenPos.y), isSelected || isHovered ? 7.5f : 5.5f, pinOuter);
        DrawCircle(static_cast<int>(screenPos.x), static_cast<int>(screenPos.y), 2.8f, pinInner);

        // Label pill beside marker
        const int fontSize = 13;
        const int tw = MeasureText(loc.getName().c_str(), fontSize);
        const Rectangle labelBox{screenPos.x + 12.0f, screenPos.y - 11.0f, static_cast<float>(tw + 14), 22.0f};
        Color bgCol = isSelected ? Color{201, 74, 56, static_cast<unsigned char>(220 * alphaFactor)}
                                 : Color{12, 17, 26, static_cast<unsigned char>(195 * alphaFactor)};
        DrawRectangleRounded(labelBox, 0.3f, 6, bgCol);
        DrawRectangleRoundedLinesEx(labelBox, 0.3f, 6, 1.0f, Color{255, 255, 255, static_cast<unsigned char>(45 * alphaFactor)});
        DrawText(loc.getName().c_str(), static_cast<int>(labelBox.x + 7), static_cast<int>(labelBox.y + 5),
                 fontSize, Color{245, 248, 255, alpha});

        // Click & double-click handling on marker or label
        if (clicked && (isHovered || CheckCollisionPointRec(mouse, labelBox))) {
            const double now = GetTime();
            const bool isDoubleClick = (lastClickedMarker_ == i) && ((now - lastClickTime_) < 0.38);
            lastClickedMarker_ = i;
            lastClickTime_ = now;
            selectLocation(i, isDoubleClick || !isSelected);
        }
    }

    EndScissorMode();
}

} // namespace mars
