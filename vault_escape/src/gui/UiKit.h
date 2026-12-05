#pragma once

#include "GameFont.h"
#include "raylib.h"

#include <string>

const int CANVAS_WIDTH = 1280;
const int CANVAS_HEIGHT = 800;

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

    void drawPanel(Rectangle rect, const std::string& title,
                   const GameFont& font) const;
    void drawButton(Rectangle rect, const std::string& label, bool enabled,
                    bool hovered, const std::string& key,
                    const GameFont& font) const;
    void drawHeatMeter(Rectangle rect, int heat, int capacity,
                       const GameFont& font) const;
    void drawStars(int cx, int cy, int stars, float size) const;
    void drawCheckIcon(Vector2 center, float size, Color color) const;
    void drawCrossIcon(Vector2 center, float size, Color color) const;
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

    Rectangle destinationRect() const;
};
