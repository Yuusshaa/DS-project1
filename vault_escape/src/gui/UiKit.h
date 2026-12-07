#pragma once

#include "GameFont.h"
#include "raylib.h"

#include <string>

const int CANVAS_WIDTH = 1280;
const int CANVAS_HEIGHT = 800;
const int TS_LOGO = 56;
const int TS_H1 = 40;
const int TS_H2 = 28;
const int TS_H3 = 22;
const int TS_BODY = 18;
const int TS_SMALL = 16;
const int TS_LABEL = 15;
const int TS_TABLE = 16;
const int TS_TAG = 14;
const int TS_NODE = 18;
const int TS_WEIGHT = 15;

class UiKit {
public:
    UiKit();
    ~UiKit();

    bool initialize();
    void shutdown();
    void beginCanvas() const;
    void endCanvas() const;
    Vector2 canvasMouse() const;
    bool saveCanvas(const char* path) const;
    bool saveCanvasScaled(const char* path, int width, int height) const;
    void beginDebugFrame(bool enabled);
    void drawDebugOverlay(const GameFont& font) const;

    void drawPanel(Rectangle rect, const std::string& title,
                   const GameFont& font) const;
    void drawButton(Rectangle rect, const std::string& label, bool enabled,
                    bool hovered, const std::string& key,
                    const GameFont& font) const;
    void drawHeatMeter(Rectangle rect, int heat, int capacity,
                       const GameFont& font) const;
    void drawStars(int cx, int cy, int stars, float size) const;
    void drawStar(Vector2 center, float outerRadius, bool filled,
                  Color fill, Color outline) const;
    void drawCheckIcon(Vector2 center, float size, Color color) const;
    void drawCrossIcon(Vector2 center, float size, Color color) const;
    static void drawTriangleSafe(Vector2 a, Vector2 b, Vector2 c, Color color);
    std::string fitText(const std::string& text, float width, float size,
                        const GameFont& font) const;

    static Color backgroundTop();
    static Color backgroundBottom();
    static Color panelColor();
    static Color darkPanelColor();
    static Color borderColor();
    static Color goldColor();
    static Color tealColor();
    static Color coralColor();
    static Color textColor();
    static Color mutedColor();
    static Color blueColor();
    static Color greenColor();
    static Color redColor();

private:
    RenderTexture2D canvas_;
    bool ready_;
    mutable Rectangle debugRects_[256];
    mutable int debugRectCount_;
    bool debugEnabled_;

    Rectangle destinationRect() const;
    void trackDebugRect(Rectangle rect) const;
};
