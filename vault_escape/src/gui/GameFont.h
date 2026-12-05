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
    float measureText(const std::string& text, float size) const;

private:
    Font font_;
    bool ownsFont_;
};
