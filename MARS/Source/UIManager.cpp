#include "UIManager.h"
#include "AppExceptions.h"
#include "PlanetMapper.h"
#include "raymath.h"
#include "rlgl.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace mars {

namespace {

// Palette constants matching the cinematic astronomy design system
const Color COL_FRAME_TOP    = Color{62, 75, 94, 255};
const Color COL_FRAME_BOT    = Color{41, 51, 66, 255};
const Color COL_SPACE_BG     = Color{6, 8, 12, 255};
const Color COL_NAVY_PANEL   = Color{14, 20, 31, 232};
const Color COL_NAVY_CARD    = Color{19, 27, 41, 240};
const Color COL_RED_ACCENT   = Color{201, 74, 56, 255};
const Color COL_CYAN_ACCENT  = Color{86, 188, 238, 255};
const Color COL_TEXT_PRIMARY = Color{245, 247, 252, 255};
const Color COL_TEXT_MUTED   = Color{168, 178, 194, 255};
const Color COL_BORDER_SOFT  = Color{255, 255, 255, 34};

// Version-safe rounded rectangle outline helper (compatible with raylib 5.0 and 5.5+)
void drawRoundedOutline(Rectangle rec, float roundness, int segments, float lineThick, Color color) {
#if defined(RAYLIB_VERSION_MAJOR) && (RAYLIB_VERSION_MAJOR > 5 || (RAYLIB_VERSION_MAJOR == 5 && RAYLIB_VERSION_MINOR >= 5))
    DrawRectangleRoundedLinesEx(rec, roundness, segments, lineThick, color);
#else
    (void)lineThick;
    DrawRectangleRoundedLines(rec, roundness, segments, color);
#endif
}

void drawWrappedText(const std::string& text, Rectangle bounds, int fontSize, Color color, int lineSpacing = 4) {
    if (text.empty()) return;
    std::istringstream iss(text);
    std::string word;
    std::string currentLine;
    float y = bounds.y;
    const float lineHeight = static_cast<float>(fontSize + lineSpacing);

    while (iss >> word) {
        std::string candidate = currentLine.empty() ? word : (currentLine + " " + word);
        if (MeasureText(candidate.c_str(), fontSize) <= static_cast<int>(bounds.width)) {
            currentLine = candidate;
        } else {
            if (!currentLine.empty()) {
                DrawText(currentLine.c_str(), static_cast<int>(bounds.x), static_cast<int>(y), fontSize, color);
                y += lineHeight;
                if (y + lineHeight > bounds.y + bounds.height) return;
            }
            currentLine = word;
        }
    }
    if (!currentLine.empty() && y + fontSize <= bounds.y + bounds.height) {
        DrawText(currentLine.c_str(), static_cast<int>(bounds.x), static_cast<int>(y), fontSize, color);
    }
}

std::string formatDecimal(double value, int precision = 1) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}

} // namespace

UIManager::UIManager() {
    stars_.reserve(160);
    for (int i = 0; i < 160; ++i) {
        // Deterministic pseudo-random star coordinates
        unsigned int h1 = static_cast<unsigned int>((i * 73856093) ^ 0x9e3779b9u);
        unsigned int h2 = static_cast<unsigned int>((i * 19349663) ^ 0x85ebca6bu);
        StarParticle sp{};
        sp.x = static_cast<float>(h1 % 10000) / 10000.0f;
        sp.y = static_cast<float>(h2 % 10000) / 10000.0f;
        sp.speed = 0.002f + static_cast<float>((h1 >> 8) % 100) / 25000.0f;
        sp.size = (i % 7 == 0) ? 2.1f : 1.15f;
        sp.phase = static_cast<float>(i) * 0.61f;
        sp.brightness = 0.45f + static_cast<float>((h2 >> 10) % 55) / 100.0f;
        stars_.push_back(sp);
    }
}

UIManager::~UIManager() {
    shutdownAssets();
}

void UIManager::initializeAssets() {
    if (showcaseAssetsReady_) return;

    heroSphereRT_ = LoadRenderTexture(760, 760);
    sidePrevRT_ = LoadRenderTexture(360, 360);
    sideNextRT_ = LoadRenderTexture(360, 360);

    // Build equirectangular sphere for showcase hero rendering
    const int rings = 48;
    const int slices = 64;
    Mesh mesh{};
    const int vCount = (rings + 1) * (slices + 1);
    const int tCount = rings * slices * 2;
    mesh.vertexCount = vCount;
    mesh.triangleCount = tCount;
    mesh.vertices = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vCount) * 3 * sizeof(float)));
    mesh.texcoords = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vCount) * 2 * sizeof(float)));
    mesh.normals = static_cast<float*>(RL_MALLOC(static_cast<std::size_t>(vCount) * 3 * sizeof(float)));
    mesh.indices = static_cast<unsigned short*>(RL_MALLOC(static_cast<std::size_t>(tCount) * 3 * sizeof(unsigned short)));

    int vIdx = 0;
    for (int i = 0; i <= rings; ++i) {
        const float v = static_cast<float>(i) / static_cast<float>(rings);
        const float lat = (90.0f - v * 180.0f) * DEG2RAD;
        for (int j = 0; j <= slices; ++j) {
            const float u = static_cast<float>(j) / static_cast<float>(slices);
            const float lon = (-180.0f + u * 360.0f) * DEG2RAD;
            const float nx = std::cos(lat) * std::sin(lon);
            const float ny = std::sin(lat);
            const float nz = std::cos(lat) * std::cos(lon);
            mesh.vertices[vIdx * 3 + 0] = nx;
            mesh.vertices[vIdx * 3 + 1] = ny;
            mesh.vertices[vIdx * 3 + 2] = nz;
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
            const unsigned short a = static_cast<unsigned short>(i * (slices + 1) + j);
            const unsigned short b = static_cast<unsigned short>((i + 1) * (slices + 1) + j);
            const unsigned short c = static_cast<unsigned short>(i * (slices + 1) + (j + 1));
            const unsigned short d = static_cast<unsigned short>((i + 1) * (slices + 1) + (j + 1));
            mesh.indices[idx++] = a; mesh.indices[idx++] = b; mesh.indices[idx++] = d;
            mesh.indices[idx++] = a; mesh.indices[idx++] = d; mesh.indices[idx++] = c;
        }
    }
    UploadMesh(&mesh, false);
    showcaseSphere_ = LoadModelFromMesh(mesh);

    if (FileExists("Assets/Textures/glow_ring.png")) {
        glowTexture_ = LoadTexture("Assets/Textures/glow_ring.png");
        if (glowTexture_.id > 0) {
            SetTextureFilter(glowTexture_, TEXTURE_FILTER_BILINEAR);
            glowTextureLoaded_ = true;
        }
    }

    showcaseAssetsReady_ = true;
}

void UIManager::shutdownAssets() {
    if (!showcaseAssetsReady_) return;
    UnloadRenderTexture(heroSphereRT_);
    UnloadRenderTexture(sidePrevRT_);
    UnloadRenderTexture(sideNextRT_);
    UnloadModel(showcaseSphere_);
    if (glowTextureLoaded_) {
        UnloadTexture(glowTexture_);
        glowTextureLoaded_ = false;
    }
    showcaseAssetsReady_ = false;
}

void UIManager::requestTransitionTo(Screen nextScreen, Screen& activeScreen) {
    if (nextScreen != activeScreen) {
        activeScreen = nextScreen;
        screenFadeAlpha_ = 0.0f;
        drawerOpen_ = false;
    }
}

void UIManager::update(float deltaTime,
                       Screen& activeScreen,
                       SolarSystem& solarSystem,
                       PlanetExplorer& explorer,
                       AppSettings& settings,
                       const FileHandler& fileHandler) {
    (void)fileHandler;
    animClock_ += deltaTime;
    heroSpinDeg_ += deltaTime * 5.0f;
    if (heroSpinDeg_ >= 360.0f) heroSpinDeg_ -= 360.0f;

    screenFadeAlpha_ = std::min(1.0f, screenFadeAlpha_ + deltaTime * 4.0f);
    planetTransitionProgress_ = std::min(1.0f, planetTransitionProgress_ + deltaTime * 3.4f);

    if (settingsSavedBannerTimer_ > 0.0f) {
        settingsSavedBannerTimer_ = std::max(0.0f, settingsSavedBannerTimer_ - deltaTime);
    }

    // Drawer slide animation
    const float drawerTarget = drawerOpen_ ? 1.0f : 0.0f;
    drawerSlide_ += (drawerTarget - drawerSlide_) * (1.0f - std::exp(-12.0f * deltaTime));

    // Subtle starfield drift
    if (settings.starfieldEnabled) {
        for (auto& s : stars_) {
            s.x += s.speed * deltaTime;
            if (s.x > 1.0f) s.x -= 1.0f;
        }
    }

    // Detect planet switch on HOME for smooth fade/scale transition
    if (lastHomePlanetIndex_ != solarSystem.getSelectedIndex()) {
        prevHomePlanetIndex_ = lastHomePlanetIndex_;
        lastHomePlanetIndex_ = solarSystem.getSelectedIndex();
        planetTransitionProgress_ = 0.0f;
    }

    // Keyboard shortcuts per screen
    if (activeScreen == Screen::HOME) {
        if (IsKeyPressed(KEY_RIGHT)) solarSystem.nextPlanet();
        if (IsKeyPressed(KEY_LEFT)) solarSystem.previousPlanet();
        if (IsKeyPressed(KEY_ENTER)) {
            explorer.setPlanet(&solarSystem.getSelectedPlanet(), settings.autoRotateEnabled, settings.defaultRotationSpeed);
            explorer.setShowClouds(settings.earthCloudsEnabled);
            requestTransitionTo(Screen::PLANET_EXPLORER, activeScreen);
        }
    } else if (activeScreen == Screen::PLANET_EXPLORER) {
        if (IsKeyPressed(KEY_ESCAPE) && !searchBoxActive_) {
            requestTransitionTo(Screen::HOME, activeScreen);
        }
        // Text input when location search box is active
        if (searchBoxActive_) {
            int ch = GetCharPressed();
            while (ch > 0) {
                if (ch >= 32 && ch <= 125 && locationSearch_.size() < 24) {
                    locationSearch_.push_back(static_cast<char>(ch));
                }
                ch = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !locationSearch_.empty()) {
                locationSearch_.pop_back();
            }
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
                searchBoxActive_ = false;
            }
        }
    } else if (activeScreen != Screen::HOME && IsKeyPressed(KEY_ESCAPE)) {
        requestTransitionTo(Screen::HOME, activeScreen);
    }

    // Update active subsystem
    if (activeScreen == Screen::SOLAR_SYSTEM) {
        solarSystem.update(deltaTime);
    } else if (activeScreen == Screen::PLANET_EXPLORER) {
        const float sw = static_cast<float>(GetScreenWidth());
        const float sh = static_cast<float>(GetScreenHeight());
        explorer.update(deltaTime, Rectangle{310.0f, 84.0f, sw - 340.0f, sh - 170.0f});
    }
}

void UIManager::draw(Screen& activeScreen,
                     SolarSystem& solarSystem,
                     PlanetExplorer& explorer,
                     AppSettings& settings) {
    const float sw = static_cast<float>(GetScreenWidth());
    const float sh = static_cast<float>(GetScreenHeight());

    // Slate blue outer background matching reference presentation frame
    DrawRectangleGradientV(0, 0, static_cast<int>(sw), static_cast<int>(sh), COL_FRAME_TOP, COL_FRAME_BOT);

    const float padX = (activeScreen == Screen::HOME) ? std::max(28.0f, sw * 0.042f) : 0.0f;
    const float padY = (activeScreen == Screen::HOME) ? std::max(22.0f, sh * 0.042f) : 0.0f;
    const Rectangle canvas{padX, padY, sw - padX * 2.0f, sh - padY * 2.0f};

    if (activeScreen == Screen::HOME) {
        // Subtle drop shadow behind the centered black space viewport
        DrawRectangleRounded(Rectangle{canvas.x + 6, canvas.y + 12, canvas.width, canvas.height}, 0.015f, 8, Color{10, 14, 22, 130});
    }
    DrawRectangleRec(canvas, COL_SPACE_BG);

    if (settings.starfieldEnabled) {
        drawStarfield(canvas, 0.9f);
    }

    Screen nextScreen = activeScreen;
    switch (activeScreen) {
        case Screen::HOME:
            drawHomeScreen(canvas, solarSystem, explorer, nextScreen, settings);
            break;
        case Screen::SOLAR_SYSTEM:
            drawSolarSystemScreen(canvas, solarSystem, explorer, nextScreen, settings);
            break;
        case Screen::PLANET_EXPLORER:
            drawPlanetExplorerScreen(canvas, solarSystem, explorer, nextScreen, FileHandler("Data"));
            break;
        case Screen::PLANET_INFO:
            drawPlanetInfoScreen(canvas, solarSystem, explorer, nextScreen, FileHandler("Data"));
            break;
        case Screen::COMPARISON:
            drawComparisonScreen(canvas, solarSystem, explorer, nextScreen);
            break;
        case Screen::ABOUT:
            drawAboutScreen(canvas, nextScreen);
            break;
        case Screen::SETTINGS:
            drawSettingsScreen(canvas, settings, solarSystem, explorer, FileHandler("Data"), nextScreen);
            break;
    }

    if (drawerSlide_ > 0.02f) {
        drawNavigationDrawer(canvas, activeScreen, nextScreen, solarSystem, explorer, settings);
    }

    // Smooth fade-in overlay on screen transitions
    if (screenFadeAlpha_ < 0.99f) {
        unsigned char fadeA = static_cast<unsigned char>((1.0f - screenFadeAlpha_) * 220.0f);
        DrawRectangleRec(canvas, Color{5, 7, 11, fadeA});
    }

    if (nextScreen != activeScreen) {
        requestTransitionTo(nextScreen, activeScreen);
    }
}

bool UIManager::drawButton(Rectangle bounds,
                           const char* label,
                           Color baseColor,
                           Color hoverColor,
                           Color borderColor,
                           Color textColor,
                           int fontSize,
                           bool rounded) {
    const Vector2 mouse = GetMousePosition();
    const bool hovered = CheckCollisionPointRec(mouse, bounds);
    const bool clicked = hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    Color fill = hovered ? hoverColor : baseColor;
    if (rounded) {
        DrawRectangleRounded(bounds, 0.35f, 10, fill);
        drawRoundedOutline(bounds, 0.35f, 10, 1.5f, hovered ? Color{255, 255, 255, 210} : borderColor);
    } else {
        DrawRectangleRec(bounds, fill);
        DrawRectangleLinesEx(bounds, 1.5f, hovered ? Color{255, 255, 255, 210} : borderColor);
    }

    const int tw = MeasureText(label, fontSize);
    DrawText(label,
             static_cast<int>(bounds.x + (bounds.width - static_cast<float>(tw)) * 0.5f),
             static_cast<int>(bounds.y + (bounds.height - static_cast<float>(fontSize)) * 0.5f),
             fontSize,
             textColor);
    return clicked;
}

bool UIManager::drawCircleArrowButton(Vector2 center, float radius, bool pointRight) {
    const Vector2 mouse = GetMousePosition();
    const bool hovered = Vector2Distance(mouse, center) <= radius + 4.0f;
    const bool clicked = hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    DrawCircleV(center, radius, hovered ? Color{255, 255, 255, 34} : Color{255, 255, 255, 8});
    DrawCircleLinesV(center, radius, hovered ? WHITE : Color{220, 226, 238, 180});

    const float dir = pointRight ? 1.0f : -1.0f;
    const float sz = radius * 0.32f;
    Vector2 p1{center.x + dir * sz, center.y};
    Vector2 p2{center.x - dir * sz * 0.7f, center.y - sz * 0.85f};
    Vector2 p3{center.x - dir * sz * 0.7f, center.y + sz * 0.85f};
    if (pointRight) {
        DrawTriangle(p1, p2, p3, hovered ? WHITE : Color{230, 235, 245, 220});
    } else {
        DrawTriangle(p1, p3, p2, hovered ? WHITE : Color{230, 235, 245, 220});
    }
    return clicked;
}

void UIManager::drawStarfield(Rectangle area, float alpha) const {
    BeginScissorMode(static_cast<int>(area.x), static_cast<int>(area.y),
                     static_cast<int>(area.width), static_cast<int>(area.height));
    for (const auto& s : stars_) {
        const float px = area.x + s.x * area.width;
        const float py = area.y + s.y * area.height;
        const float twinkle = 0.65f + 0.35f * std::sin(animClock_ * 1.8f + s.phase);
        const unsigned char a = static_cast<unsigned char>(std::clamp(s.brightness * twinkle * alpha * 220.0f, 15.0f, 235.0f));
        DrawCircleV(Vector2{px, py}, s.size, Color{230, 238, 255, a});
    }
    EndScissorMode();
}

void UIManager::renderPlanetToTarget(RenderTexture2D& rt,
                                     const Planet& planet,
                                     float spinDeg,
                                     float pitchDeg,
                                     Color tint,
                                     bool rimGlow) {
    if (!showcaseAssetsReady_) return;

    if (planet.hasTexture()) {
        showcaseSphere_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = planet.getTexture();
        showcaseSphere_.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = tint;
    } else {
        showcaseSphere_.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = planet.getVisualColor();
    }

    BeginTextureMode(rt);
    ClearBackground(Color{0, 0, 0, 0});

    if (rimGlow && glowTextureLoaded_) {
        Rectangle src{0, 0, static_cast<float>(glowTexture_.width), static_cast<float>(glowTexture_.height)};
        Rectangle dst{0, 0, static_cast<float>(rt.texture.width), static_cast<float>(rt.texture.height)};
        Color gCol = planet.getVisualColor();
        gCol.a = 105;
        DrawTexturePro(glowTexture_, src, dst, Vector2{0, 0}, 0.0f, gCol);
    }

    Camera3D cam{};
    const float radPitch = pitchDeg * DEG2RAD;
    const float radSpin = spinDeg * DEG2RAD;
    const float dist = 2.65f;
    cam.position = Vector3{dist * std::cos(radPitch) * std::sin(radSpin),
                           dist * std::sin(radPitch),
                           dist * std::cos(radPitch) * std::cos(radSpin)};
    cam.target = Vector3{0, 0, 0};
    cam.up = Vector3{0, 1, 0};
    cam.fovy = 44.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    BeginMode3D(cam);
    DrawModel(showcaseSphere_, Vector3{0, 0, 0}, 1.0f, WHITE);
    EndMode3D();

    // Subtle atmospheric shadow vignette over lower half for dramatic cinematic horizon
    const float w = static_cast<float>(rt.texture.width);
    const float h = static_cast<float>(rt.texture.height);
    DrawRectangleGradientV(0, static_cast<int>(h * 0.42f), static_cast<int>(w), static_cast<int>(h * 0.58f),
                           Color{0, 0, 0, 0}, Color{4, 6, 10, 215});

    EndTextureMode();
}

void UIManager::drawTopHeader(Rectangle canvas, Screen activeScreen, Screen& nextScreen) {
    const float headerY = canvas.y + 34.0f;
    const float leftX = canvas.x + 44.0f;

    // Top-left logo: solid white circle + PLANET / EXPLORE
    const Vector2 logoCenter{leftX + 18.0f, headerY + 12.0f};
    DrawCircleV(logoCenter, 17.0f, WHITE);
    DrawText("PLANET", static_cast<int>(leftX + 46.0f), static_cast<int>(headerY - 1.0f), 13, COL_TEXT_PRIMARY);
    DrawText("EXPLORE", static_cast<int>(leftX + 46.0f), static_cast<int>(headerY + 14.0f), 13, COL_TEXT_PRIMARY);
    if (CheckCollisionPointRec(GetMousePosition(), Rectangle{leftX, headerY - 8.0f, 150.0f, 40.0f}) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        nextScreen = Screen::HOME;
    }

    // Center navigation: HOME, ABOUT, PLAN, CONNECT, PLANETS
    struct NavItem { const char* label; Screen target; };
    const NavItem items[5] = {
        {"HOME", Screen::HOME},
        {"ABOUT", Screen::ABOUT},
        {"PLAN", Screen::SOLAR_SYSTEM},
        {"CONNECT", Screen::COMPARISON},
        {"PLANETS", Screen::PLANET_EXPLORER}
    };

    const float navSpan = std::min(560.0f, canvas.width * 0.44f);
    const float startX = canvas.x + (canvas.width - navSpan) * 0.5f;
    const float step = navSpan / 4.0f;

    for (int i = 0; i < 5; ++i) {
        const float cx = startX + step * static_cast<float>(i);
        const int tw = MeasureText(items[i].label, 12);
        const Rectangle hit{cx - 42.0f, headerY - 10.0f, 84.0f, 44.0f};
        const bool hovered = CheckCollisionPointRec(GetMousePosition(), hit);
        const bool isActive = (activeScreen == items[i].target) ||
                              (activeScreen == Screen::PLANET_INFO && items[i].target == Screen::PLANET_EXPLORER);

        Color textCol = isActive ? WHITE : (hovered ? Color{230, 238, 250, 255} : COL_TEXT_MUTED);
        DrawText(items[i].label, static_cast<int>(cx - tw * 0.5f), static_cast<int>(headerY + 2.0f), 12, textCol);

        const Vector2 dotPos{cx, headerY + 24.0f};
        if (isActive) {
            DrawCircleLinesV(dotPos, 5.5f, WHITE);
            DrawCircleV(dotPos, 2.0f, WHITE);
        } else {
            DrawCircleV(dotPos, 1.8f, hovered ? WHITE : Color{180, 190, 205, 175});
        }

        if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            nextScreen = items[i].target;
        }
    }

    // Top-right staggered hamburger menu button
    const float menuX = canvas.x + canvas.width - 66.0f;
    const Rectangle menuHit{menuX - 10.0f, headerY - 6.0f, 40.0f, 36.0f};
    const bool menuHover = CheckCollisionPointRec(GetMousePosition(), menuHit);
    Color barCol = menuHover ? WHITE : Color{225, 232, 242, 235};
    DrawRectangleRounded(Rectangle{menuX, headerY + 2.0f, 22.0f, 2.5f}, 0.5f, 4, barCol);
    DrawRectangleRounded(Rectangle{menuX + 6.0f, headerY + 10.0f, 16.0f, 2.5f}, 0.5f, 4, barCol);
    DrawRectangleRounded(Rectangle{menuX, headerY + 18.0f, 22.0f, 2.5f}, 0.5f, 4, barCol);
    if (menuHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        drawerOpen_ = !drawerOpen_;
    }
}

void UIManager::drawNavigationDrawer(Rectangle canvas,
                                     Screen activeScreen,
                                     Screen& nextScreen,
                                     SolarSystem& solarSystem,
                                     PlanetExplorer& explorer,
                                     const AppSettings& settings) {
    (void)explorer;
    (void)settings;
    const float drawerW = 290.0f;
    const float x = canvas.x + canvas.width - drawerW * drawerSlide_;
    const Rectangle drawerRec{x, canvas.y, drawerW, canvas.height};

    DrawRectangleRec(drawerRec, Color{10, 14, 22, 245});
    DrawLineEx(Vector2{x, canvas.y}, Vector2{x, canvas.y + canvas.height}, 1.5f, COL_BORDER_SOFT);

    DrawText("NAVIGATION", static_cast<int>(x + 28.0f), static_cast<int>(canvas.y + 38.0f), 16, COL_TEXT_PRIMARY);
    if (drawButton(Rectangle{x + drawerW - 60.0f, canvas.y + 30.0f, 34.0f, 30.0f}, "X",
                   Color{28, 36, 50, 220}, COL_RED_ACCENT, COL_BORDER_SOFT, WHITE, 14)) {
        drawerOpen_ = false;
    }

    struct DrawerLink { const char* name; Screen screen; };
    const DrawerLink links[7] = {
        {"HOME", Screen::HOME},
        {"SOLAR SYSTEM", Screen::SOLAR_SYSTEM},
        {"PLANET EXPLORER", Screen::PLANET_EXPLORER},
        {"PLANET INFORMATION", Screen::PLANET_INFO},
        {"PLANET COMPARISON", Screen::COMPARISON},
        {"ABOUT", Screen::ABOUT},
        {"SETTINGS", Screen::SETTINGS}
    };

    float y = canvas.y + 92.0f;
    for (int i = 0; i < 7; ++i) {
        const bool isCurr = (activeScreen == links[i].screen);
        const Rectangle btn{x + 24.0f, y, drawerW - 48.0f, 42.0f};
        Color base = isCurr ? Color{201, 74, 56, 48} : Color{22, 30, 44, 200};
        Color hov = Color{40, 56, 80, 235};
        Color bdr = isCurr ? COL_RED_ACCENT : COL_BORDER_SOFT;
        if (drawButton(btn, links[i].name, base, hov, bdr, WHITE, 13)) {
            nextScreen = links[i].screen;
            drawerOpen_ = false;
        }
        y += 52.0f;
    }

    DrawText("ACTIVE WORLD", static_cast<int>(x + 28.0f), static_cast<int>(y + 24.0f), 11, COL_TEXT_MUTED);
    const Planet& sel = solarSystem.getSelectedPlanet();
    DrawText(sel.getName().c_str(), static_cast<int>(x + 28.0f), static_cast<int>(y + 42.0f), 20, WHITE);
    DrawText(sel.getTagline().c_str(), static_cast<int>(x + 28.0f), static_cast<int>(y + 68.0f), 12, COL_RED_ACCENT);
}

void UIManager::drawHomeScreen(Rectangle canvas,
                               SolarSystem& solarSystem,
                               PlanetExplorer& explorer,
                               Screen& nextScreen,
                               const AppSettings& settings) {
    drawTopHeader(canvas, Screen::HOME, nextScreen);

    const int count = solarSystem.getPlanetCount();
    const int curIdx = solarSystem.getSelectedIndex();
    const int prevIdx = (curIdx - 1 + count) % count;
    const int nextIdx = (curIdx + 1) % count;

    const Planet& current = solarSystem.getPlanet(curIdx);
    const Planet& prevPlanet = solarSystem.getPlanet(prevIdx);
    const Planet& nextPlanet = solarSystem.getPlanet(nextIdx);

    // Render rotating 3D showcase textures into RenderTargets
    renderPlanetToTarget(heroSphereRT_, current, heroSpinDeg_, 10.0f, WHITE, true);
    renderPlanetToTarget(sidePrevRT_, prevPlanet, heroSpinDeg_ * 0.7f + 40.0f, 8.0f, Color{215, 225, 240, 255}, false);
    renderPlanetToTarget(sideNextRT_, nextPlanet, heroSpinDeg_ * 0.7f - 40.0f, 8.0f, Color{215, 225, 240, 255}, false);

    const float cx = canvas.x + canvas.width * 0.5f;
    const float titleY = canvas.y + canvas.height * 0.255f;

    // Index indicator: "04  ————  PLANET  ————  04"
    std::ostringstream idxStr;
    idxStr << std::setw(2) << std::setfill('0') << current.getIndex();
    const std::string numTxt = idxStr.str();
    const int labelW = MeasureText("PLANET", 12);
    const int numW = MeasureText(numTxt.c_str(), 13);
    const float lineLen = 46.0f;
    const float indY = titleY - 34.0f;

    DrawText("PLANET", static_cast<int>(cx - labelW * 0.5f), static_cast<int>(indY - 6.0f), 12, COL_TEXT_MUTED);
    DrawLineEx(Vector2{cx - labelW * 0.5f - 14.0f - lineLen, indY}, Vector2{cx - labelW * 0.5f - 14.0f, indY}, 1.0f, Color{180, 190, 210, 120});
    DrawLineEx(Vector2{cx + labelW * 0.5f + 14.0f, indY}, Vector2{cx + labelW * 0.5f + 14.0f + lineLen, indY}, 1.0f, Color{180, 190, 210, 120});
    DrawText(numTxt.c_str(), static_cast<int>(cx - labelW * 0.5f - 26.0f - lineLen - numW), static_cast<int>(indY - 6.0f), 13, WHITE);
    DrawText(numTxt.c_str(), static_cast<int>(cx + labelW * 0.5f + 26.0f + lineLen), static_cast<int>(indY - 6.0f), 13, WHITE);

    // Big bold Planet Display Name (partially behind the upper planet rim, just like reference)
    const int heroFontSize = static_cast<int>(std::clamp(canvas.height * 0.135f, 74.0f, 136.0f));
    const int nameWidth = MeasureText(current.getName().c_str(), heroFontSize);
    const unsigned char textAlpha = static_cast<unsigned char>(std::clamp(planetTransitionProgress_ * 255.0f, 40.0f, 255.0f));
    DrawText(current.getName().c_str(),
             static_cast<int>(cx - static_cast<float>(nameWidth) * 0.5f),
             static_cast<int>(titleY - 4.0f),
             heroFontSize,
             Color{248, 250, 255, textAlpha});

    // Clip lower hero planet inside canvas
    BeginScissorMode(static_cast<int>(canvas.x), static_cast<int>(canvas.y),
                     static_cast<int>(canvas.width), static_cast<int>(canvas.height));

    // Side preview planets (partially peeking from left and right edges, clickable!)
    const float sideDiameter = std::clamp(canvas.height * 0.43f, 230.0f, 390.0f);
    const float sideY = canvas.y + canvas.height * 0.43f;
    const Rectangle prevDst{canvas.x - sideDiameter * 0.52f, sideY - sideDiameter * 0.5f, sideDiameter, sideDiameter};
    const Rectangle nextDst{canvas.x + canvas.width - sideDiameter * 0.48f, sideY - sideDiameter * 0.5f, sideDiameter, sideDiameter};

    if (showcaseAssetsReady_) {
        Rectangle rtSrc{0, 0, static_cast<float>(sidePrevRT_.texture.width), -static_cast<float>(sidePrevRT_.texture.height)};
        DrawTexturePro(sidePrevRT_.texture, rtSrc, prevDst, Vector2{0, 0}, 0.0f, Color{255, 255, 255, 230});
        DrawTexturePro(sideNextRT_.texture, rtSrc, nextDst, Vector2{0, 0}, 0.0f, Color{255, 255, 255, 230});
    }

    // Side preview names
    DrawText(prevPlanet.getName().c_str(), static_cast<int>(canvas.x + 34.0f), static_cast<int>(sideY - 8.0f), 16, Color{245, 248, 255, 230});
    const int nW = MeasureText(nextPlanet.getName().c_str(), 16);
    DrawText(nextPlanet.getName().c_str(), static_cast<int>(canvas.x + canvas.width - 34.0f - nW), static_cast<int>(sideY - 8.0f), 16, Color{245, 248, 255, 230});

    if (CheckCollisionPointRec(GetMousePosition(), Rectangle{canvas.x, sideY - sideDiameter * 0.4f, sideDiameter * 0.55f, sideDiameter * 0.8f}) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        solarSystem.previousPlanet();
    }
    if (CheckCollisionPointRec(GetMousePosition(), Rectangle{canvas.x + canvas.width - sideDiameter * 0.55f, sideY - sideDiameter * 0.4f, sideDiameter * 0.55f, sideDiameter * 0.8f}) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        solarSystem.nextPlanet();
    }

    // Main central glowing planet sphere dominating lower-center
    const float heroScale = 0.94f + 0.06f * planetTransitionProgress_;
    const float heroDiameter = std::clamp(canvas.height * 0.96f, 540.0f, 920.0f) * heroScale;
    const float heroCenterY = canvas.y + canvas.height * 0.95f;
    const Rectangle heroDst{cx - heroDiameter * 0.5f, heroCenterY - heroDiameter * 0.5f, heroDiameter, heroDiameter};

    if (showcaseAssetsReady_) {
        Rectangle heroSrc{0, 0, static_cast<float>(heroSphereRT_.texture.width), -static_cast<float>(heroSphereRT_.texture.height)};
        DrawTexturePro(heroSphereRT_.texture, heroSrc, heroDst, Vector2{0, 0}, 0.0f, Color{255, 255, 255, textAlpha});
    }

    EndScissorMode();

    // Subtitle on upper edge of central planet
    const int subW = MeasureText(current.getTagline().c_str(), 18);
    DrawText(current.getTagline().c_str(),
             static_cast<int>(cx - subW * 0.5f),
             static_cast<int>(titleY + static_cast<float>(heroFontSize) * 0.92f),
             18,
             Color{245, 247, 252, textAlpha});

    // Previous and Next circular buttons flanking the main planet title
    const float arrowOffsetX = std::max(static_cast<float>(nameWidth) * 0.5f + 70.0f, canvas.width * 0.21f);
    const float arrowY = titleY + static_cast<float>(heroFontSize) * 0.46f;
    if (drawCircleArrowButton(Vector2{cx - arrowOffsetX, arrowY}, 18.0f, false)) {
        solarSystem.previousPlanet();
    }
    if (drawCircleArrowButton(Vector2{cx + arrowOffsetX, arrowY}, 18.0f, true)) {
        solarSystem.nextPlanet();
    }

    // Subtle red-outlined VIEW MORE pill button
    const Rectangle viewMoreBtn{cx - 86.0f, canvas.y + canvas.height * 0.625f, 172.0f, 44.0f};
    if (drawButton(viewMoreBtn, "VIEW MORE",
                   Color{15, 10, 12, 130}, Color{201, 74, 56, 55},
                   COL_RED_ACCENT, Color{226, 98, 78, 255}, 13, true)) {
        explorer.setPlanet(&solarSystem.getSelectedPlanet(), settings.autoRotateEnabled, settings.defaultRotationSpeed);
        explorer.setShowClouds(settings.earthCloudsEnabled);
        nextScreen = Screen::PLANET_EXPLORER;
    }

    // Bottom 6 dynamic statistics widgets
    const PlanetSummaryDTO dto = PlanetMapper::toSummaryDTO(current);
    struct StatItem { const char* label; std::string value; };
    const StatItem stats[6] = {
        {"ATMOSPHERE", dto.atmosphere},
        {"CLIMATE", dto.climate},
        {"GRAVITY", dto.gravity},
        {"MOONS", dto.moons},
        {"RADIUS", dto.radius},
        {"ORBITAL PERIOD", dto.orbitalPeriod}
    };

    const float statsMarginX = canvas.width * 0.08f;
    const float statsWidth = canvas.width - statsMarginX * 2.0f;
    const float statColW = statsWidth / 6.0f;
    const float statsY = canvas.y + canvas.height - 86.0f;

    for (int i = 0; i < 6; ++i) {
        const float sx = canvas.x + statsMarginX + statColW * static_cast<float>(i) + 12.0f;
        DrawText(stats[i].label, static_cast<int>(sx), static_cast<int>(statsY), 12, Color{240, 244, 252, 235});
        DrawText(stats[i].value.c_str(), static_cast<int>(sx), static_cast<int>(statsY + 20.0f), 13, Color{195, 205, 222, 225});
    }
}

void UIManager::drawSolarSystemScreen(Rectangle canvas,
                                      SolarSystem& solarSystem,
                                      PlanetExplorer& explorer,
                                      Screen& nextScreen,
                                      const AppSettings& settings) {
    drawTopHeader(canvas, Screen::SOLAR_SYSTEM, nextScreen);

    const float topBarY = canvas.y + 82.0f;
    DrawText("SOLAR SYSTEM OVERVIEW", static_cast<int>(canvas.x + 44.0f), static_cast<int>(topBarY), 24, WHITE);
    DrawText("Visual Scale Model — Distances and planet sizes adjusted for readability",
             static_cast<int>(canvas.x + 44.0f), static_cast<int>(topBarY + 30.0f), 13, COL_TEXT_MUTED);

    const Rectangle orbitViewport{canvas.x + 24.0f, canvas.y + 132.0f, canvas.width - 360.0f, canvas.height - 220.0f};
    int clickedIdx = -1;
    const bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !drawerOpen_;
    solarSystem.drawOrbitView(orbitViewport, GetMousePosition(), clicked, clickedIdx);
    if (clickedIdx >= 0) {
        solarSystem.selectPlanet(clickedIdx);
    }

    // Right inspector card for selected planet
    const Planet& sel = solarSystem.getSelectedPlanet();
    const Rectangle card{canvas.x + canvas.width - 320.0f, canvas.y + 132.0f, 290.0f, canvas.height - 230.0f};
    DrawRectangleRounded(card, 0.04f, 10, COL_NAVY_PANEL);
    drawRoundedOutline(card, 0.04f, 10, 1.5f, COL_BORDER_SOFT);

    DrawCircle(static_cast<int>(card.x + 44.0f), static_cast<int>(card.y + 48.0f), 20.0f, sel.getVisualColor());
    DrawText(sel.getName().c_str(), static_cast<int>(card.x + 78.0f), static_cast<int>(card.y + 30.0f), 22, WHITE);
    DrawText(sel.getPlanetType().c_str(), static_cast<int>(card.x + 78.0f), static_cast<int>(card.y + 56.0f), 13, COL_RED_ACCENT);

    float infoY = card.y + 98.0f;
    const auto drawRow = [&](const char* k, const std::string& v) {
        DrawText(k, static_cast<int>(card.x + 22.0f), static_cast<int>(infoY), 12, COL_TEXT_MUTED);
        DrawText(v.c_str(), static_cast<int>(card.x + 150.0f), static_cast<int>(infoY), 13, WHITE);
        infoY += 28.0f;
    };
    drawRow("DISTANCE", formatDecimal(sel.getDistanceFromSunMKm(), 1) + " M km");
    drawRow("RADIUS", formatDecimal(sel.getRadiusKm(), 0) + " km");
    drawRow("GRAVITY", formatDecimal(sel.getGravity(), 2) + " m/s^2");
    drawRow("TEMPERATURE", std::to_string(static_cast<int>(sel.getTemperatureC())) + " C");
    drawRow("ORBIT PERIOD", formatDecimal(sel.getOrbitalPeriodDays(), 0) + " days");
    drawRow("MOONS", std::to_string(sel.getMoonCount()));

    drawWrappedText(sel.getFacts()[0], Rectangle{card.x + 22.0f, infoY + 10.0f, card.width - 44.0f, 80.0f}, 13, COL_TEXT_MUTED);

    if (drawButton(Rectangle{card.x + 22.0f, card.y + card.height - 110.0f, card.width - 44.0f, 42.0f},
                   "EXPLORE 3D GLOBE", Color{201, 74, 56, 210}, Color{220, 88, 68, 255}, COL_RED_ACCENT, WHITE, 13)) {
        explorer.setPlanet(&solarSystem.getSelectedPlanet(), settings.autoRotateEnabled, settings.defaultRotationSpeed);
        explorer.setShowClouds(settings.earthCloudsEnabled);
        nextScreen = Screen::PLANET_EXPLORER;
    }
    if (drawButton(Rectangle{card.x + 22.0f, card.y + card.height - 58.0f, card.width - 44.0f, 40.0f},
                   "DETAILED TELEMETRY", Color{24, 34, 50, 220}, Color{42, 60, 86, 240}, COL_BORDER_SOFT, WHITE, 13)) {
        nextScreen = Screen::PLANET_INFO;
    }

    // Bottom playback & planet quick-select strip
    const float barY = canvas.y + canvas.height - 70.0f;
    if (drawButton(Rectangle{canvas.x + 30.0f, barY, 108.0f, 38.0f},
                   solarSystem.isPaused() ? "RESUME" : "PAUSE",
                   COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
        solarSystem.togglePaused();
    }
    if (drawButton(Rectangle{canvas.x + 148.0f, barY, 120.0f, 38.0f},
                   solarSystem.getShowOrbits() ? "ORBITS: ON" : "ORBITS: OFF",
                   COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
        solarSystem.setShowOrbits(!solarSystem.getShowOrbits());
    }
    if (drawButton(Rectangle{canvas.x + 278.0f, barY, 120.0f, 38.0f},
                   solarSystem.getShowLabels() ? "LABELS: ON" : "LABELS: OFF",
                   COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
        solarSystem.setShowLabels(!solarSystem.getShowLabels());
    }

    // Orbital speed controls
    DrawText("SPEED", static_cast<int>(canvas.x + 418.0f), static_cast<int>(barY + 12.0f), 12, COL_TEXT_MUTED);
    if (drawButton(Rectangle{canvas.x + 470.0f, barY, 36.0f, 38.0f}, "-",
                   COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 16)) {
        solarSystem.setTimeScale(std::max(0.2f, solarSystem.getTimeScale() - 0.4f));
    }
    std::string speedLbl = formatDecimal(solarSystem.getTimeScale(), 1) + "x";
    DrawText(speedLbl.c_str(), static_cast<int>(canvas.x + 516.0f), static_cast<int>(barY + 12.0f), 14, WHITE);
    if (drawButton(Rectangle{canvas.x + 562.0f, barY, 36.0f, 38.0f}, "+",
                   COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 16)) {
        solarSystem.setTimeScale(std::min(5.0f, solarSystem.getTimeScale() + 0.4f));
    }

    // Quick planet buttons on bottom-right
    float px = canvas.x + 622.0f;
    const float pBtnW = std::min(92.0f, (canvas.width - 646.0f) / 8.0f - 6.0f);
    for (int i = 0; i < solarSystem.getPlanetCount(); ++i) {
        const Planet& p = solarSystem.getPlanet(i);
        const bool active = (i == solarSystem.getSelectedIndex());
        if (drawButton(Rectangle{px, barY, pBtnW, 38.0f}, p.getName().c_str(),
                       active ? Color{201, 74, 56, 175} : COL_NAVY_CARD,
                       Color{46, 62, 88, 240},
                       active ? COL_RED_ACCENT : COL_BORDER_SOFT, WHITE, 11)) {
            solarSystem.selectPlanet(i);
        }
        px += pBtnW + 6.0f;
    }
}

void UIManager::drawPlanetExplorerScreen(Rectangle canvas,
                                         SolarSystem& solarSystem,
                                         PlanetExplorer& explorer,
                                         Screen& nextScreen,
                                         const FileHandler& fileHandler) {
    if (explorer.getPlanet() == nullptr) {
        explorer.setPlanet(&solarSystem.getSelectedPlanet(), true, 0.35f);
    }

    Planet* planet = explorer.getPlanet();
    const Rectangle globeViewport{canvas.x, canvas.y + 76.0f, canvas.width, canvas.height - 76.0f};

    // 1. Render 3D Globe & Surface Markers
    explorer.render3DGlobe(globeViewport);
    explorer.drawMarkerOverlay(globeViewport, locationSearch_);

    // 2. Top Explorer Bar
    drawTopHeader(canvas, Screen::PLANET_EXPLORER, nextScreen);

    const float subBarY = canvas.y + 84.0f;
    if (drawButton(Rectangle{canvas.x + 28.0f, subBarY, 94.0f, 34.0f}, "< HOME",
                   COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
        nextScreen = Screen::HOME;
    }
    if (drawButton(Rectangle{canvas.x + 132.0f, subBarY, 34.0f, 34.0f}, "<",
                   COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 14)) {
        solarSystem.previousPlanet();
        explorer.setPlanet(&solarSystem.getSelectedPlanet(), explorer.isAutoRotating(), explorer.getAutoRotateSpeed());
        planet = explorer.getPlanet();
    }
    DrawText(planet->getName().c_str(), static_cast<int>(canvas.x + 180.0f), static_cast<int>(subBarY + 5.0f), 24, WHITE);
    if (drawButton(Rectangle{canvas.x + 190.0f + static_cast<float>(MeasureText(planet->getName().c_str(), 24)), subBarY, 34.0f, 34.0f}, ">",
                   COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 14)) {
        solarSystem.nextPlanet();
        explorer.setPlanet(&solarSystem.getSelectedPlanet(), explorer.isAutoRotating(), explorer.getAutoRotateSpeed());
        planet = explorer.getPlanet();
    }

    // Favourite button + Info + Compare
    const bool isFav = planet->isFavourite();
    if (drawButton(Rectangle{canvas.x + canvas.width - 390.0f, subBarY, 126.0f, 34.0f},
                   isFav ? "* FAVOURITE" : "+ FAVOURITE",
                   isFav ? Color{201, 74, 56, 175} : COL_NAVY_PANEL,
                   Color{201, 74, 56, 120},
                   isFav ? COL_RED_ACCENT : COL_BORDER_SOFT, WHITE, 11)) {
        planet->toggleFavourite();
        try {
            fileHandler.save(solarSystem.collectFavouriteNames());
        } catch (const AppException&) {}
    }
    if (drawButton(Rectangle{canvas.x + canvas.width - 254.0f, subBarY, 112.0f, 34.0f}, "PLANET INFO",
                   COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 11)) {
        nextScreen = Screen::PLANET_INFO;
    }
    if (drawButton(Rectangle{canvas.x + canvas.width - 132.0f, subBarY, 104.0f, 34.0f}, "COMPARE",
                   COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 11)) {
        compareIndexB_ = solarSystem.getSelectedIndex();
        nextScreen = Screen::COMPARISON;
    }

    // 3. Left Discovery Sites Panel with Search Filter
    const Rectangle leftPanel{canvas.x + 28.0f, subBarY + 50.0f, 276.0f, canvas.height - 230.0f};
    DrawRectangleRounded(leftPanel, 0.04f, 10, Color{12, 17, 27, 215});
    drawRoundedOutline(leftPanel, 0.04f, 10, 1.2f, COL_BORDER_SOFT);

    DrawText("DISCOVERY POINTS", static_cast<int>(leftPanel.x + 18.0f), static_cast<int>(leftPanel.y + 16.0f), 13, COL_TEXT_PRIMARY);
    if (planet->getName() == "EARTH") {
        DrawText("HIGH-DETAIL EARTH MODE", static_cast<int>(leftPanel.x + 18.0f), static_cast<int>(leftPanel.y + 34.0f), 11, COL_CYAN_ACCENT);
    } else {
        DrawText(planet->getTagline().c_str(), static_cast<int>(leftPanel.x + 18.0f), static_cast<int>(leftPanel.y + 34.0f), 11, COL_RED_ACCENT);
    }

    // Search input box
    const Rectangle searchRect{leftPanel.x + 16.0f, leftPanel.y + 56.0f, leftPanel.width - 32.0f, 34.0f};
    if (CheckCollisionPointRec(GetMousePosition(), searchRect) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        searchBoxActive_ = true;
    } else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !CheckCollisionPointRec(GetMousePosition(), searchRect)) {
        searchBoxActive_ = false;
    }
    DrawRectangleRounded(searchRect, 0.25f, 8, Color{22, 30, 44, 235});
    drawRoundedOutline(searchRect, 0.25f, 8, 1.2f, searchBoxActive_ ? COL_CYAN_ACCENT : COL_BORDER_SOFT);
    const std::string searchText = locationSearch_.empty()
        ? (searchBoxActive_ ? "_" : "Filter locations...")
        : (locationSearch_ + (searchBoxActive_ ? "_" : ""));
    DrawText(searchText.c_str(), static_cast<int>(searchRect.x + 10.0f), static_cast<int>(searchRect.y + 10.0f), 13,
             locationSearch_.empty() && !searchBoxActive_ ? COL_TEXT_MUTED : WHITE);

    // Filterable Location list
    std::string filterLower = locationSearch_;
    std::transform(filterLower.begin(), filterLower.end(), filterLower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    float itemY = leftPanel.y + 104.0f;
    const auto& locs = planet->getLocations();
    for (int i = 0; i < static_cast<int>(locs.size()); ++i) {
        const Location& loc = locs[static_cast<std::size_t>(i)];
        std::string nameLower = loc.getName();
        std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (!filterLower.empty() && nameLower.find(filterLower) == std::string::npos) continue;
        if (itemY + 56.0f > leftPanel.y + leftPanel.height - 12.0f) break;

        const bool isSel = (explorer.getSelectedLocationIndex() == i);
        const Rectangle itemRect{leftPanel.x + 16.0f, itemY, leftPanel.width - 32.0f, 52.0f};
        const bool hovered = CheckCollisionPointRec(GetMousePosition(), itemRect);

        DrawRectangleRounded(itemRect, 0.2f, 8, isSel ? Color{201, 74, 56, 70} : (hovered ? Color{36, 48, 68, 220} : Color{20, 28, 42, 190}));
        drawRoundedOutline(itemRect, 0.2f, 8, 1.0f, isSel ? COL_RED_ACCENT : COL_BORDER_SOFT);

        DrawText(loc.getName().c_str(), static_cast<int>(itemRect.x + 12.0f), static_cast<int>(itemRect.y + 10.0f), 13, WHITE);
        DrawText(loc.getFormattedCoordinates().c_str(), static_cast<int>(itemRect.x + 12.0f), static_cast<int>(itemRect.y + 29.0f), 11, COL_TEXT_MUTED);

        if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            explorer.selectLocation(i, true);
        }
        itemY += 60.0f;
    }

    // 4. Right Location Details Card (shown when a marker or list item is selected)
    if (const Location* selLoc = explorer.getSelectedLocation()) {
        const Rectangle infoCard{canvas.x + canvas.width - 348.0f, subBarY + 50.0f, 320.0f, 330.0f};
        DrawRectangleRounded(infoCard, 0.04f, 10, Color{12, 18, 28, 232});
        drawRoundedOutline(infoCard, 0.04f, 10, 1.5f, COL_RED_ACCENT);

        DrawText(selLoc->getCategory().c_str(), static_cast<int>(infoCard.x + 20.0f), static_cast<int>(infoCard.y + 18.0f), 11, COL_RED_ACCENT);
        DrawText(selLoc->getName().c_str(), static_cast<int>(infoCard.x + 20.0f), static_cast<int>(infoCard.y + 36.0f), 20, WHITE);
        DrawText(selLoc->getFormattedCoordinates().c_str(), static_cast<int>(infoCard.x + 20.0f), static_cast<int>(infoCard.y + 64.0f), 12, COL_CYAN_ACCENT);

        drawWrappedText(selLoc->getShortDescription(), Rectangle{infoCard.x + 20.0f, infoCard.y + 92.0f, infoCard.width - 40.0f, 75.0f}, 13, COL_TEXT_PRIMARY);
        DrawText("DISCOVERY FACT", static_cast<int>(infoCard.x + 20.0f), static_cast<int>(infoCard.y + 174.0f), 11, COL_TEXT_MUTED);
        drawWrappedText(selLoc->getFacts(), Rectangle{infoCard.x + 20.0f, infoCard.y + 192.0f, infoCard.width - 40.0f, 74.0f}, 12, COL_TEXT_MUTED);

        if (drawButton(Rectangle{infoCard.x + 20.0f, infoCard.y + 276.0f, 134.0f, 36.0f}, "FOCUS SITE",
                       Color{201, 74, 56, 200}, Color{220, 88, 68, 255}, COL_RED_ACCENT, WHITE, 12)) {
            explorer.focusOn(*selLoc);
        }
        if (drawButton(Rectangle{infoCard.x + 166.0f, infoCard.y + 276.0f, 134.0f, 36.0f}, "RETURN GLOBE",
                       COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
            explorer.clearLocationSelection();
            explorer.resetCamera();
        }
    }

    // 5. Bottom On-Screen Controls Bar
    const float ctrlY = canvas.y + canvas.height - 62.0f;
    float cx = canvas.x + 28.0f;
    if (drawButton(Rectangle{cx, ctrlY, 44.0f, 38.0f}, "+", COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 18)) explorer.zoomIn();
    cx += 52.0f;
    if (drawButton(Rectangle{cx, ctrlY, 44.0f, 38.0f}, "-", COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 18)) explorer.zoomOut();
    cx += 56.0f;
    if (drawButton(Rectangle{cx, ctrlY, 132.0f, 38.0f},
                   explorer.isAutoRotating() ? "PAUSE SPIN" : "RESUME SPIN",
                   COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
        explorer.toggleAutoRotate();
    }
    cx += 142.0f;
    if (drawButton(Rectangle{cx, ctrlY, 118.0f, 38.0f}, "RESET VIEW",
                   COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
        explorer.resetCamera();
    }
    cx += 128.0f;
    if (drawButton(Rectangle{cx, ctrlY, 132.0f, 38.0f},
                   explorer.getShowMarkers() ? "MARKERS: ON" : "MARKERS: OFF",
                   COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
        explorer.toggleMarkers();
    }
    cx += 142.0f;
    if (planet->getName() == "EARTH") {
        if (drawButton(Rectangle{cx, ctrlY, 126.0f, 38.0f},
                       explorer.getShowClouds() ? "CLOUDS: ON" : "CLOUDS: OFF",
                       COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
            explorer.toggleClouds();
        }
        cx += 136.0f;
        if (drawButton(Rectangle{cx, ctrlY, 126.0f, 38.0f},
                       explorer.getDayNightLighting() ? "GRID: ON" : "GRID: OFF",
                       COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 12)) {
            explorer.toggleDayNightLighting();
        }
    }

    DrawText("Drag: Rotate  |  Wheel: Zoom  |  Double-Click Marker: Focus  |  R: Reset  |  Space: Spin",
             static_cast<int>(canvas.x + canvas.width - 545.0f), static_cast<int>(ctrlY + 12.0f), 12, COL_TEXT_MUTED);
}

void UIManager::drawPlanetInfoScreen(Rectangle canvas,
                                     SolarSystem& solarSystem,
                                     PlanetExplorer& explorer,
                                     Screen& nextScreen,
                                     const FileHandler& fileHandler) {
    drawTopHeader(canvas, Screen::PLANET_INFO, nextScreen);
    Planet& p = solarSystem.getSelectedPlanet();

    const float topY = canvas.y + 88.0f;
    if (drawButton(Rectangle{canvas.x + 40.0f, topY, 34.0f, 34.0f}, "<", COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 14)) {
        solarSystem.previousPlanet();
    }
    DrawText(p.getName().c_str(), static_cast<int>(canvas.x + 88.0f), static_cast<int>(topY + 2.0f), 30, WHITE);
    if (drawButton(Rectangle{canvas.x + 100.0f + static_cast<float>(MeasureText(p.getName().c_str(), 30)), topY, 34.0f, 34.0f}, ">", COL_NAVY_PANEL, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 14)) {
        solarSystem.nextPlanet();
    }
    DrawText(p.getPlanetType().c_str(), static_cast<int>(canvas.x + 40.0f), static_cast<int>(topY + 40.0f), 14, COL_RED_ACCENT);

    if (drawButton(Rectangle{canvas.x + canvas.width - 390.0f, topY, 150.0f, 38.0f},
                   p.isFavourite() ? "* FAVOURITED" : "+ ADD FAVOURITE",
                   p.isFavourite() ? Color{201, 74, 56, 175} : COL_NAVY_PANEL, Color{201, 74, 56, 110}, COL_BORDER_SOFT, WHITE, 12)) {
        p.toggleFavourite();
        try { fileHandler.save(solarSystem.collectFavouriteNames()); } catch (const AppException&) {}
    }
    if (drawButton(Rectangle{canvas.x + canvas.width - 224.0f, topY, 184.0f, 38.0f},
                   "LAUNCH 3D GLOBE", Color{201, 74, 56, 210}, Color{220, 88, 68, 255}, COL_RED_ACCENT, WHITE, 12)) {
        explorer.setPlanet(&solarSystem.getSelectedPlanet(), true, 0.35f);
        nextScreen = Screen::PLANET_EXPLORER;
    }

    // Left Core Data Table Card
    const Rectangle leftCard{canvas.x + 40.0f, topY + 76.0f, canvas.width * 0.44f, canvas.height - 210.0f};
    DrawRectangleRounded(leftCard, 0.03f, 10, COL_NAVY_PANEL);
    drawRoundedOutline(leftCard, 0.03f, 10, 1.2f, COL_BORDER_SOFT);
    DrawText("PLANETARY TELEMETRY", static_cast<int>(leftCard.x + 26.0f), static_cast<int>(leftCard.y + 22.0f), 16, WHITE);

    struct Row { const char* k; std::string v; };
    const Row rows[10] = {
        {"PLANET TYPE", p.getPlanetType()},
        {"DIAMETER", formatDecimal(p.getRadiusKm() * 2.0, 0) + " km"},
        {"MASS", formatDecimal(p.getMassEarth(), 3) + " Earths"},
        {"SURFACE GRAVITY", formatDecimal(p.getGravity(), 2) + " m/s^2"},
        {"AVG TEMPERATURE", std::to_string(static_cast<int>(p.getTemperatureC())) + " C"},
        {"DISTANCE FROM SUN", formatDecimal(p.getDistanceFromSunMKm(), 1) + " M km"},
        {"ORBITAL PERIOD", formatDecimal(p.getOrbitalPeriodDays(), 1) + " days"},
        {"ROTATION PERIOD", formatDecimal(p.getRotationPeriodHours(), 1) + " hours"},
        {"KNOWN MOONS", std::to_string(p.getMoonCount()) + " (" + p.getMoonsList() + ")"},
        {"AXIAL TILT", formatDecimal(p.getAxialTiltDeg(), 2) + " deg"}
    };

    float ry = leftCard.y + 62.0f;
    for (int i = 0; i < 10; ++i) {
        DrawText(rows[i].k, static_cast<int>(leftCard.x + 26.0f), static_cast<int>(ry), 12, COL_TEXT_MUTED);
        DrawText(rows[i].v.c_str(), static_cast<int>(leftCard.x + 210.0f), static_cast<int>(ry), 13, WHITE);
        DrawLineEx(Vector2{leftCard.x + 24.0f, ry + 24.0f}, Vector2{leftCard.x + leftCard.width - 24.0f, ry + 24.0f}, 1.0f, Color{255, 255, 255, 16});
        ry += 34.0f;
    }

    DrawText("INTERESTING FACTS", static_cast<int>(leftCard.x + 26.0f), static_cast<int>(ry + 10.0f), 13, COL_RED_ACCENT);
    float fy = ry + 34.0f;
    for (const auto& fact : p.getFacts()) {
        drawWrappedText("- " + fact, Rectangle{leftCard.x + 26.0f, fy, leftCard.width - 52.0f, 44.0f}, 13, COL_TEXT_PRIMARY);
        fy += 42.0f;
    }

    // Right Visual Widgets Grid (7 Widgets: Gravity, Temperature, Atmosphere, Distance, Size vs Earth, Moons, Stats)
    const float rightX = leftCard.x + leftCard.width + 24.0f;
    const float rightW = canvas.x + canvas.width - 40.0f - rightX;
    const float wHalf = (rightW - 18.0f) * 0.5f;
    const float wy = leftCard.y;

    // 1. Gravity Comparison Widget
    const Rectangle wGrav{rightX, wy, wHalf, 128.0f};
    DrawRectangleRounded(wGrav, 0.06f, 10, COL_NAVY_CARD);
    drawRoundedOutline(wGrav, 0.06f, 10, 1.0f, COL_BORDER_SOFT);
    DrawText("GRAVITY VS EARTH", static_cast<int>(wGrav.x + 18.0f), static_cast<int>(wGrav.y + 16.0f), 12, COL_TEXT_MUTED);
    const double gravRatio = p.getGravity() / Planet::EARTH_GRAVITY_MS2;
    DrawText((formatDecimal(gravRatio, 2) + "x Earth").c_str(), static_cast<int>(wGrav.x + 18.0f), static_cast<int>(wGrav.y + 40.0f), 22, WHITE);
    DrawRectangleRounded(Rectangle{wGrav.x + 18.0f, wGrav.y + 82.0f, wGrav.width - 36.0f, 12.0f}, 0.5f, 6, Color{30, 42, 60, 255});
    const float gFill = std::clamp(static_cast<float>(p.getGravity() / 25.0), 0.05f, 1.0f);
    DrawRectangleRounded(Rectangle{wGrav.x + 18.0f, wGrav.y + 82.0f, (wGrav.width - 36.0f) * gFill, 12.0f}, 0.5f, 6, COL_RED_ACCENT);

    // 2. Temperature Indicator Widget
    const Rectangle wTemp{rightX + wHalf + 18.0f, wy, wHalf, 128.0f};
    DrawRectangleRounded(wTemp, 0.06f, 10, COL_NAVY_CARD);
    drawRoundedOutline(wTemp, 0.06f, 10, 1.0f, COL_BORDER_SOFT);
    DrawText("TEMPERATURE GAUGE", static_cast<int>(wTemp.x + 18.0f), static_cast<int>(wTemp.y + 16.0f), 12, COL_TEXT_MUTED);
    DrawText((std::to_string(static_cast<int>(p.getTemperatureC())) + " C").c_str(), static_cast<int>(wTemp.x + 18.0f), static_cast<int>(wTemp.y + 40.0f), 22, WHITE);
    const float tNorm = std::clamp(static_cast<float>((p.getTemperatureC() + 220.0) / 700.0), 0.04f, 1.0f);
    Color tCol = p.getTemperatureC() > 40.0 ? Color{235, 95, 60, 255} : (p.getTemperatureC() > -40.0 ? Color{90, 200, 150, 255} : COL_CYAN_ACCENT);
    DrawRectangleRounded(Rectangle{wTemp.x + 18.0f, wTemp.y + 82.0f, wTemp.width - 36.0f, 12.0f}, 0.5f, 6, Color{30, 42, 60, 255});
    DrawRectangleRounded(Rectangle{wTemp.x + 18.0f, wTemp.y + 82.0f, (wTemp.width - 36.0f) * tNorm, 12.0f}, 0.5f, 6, tCol);

    // 3. Atmosphere Composition Widget
    const Rectangle wAtm{rightX, wy + 146.0f, rightW, 120.0f};
    DrawRectangleRounded(wAtm, 0.05f, 10, COL_NAVY_CARD);
    drawRoundedOutline(wAtm, 0.05f, 10, 1.0f, COL_BORDER_SOFT);
    DrawText("ATMOSPHERE COMPOSITION", static_cast<int>(wAtm.x + 18.0f), static_cast<int>(wAtm.y + 16.0f), 12, COL_TEXT_MUTED);
    DrawText(p.getAtmosphereDetail().c_str(), static_cast<int>(wAtm.x + 18.0f), static_cast<int>(wAtm.y + 42.0f), 14, WHITE);
    DrawRectangleRounded(Rectangle{wAtm.x + 18.0f, wAtm.y + 78.0f, (wAtm.width - 36.0f) * 0.72f, 12.0f}, 0.4f, 6, COL_CYAN_ACCENT);
    DrawRectangleRounded(Rectangle{wAtm.x + 18.0f + (wAtm.width - 36.0f) * 0.74f, wAtm.y + 78.0f, (wAtm.width - 36.0f) * 0.20f, 12.0f}, 0.4f, 6, COL_RED_ACCENT);

    // 4. Size Comparison vs Earth & 5. Distance from Sun
    const Rectangle wSize{rightX, wy + 284.0f, wHalf, 160.0f};
    DrawRectangleRounded(wSize, 0.06f, 10, COL_NAVY_CARD);
    drawRoundedOutline(wSize, 0.06f, 10, 1.0f, COL_BORDER_SOFT);
    DrawText("SIZE VS EARTH", static_cast<int>(wSize.x + 18.0f), static_cast<int>(wSize.y + 16.0f), 12, COL_TEXT_MUTED);
    const double sizeRatio = p.getRadiusKm() / 6371.0;
    DrawText((formatDecimal(sizeRatio, 2) + "x Earth Radius").c_str(), static_cast<int>(wSize.x + 18.0f), static_cast<int>(wSize.y + 38.0f), 16, WHITE);
    const float earthR = 16.0f;
    const float planetR = std::clamp(static_cast<float>(earthR * sizeRatio), 7.0f, 44.0f);
    DrawCircle(static_cast<int>(wSize.x + 56.0f), static_cast<int>(wSize.y + 106.0f), earthR, Color{62, 130, 196, 255});
    DrawText("Earth", static_cast<int>(wSize.x + 40.0f), static_cast<int>(wSize.y + 132.0f), 11, COL_TEXT_MUTED);
    DrawCircle(static_cast<int>(wSize.x + 168.0f), static_cast<int>(wSize.y + 106.0f), planetR, p.getVisualColor());

    const Rectangle wDist{rightX + wHalf + 18.0f, wy + 284.0f, wHalf, 160.0f};
    DrawRectangleRounded(wDist, 0.06f, 10, COL_NAVY_CARD);
    drawRoundedOutline(wDist, 0.06f, 10, 1.0f, COL_BORDER_SOFT);
    DrawText("DISTANCE FROM SUN", static_cast<int>(wDist.x + 18.0f), static_cast<int>(wDist.y + 16.0f), 12, COL_TEXT_MUTED);
    const double au = p.getDistanceFromSunMKm() / Planet::AU_IN_MILLION_KM;
    DrawText((formatDecimal(au, 2) + " AU").c_str(), static_cast<int>(wDist.x + 18.0f), static_cast<int>(wDist.y + 42.0f), 24, WHITE);
    DrawText((formatDecimal(p.getDistanceFromSunMKm(), 1) + " million km").c_str(), static_cast<int>(wDist.x + 18.0f), static_cast<int>(wDist.y + 76.0f), 13, COL_TEXT_MUTED);
    DrawText(("Moons: " + std::to_string(p.getMoonCount())).c_str(), static_cast<int>(wDist.x + 18.0f), static_cast<int>(wDist.y + 114.0f), 16, COL_CYAN_ACCENT);
}

void UIManager::drawComparisonScreen(Rectangle canvas,
                                     SolarSystem& solarSystem,
                                     PlanetExplorer& explorer,
                                     Screen& nextScreen) {
    drawTopHeader(canvas, Screen::COMPARISON, nextScreen);

    const float topY = canvas.y + 88.0f;
    DrawText("PLANET COMPARISON", static_cast<int>(canvas.x + 44.0f), static_cast<int>(topY), 24, WHITE);
    DrawText("Select two worlds to compare physical scale, climate, gravity, and orbital mechanics",
             static_cast<int>(canvas.x + 44.0f), static_cast<int>(topY + 30.0f), 13, COL_TEXT_MUTED);

    const Planet& a = solarSystem.getPlanet(compareIndexA_);
    const Planet& b = solarSystem.getPlanet(compareIndexB_);

    const float colW = (canvas.width - 120.0f) * 0.5f;
    const Rectangle cardA{canvas.x + 44.0f, topY + 70.0f, colW, 130.0f};
    const Rectangle cardB{canvas.x + 76.0f + colW, topY + 70.0f, colW, 130.0f};

    const auto drawSelectorCard = [&](const Rectangle& card, const Planet& pl, int& idxRef) {
        DrawRectangleRounded(card, 0.05f, 10, COL_NAVY_PANEL);
        drawRoundedOutline(card, 0.05f, 10, 1.2f, COL_BORDER_SOFT);
        DrawCircle(static_cast<int>(card.x + 52.0f), static_cast<int>(card.y + 65.0f), 30.0f, pl.getVisualColor());
        DrawText(pl.getName().c_str(), static_cast<int>(card.x + 102.0f), static_cast<int>(card.y + 34.0f), 26, WHITE);
        DrawText(pl.getPlanetType().c_str(), static_cast<int>(card.x + 102.0f), static_cast<int>(card.y + 66.0f), 13, COL_RED_ACCENT);

        if (drawButton(Rectangle{card.x + card.width - 110.0f, card.y + 44.0f, 36.0f, 36.0f}, "<",
                       COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 15)) {
            idxRef = (idxRef - 1 + solarSystem.getPlanetCount()) % solarSystem.getPlanetCount();
        }
        if (drawButton(Rectangle{card.x + card.width - 64.0f, card.y + 44.0f, 36.0f, 36.0f}, ">",
                       COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 15)) {
            idxRef = (idxRef + 1) % solarSystem.getPlanetCount();
        }
    };

    drawSelectorCard(cardA, a, compareIndexA_);
    drawSelectorCard(cardB, b, compareIndexB_);

    // Comparison metric bars panel
    const Rectangle barsPanel{canvas.x + 44.0f, topY + 220.0f, canvas.width - 88.0f, canvas.height - 340.0f};
    DrawRectangleRounded(barsPanel, 0.03f, 10, COL_NAVY_PANEL);
    drawRoundedOutline(barsPanel, 0.03f, 10, 1.2f, COL_BORDER_SOFT);

    struct Metric { const char* label; double valA; double valB; std::string strA; std::string strB; };
    const Metric metrics[6] = {
        {"DIAMETER", a.getRadiusKm() * 2.0, b.getRadiusKm() * 2.0, formatDecimal(a.getRadiusKm() * 2.0, 0) + " km", formatDecimal(b.getRadiusKm() * 2.0, 0) + " km"},
        {"SURFACE GRAVITY", a.getGravity(), b.getGravity(), formatDecimal(a.getGravity(), 2) + " m/s^2", formatDecimal(b.getGravity(), 2) + " m/s^2"},
        {"AVG TEMPERATURE", a.getTemperatureC() + 273.15, b.getTemperatureC() + 273.15, std::to_string(static_cast<int>(a.getTemperatureC())) + " C", std::to_string(static_cast<int>(b.getTemperatureC())) + " C"},
        {"DISTANCE FROM SUN", a.getDistanceFromSunMKm(), b.getDistanceFromSunMKm(), formatDecimal(a.getDistanceFromSunMKm(), 1) + " M km", formatDecimal(b.getDistanceFromSunMKm(), 1) + " M km"},
        {"ORBITAL PERIOD", a.getOrbitalPeriodDays(), b.getOrbitalPeriodDays(), formatDecimal(a.getOrbitalPeriodDays(), 0) + " days", formatDecimal(b.getOrbitalPeriodDays(), 0) + " days"},
        {"KNOWN MOONS", static_cast<double>(a.getMoonCount()), static_cast<double>(b.getMoonCount()), std::to_string(a.getMoonCount()), std::to_string(b.getMoonCount())}
    };

    float my = barsPanel.y + 28.0f;
    const float centerX = barsPanel.x + barsPanel.width * 0.5f;
    const float maxBarW = barsPanel.width * 0.30f;

    for (int i = 0; i < 6; ++i) {
        const double maxV = std::max({metrics[i].valA, metrics[i].valB, 1.0});
        const float fracA = static_cast<float>(metrics[i].valA / maxV);
        const float fracB = static_cast<float>(metrics[i].valB / maxV);

        const int lw = MeasureText(metrics[i].label, 12);
        DrawText(metrics[i].label, static_cast<int>(centerX - lw * 0.5f), static_cast<int>(my + 4.0f), 12, COL_TEXT_MUTED);

        // Left bar (Planet A) growing leftwards from center gap
        const float barLenA = std::max(8.0f, maxBarW * fracA);
        DrawRectangleRounded(Rectangle{centerX - 100.0f - barLenA, my + 4.0f, barLenA, 14.0f}, 0.4f, 6, COL_CYAN_ACCENT);
        const int twA = MeasureText(metrics[i].strA.c_str(), 13);
        DrawText(metrics[i].strA.c_str(), static_cast<int>(centerX - 114.0f - barLenA - twA), static_cast<int>(my + 3.0f), 13, WHITE);

        // Right bar (Planet B) growing rightwards from center gap
        const float barLenB = std::max(8.0f, maxBarW * fracB);
        DrawRectangleRounded(Rectangle{centerX + 100.0f, my + 4.0f, barLenB, 14.0f}, 0.4f, 6, COL_RED_ACCENT);
        DrawText(metrics[i].strB.c_str(), static_cast<int>(centerX + 114.0f + barLenB), static_cast<int>(my + 3.0f), 13, WHITE);

        my += 52.0f;
    }

    if (drawButton(Rectangle{canvas.x + 44.0f, canvas.y + canvas.height - 74.0f, 180.0f, 40.0f},
                   ("EXPLORE " + a.getName()).c_str(), COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_CYAN_ACCENT, WHITE, 12)) {
        solarSystem.selectPlanet(compareIndexA_);
        explorer.setPlanet(&solarSystem.getSelectedPlanet(), true, 0.35f);
        nextScreen = Screen::PLANET_EXPLORER;
    }
    if (drawButton(Rectangle{canvas.x + canvas.width - 224.0f, canvas.y + canvas.height - 74.0f, 180.0f, 40.0f},
                   ("EXPLORE " + b.getName()).c_str(), COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_RED_ACCENT, WHITE, 12)) {
        solarSystem.selectPlanet(compareIndexB_);
        explorer.setPlanet(&solarSystem.getSelectedPlanet(), true, 0.35f);
        nextScreen = Screen::PLANET_EXPLORER;
    }
}

void UIManager::drawAboutScreen(Rectangle canvas, Screen& nextScreen) {
    drawTopHeader(canvas, Screen::ABOUT, nextScreen);

    const Rectangle card{canvas.x + canvas.width * 0.14f, canvas.y + 112.0f, canvas.width * 0.72f, canvas.height - 180.0f};
    DrawRectangleRounded(card, 0.03f, 10, COL_NAVY_PANEL);
    drawRoundedOutline(card, 0.03f, 10, 1.2f, COL_BORDER_SOFT);

    DrawText("ABOUT MARS — PLANET EXPLORER", static_cast<int>(card.x + 40.0f), static_cast<int>(card.y + 34.0f), 26, WHITE);
    DrawText("Native C++17 & raylib 5.x Desktop Planetary Visualization", static_cast<int>(card.x + 40.0f), static_cast<int>(card.y + 70.0f), 14, COL_RED_ACCENT);

    drawWrappedText(
        "MARS — Planet Explorer is an offline Windows desktop astronomy application built in C++17 with raylib 5.x. "
        "It pairs a cinematic landing showcase with an animated Solar System model and a Google Earth-inspired 3D planetary globe explorer covering all eight planets.",
        Rectangle{card.x + 40.0f, card.y + 112.0f, card.width - 80.0f, 90.0f}, 15, COL_TEXT_PRIMARY);

    DrawText("INTERACTIVE CONTROLS", static_cast<int>(card.x + 40.0f), static_cast<int>(card.y + 216.0f), 15, COL_CYAN_ACCENT);
    const char* controls[5] = {
        "Left Mouse Drag : Rotate 3D planetary globe smoothly in yaw and pitch",
        "Mouse Wheel / + / - : Smooth camera zoom with minimum and maximum orbital bounds",
        "Double-Click Marker : Focus camera smoothly onto latitude/longitude surface coordinates",
        "Space / R / Esc : Pause or resume spin, reset camera, or return to Home",
        "Local Offline Data : Reads and persists planets, discovery sites, favourites, and settings in Data/"
    };
    float cy = card.y + 248.0f;
    for (int i = 0; i < 5; ++i) {
        DrawText(controls[i], static_cast<int>(card.x + 44.0f), static_cast<int>(cy), 14, COL_TEXT_MUTED);
        cy += 34.0f;
    }

    if (drawButton(Rectangle{card.x + 40.0f, card.y + card.height - 74.0f, 160.0f, 40.0f},
                   "BACK TO HOME", Color{201, 74, 56, 200}, Color{220, 88, 68, 255}, COL_RED_ACCENT, WHITE, 13)) {
        nextScreen = Screen::HOME;
    }
}

void UIManager::drawSettingsScreen(Rectangle canvas,
                                   AppSettings& settings,
                                   SolarSystem& solarSystem,
                                   PlanetExplorer& explorer,
                                   const FileHandler& fileHandler,
                                   Screen& nextScreen) {
    drawTopHeader(canvas, Screen::SETTINGS, nextScreen);

    const Rectangle card{canvas.x + canvas.width * 0.22f, canvas.y + 118.0f, canvas.width * 0.56f, canvas.height - 200.0f};
    DrawRectangleRounded(card, 0.03f, 10, COL_NAVY_PANEL);
    drawRoundedOutline(card, 0.03f, 10, 1.2f, COL_BORDER_SOFT);

    DrawText("APPLICATION SETTINGS", static_cast<int>(card.x + 38.0f), static_cast<int>(card.y + 32.0f), 24, WHITE);
    DrawText("Preferences are saved locally to Data/settings.txt", static_cast<int>(card.x + 38.0f), static_cast<int>(card.y + 64.0f), 13, COL_TEXT_MUTED);

    float ry = card.y + 114.0f;
    const auto drawToggle = [&](const char* title, bool& flag) {
        DrawText(title, static_cast<int>(card.x + 38.0f), static_cast<int>(ry + 10.0f), 15, WHITE);
        if (drawButton(Rectangle{card.x + card.width - 148.0f, ry, 110.0f, 36.0f},
                       flag ? "ENABLED" : "DISABLED",
                       flag ? Color{48, 148, 105, 195} : COL_NAVY_CARD,
                       Color{62, 84, 112, 240},
                       flag ? Color{70, 195, 140, 255} : COL_BORDER_SOFT, WHITE, 12)) {
            flag = !flag;
        }
        ry += 56.0f;
    };

    drawToggle("Animated Starfield Background", settings.starfieldEnabled);
    drawToggle("Auto-Rotate Globe on Launch", settings.autoRotateEnabled);
    drawToggle("Earth Cloud Layer Enabled", settings.earthCloudsEnabled);
    drawToggle("Show Solar System Orbit Paths", settings.showOrbits);
    drawToggle("Show Planet & Site Labels", settings.showLabels);

    // Rotation speed selector
    DrawText("Default Globe Spin Speed", static_cast<int>(card.x + 38.0f), static_cast<int>(ry + 10.0f), 15, WHITE);
    if (drawButton(Rectangle{card.x + card.width - 190.0f, ry, 38.0f, 36.0f}, "-", COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 16)) {
        settings.defaultRotationSpeed = std::max(0.05f, settings.defaultRotationSpeed - 0.1f);
    }
    std::string sp = formatDecimal(settings.defaultRotationSpeed, 2) + "x";
    DrawText(sp.c_str(), static_cast<int>(card.x + card.width - 140.0f), static_cast<int>(ry + 10.0f), 15, WHITE);
    if (drawButton(Rectangle{card.x + card.width - 76.0f, ry, 38.0f, 36.0f}, "+", COL_NAVY_CARD, Color{42, 58, 82, 240}, COL_BORDER_SOFT, WHITE, 16)) {
        settings.defaultRotationSpeed = std::min(1.5f, settings.defaultRotationSpeed + 0.1f);
    }

    if (drawButton(Rectangle{card.x + 38.0f, card.y + card.height - 76.0f, 175.0f, 42.0f},
                   "SAVE SETTINGS", Color{201, 74, 56, 210}, Color{220, 88, 68, 255}, COL_RED_ACCENT, WHITE, 13)) {
        solarSystem.setShowOrbits(settings.showOrbits);
        solarSystem.setShowLabels(settings.showLabels);
        explorer.setAutoRotating(settings.autoRotateEnabled);
        explorer.setAutoRotateSpeed(settings.defaultRotationSpeed);
        explorer.setShowClouds(settings.earthCloudsEnabled);
        try {
            fileHandler.save(settings);
            settingsSavedBannerTimer_ = 2.5f;
        } catch (const AppException&) {}
    }

    if (settingsSavedBannerTimer_ > 0.0f) {
        DrawText("Settings saved to Data/settings.txt", static_cast<int>(card.x + 230.0f), static_cast<int>(card.y + card.height - 62.0f), 14, Color{90, 215, 155, 255});
    }
}

} // namespace mars
