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

Font loadFirstAvailable(const char* const* paths, unsigned int pathCount,
                        int baseSize, bool& owned) {
    const std::string applicationDirectory = GetApplicationDirectory();
    for (unsigned int i = 0; i < pathCount; ++i) {
        const std::string candidates[] = {
            paths[i],
            applicationDirectory + paths[i],
            applicationDirectory + "../" + paths[i]
        };
        for (unsigned int candidateIndex = 0;
             candidateIndex < sizeof(candidates) / sizeof(candidates[0]);
             ++candidateIndex) {
            FILE* file = std::fopen(candidates[candidateIndex].c_str(), "rb");
            if (file == 0) {
                continue;
            }
            std::fclose(file);
            Font candidate = LoadFontEx(candidates[candidateIndex].c_str(),
                                        baseSize, 0, 0);
            if (candidate.texture.id != 0) {
                SetTextureFilter(candidate.texture, TEXTURE_FILTER_BILINEAR);
                owned = true;
                return candidate;
            }
        }
    }
    owned = false;
    return GetFontDefault();
}

}

GameFont::GameFont()
    : font_(GetFontDefault()), headingFont_(GetFontDefault()),
      monoFont_(GetFontDefault()), ownsFont_(false),
      ownsHeadingFont_(false), ownsMonoFont_(false) {}

GameFont::~GameFont() {
    unload();
}

bool GameFont::load() {
    unload();
    const char* bodyPaths[] = {
        "assets/fonts/Inter-Regular.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    const char* headingPaths[] = {
        "assets/fonts/Orbitron[wght].ttf",
        "C:/Windows/Fonts/segoeuib.ttf",
        "C:/Windows/Fonts/arialbd.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
    };
    const char* monoPaths[] = {
        "assets/fonts/JetBrainsMono-Regular.ttf",
        "C:/Windows/Fonts/consola.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"
    };
    font_ = loadFirstAvailable(bodyPaths,
        sizeof(bodyPaths) / sizeof(bodyPaths[0]), 64, ownsFont_);
    headingFont_ = loadFirstAvailable(headingPaths,
        sizeof(headingPaths) / sizeof(headingPaths[0]), 160, ownsHeadingFont_);
    monoFont_ = loadFirstAvailable(monoPaths,
        sizeof(monoPaths) / sizeof(monoPaths[0]), 48, ownsMonoFont_);
    return ownsFont_;
}

void GameFont::unload() {
    if (ownsFont_) {
        UnloadFont(font_);
    }
    if (ownsHeadingFont_) {
        UnloadFont(headingFont_);
    }
    if (ownsMonoFont_) {
        UnloadFont(monoFont_);
    }
    font_ = GetFontDefault();
    headingFont_ = GetFontDefault();
    monoFont_ = GetFontDefault();
    ownsFont_ = false;
    ownsHeadingFont_ = false;
    ownsMonoFont_ = false;
}

void GameFont::drawText(const std::string& text, float x, float y, float size,
                        Color color) const {
    std::string printable = asciiOnly(text);
    DrawTextEx(font_, printable.c_str(), Vector2{x, y}, size, 1.0f, color);
}

void GameFont::drawHeadingText(const std::string& text, float x, float y,
                               float size, Color color, float spacing) const {
    std::string printable = asciiOnly(text);
    DrawTextEx(headingFont_, printable.c_str(), Vector2{x, y}, size, spacing,
               color);
}

void GameFont::drawMonoText(const std::string& text, float x, float y,
                            float size, Color color, float spacing) const {
    std::string printable = asciiOnly(text);
    DrawTextEx(monoFont_, printable.c_str(), Vector2{x, y}, size, spacing,
               color);
}

float GameFont::measureText(const std::string& text, float size) const {
    std::string printable = asciiOnly(text);
    return MeasureTextEx(font_, printable.c_str(), size, 1.0f).x;
}

float GameFont::measureHeadingText(const std::string& text, float size,
                                   float spacing) const {
    std::string printable = asciiOnly(text);
    return MeasureTextEx(headingFont_, printable.c_str(), size, spacing).x;
}

float GameFont::measureMonoText(const std::string& text, float size,
                                float spacing) const {
    std::string printable = asciiOnly(text);
    return MeasureTextEx(monoFont_, printable.c_str(), size, spacing).x;
}
