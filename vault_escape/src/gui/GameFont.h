#pragma once

#include "raylib.h"

#include <string>

class GameFont {
public:
    GameFont();
    ~GameFont();

    bool load();
    void unload();
    void drawText(const std::string& text, float x, float y, float size,
                  Color color) const;
    void drawHeadingText(const std::string& text, float x, float y, float size,
                         Color color, float spacing = 2.0f) const;
    void drawMonoText(const std::string& text, float x, float y, float size,
                      Color color, float spacing = 1.0f) const;
    float measureText(const std::string& text, float size) const;
    float measureHeadingText(const std::string& text, float size,
                             float spacing = 2.0f) const;
    float measureMonoText(const std::string& text, float size,
                          float spacing = 1.0f) const;

private:
    Font font_;
    Font headingFont_;
    Font monoFont_;
    bool ownsFont_;
    bool ownsHeadingFont_;
    bool ownsMonoFont_;
};
