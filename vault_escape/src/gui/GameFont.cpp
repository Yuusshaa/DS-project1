#include "GameFont.h"

#include <cstdio>

namespace {

std::string asciiOnly(const std::string& text) {
    std::string result;
    result.reserve(text.size());
    for (std::string::const_iterator it = text.begin(); it != text.end(); ++it) {
        unsigned char character = static_cast<unsigned char>(*it);
        result += character < 128 ? static_cast<char>(character) : '?';
    }
    return result;
}

}

GameFont::GameFont() : font_(GetFontDefault()), ownsFont_(false) {}

GameFont::~GameFont() {
    unload();
}

bool GameFont::load() {
    unload();
    const char* paths[] = {
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    for (unsigned int i = 0; i < sizeof(paths) / sizeof(paths[0]); ++i) {
        FILE* file = std::fopen(paths[i], "rb");
        if (file == 0) {
            continue;
        }
        std::fclose(file);
        Font candidate = LoadFontEx(paths[i], 32, 0, 0);
        if (candidate.texture.id != 0) {
            font_ = candidate;
            ownsFont_ = true;
            SetTextureFilter(font_.texture, TEXTURE_FILTER_BILINEAR);
            return true;
        }
    }
    font_ = GetFontDefault();
    ownsFont_ = false;
    return false;
}

void GameFont::unload() {
    if (ownsFont_) {
        UnloadFont(font_);
    }
    font_ = GetFontDefault();
    ownsFont_ = false;
}

void GameFont::drawText(const std::string& text, float x, float y, float size,
                        Color color) const {
    std::string printable = asciiOnly(text);
    DrawTextEx(font_, printable.c_str(), Vector2{x, y}, size, 1.0f, color);
}

float GameFont::measureText(const std::string& text, float size) const {
    std::string printable = asciiOnly(text);
    return MeasureTextEx(font_, printable.c_str(), size, 1.0f).x;
}
