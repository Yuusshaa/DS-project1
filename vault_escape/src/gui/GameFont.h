#pragma once

#include "raylib.h"

#include <string>

const int FR_DISPLAY = 0;
const int FR_DISPLAY_BOLD = 1;
const int FR_UI = 2;
const int FR_UI_BOLD = 3;
const int FR_MONO = 4;

struct FontCache {
    Font fonts[96];
    int roles[96];
    int sizes[96];
    bool owned[96];
    bool fallbackReported[5];
    int count;
    Font defaultFont;
    bool defaultFontInitialized;
};

class GameFont {
public:
    GameFont();
    ~GameFont();
    GameFont(const GameFont&) = delete;
    GameFont& operator=(const GameFont&) = delete;

    bool load();
    void unload();
    void drawText(int role, const std::string& text, float x, float y, int size,
                  Color color, float spacing = -1.0f) const;
    void drawTextCentered(int role, const std::string& text, Rectangle rect,
                          int size, Color color) const;
    void drawTextRight(int role, const std::string& text, float xRight, float y,
                       int size, Color color) const;
    int drawTextWrapped(int role, const std::string& text, Rectangle rect,
                        int size, Color color, float lineHeightMul) const;
    int measureText(int role, const std::string& text, int size,
                    float spacing = -1.0f) const;
    std::string ellipsize(int role, const std::string& text, int size,
                          int maxWidth) const;

private:
    mutable FontCache cache_;
};
