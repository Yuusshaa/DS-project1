#include "GameFont.h"

#include <cmath>
#include <cstdio>

namespace {

const int FONT_CACHE_CAPACITY = 96;
const int ASCII_FIRST = 32;
const int ASCII_COUNT = 95;

const char* roleName(int role) {
    switch (role) {
    case FR_DISPLAY: return "display";
    case FR_DISPLAY_BOLD: return "display-bold";
    case FR_UI: return "ui";
    case FR_UI_BOLD: return "ui-bold";
    case FR_MONO: return "mono";
    default: return "unknown";
    }
}

const char* bundledFontPath(int role) {
    switch (role) {
    case FR_DISPLAY: return "assets/fonts/Orbitron[wght].ttf";
    case FR_DISPLAY_BOLD: return "assets/fonts/Orbitron[wght].ttf";
    case FR_UI: return "data/fonts/Oxanium-Medium.ttf";
    case FR_UI_BOLD: return "data/fonts/Oxanium-Bold.ttf";
    case FR_MONO: return "data/fonts/JetBrainsMono-Medium.ttf";
    default: return "data/fonts/Oxanium-Medium.ttf";
    }
}

std::string asciiOnly(const std::string& text) {
    std::string result;
    result.reserve(text.size());
    for (std::string::const_iterator it = text.begin(); it != text.end(); ++it) {
        const unsigned char character = static_cast<unsigned char>(*it);
        result += character < 128 ? static_cast<char>(character) : '?';
    }
    return result;
}

bool isAllCaps(const std::string& text) {
    bool hasLetter = false;
    for (std::string::const_iterator it = text.begin(); it != text.end(); ++it) {
        const char character = *it;
        if (character >= 'a' && character <= 'z') {
            return false;
        }
        if (character >= 'A' && character <= 'Z') {
            hasLetter = true;
        }
    }
    return hasLetter;
}

float textSpacing(int role, const std::string& text, int size,
                  float requestedSpacing) {
    float spacing = requestedSpacing >= 0.0f
        ? requestedSpacing
        : role == FR_MONO ? 0.0f : static_cast<float>(size) * 0.04f;
    if (role != FR_MONO && isAllCaps(text)) {
        spacing += 1.5f;
    }
    return spacing;
}

int readableFontSize(int size) {
    const int baseSize = size < 14 ? 14 : size;
    const float scale = baseSize <= 18 ? 1.2f :
                        baseSize <= 28 ? 1.1f : 1.0f;
    return static_cast<int>(std::round(
        static_cast<float>(baseSize) * scale));
}

bool loadPath(const std::string& path, int size, Font& result) {
    const std::string applicationDirectory = GetApplicationDirectory();
    const std::string candidates[] = {
        path,
        applicationDirectory + path,
        applicationDirectory + "../" + path
    };
    int codepoints[ASCII_COUNT];
    for (int i = 0; i < ASCII_COUNT; ++i) {
        codepoints[i] = ASCII_FIRST + i;
    }
    for (unsigned int i = 0; i < sizeof(candidates) / sizeof(candidates[0]); ++i) {
        FILE* file = std::fopen(candidates[i].c_str(), "rb");
        if (file == 0) {
            continue;
        }
        std::fclose(file);
        Font candidate = LoadFontEx(candidates[i].c_str(), size, codepoints,
                                    ASCII_COUNT);
        if (candidate.texture.id != 0 && candidate.baseSize == size) {
            SetTextureFilter(candidate.texture, TEXTURE_FILTER_BILINEAR);
            result = candidate;
            return true;
        }
    }
    return false;
}

void reportFallback(FontCache& cache, int role, const std::string& path) {
    if (!cache.fallbackReported[role]) {
        std::fprintf(stderr, "Font fallback: %s uses %s\n",
                     roleName(role), path.c_str());
        cache.fallbackReported[role] = true;
    }
}

Font& getFont(FontCache& cache, int role, int size) {
    if (role < FR_DISPLAY || role > FR_MONO) {
        std::fprintf(stderr, "Invalid font role %d; using UI role\n", role);
        role = FR_UI;
    }
    if (size < 14) {
        size = 14;
    }
    for (int i = 0; i < cache.count; ++i) {
        if (cache.roles[i] == role && cache.sizes[i] == size) {
            return cache.fonts[i];
        }
    }
    if (cache.count >= FONT_CACHE_CAPACITY) {
        std::fprintf(stderr, "Font cache is full; using Raylib default font\n");
        if (!cache.defaultFontInitialized) {
            cache.defaultFont = GetFontDefault();
            cache.defaultFontInitialized = true;
        }
        return cache.defaultFont;
    }

    const int primaryIndex = role;
    for (int attempt = 0; attempt < 5; ++attempt) {
        const int index = (primaryIndex + attempt) % 5;
        Font loaded = {};
        const char* path = bundledFontPath(index);
        if (loadPath(path, size, loaded)) {
            if (index != primaryIndex) {
                reportFallback(cache, role, path);
            }
            cache.fonts[cache.count] = loaded;
            cache.roles[cache.count] = role;
            cache.sizes[cache.count] = size;
            cache.owned[cache.count] = true;
            return cache.fonts[cache.count++];
        }
    }

    const char* systemPaths[] = {
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    for (unsigned int i = 0; i < sizeof(systemPaths) / sizeof(systemPaths[0]); ++i) {
        Font loaded = {};
        if (loadPath(systemPaths[i], size, loaded)) {
            reportFallback(cache, role, systemPaths[i]);
            cache.fonts[cache.count] = loaded;
            cache.roles[cache.count] = role;
            cache.sizes[cache.count] = size;
            cache.owned[cache.count] = true;
            return cache.fonts[cache.count++];
        }
    }

    reportFallback(cache, role, "GetFontDefault()");
    cache.fonts[cache.count] = GetFontDefault();
    cache.roles[cache.count] = role;
    cache.sizes[cache.count] = size;
    cache.owned[cache.count] = false;
    return cache.fonts[cache.count++];
}

void clearFontCache(FontCache& cache) {
    for (int i = 0; i < cache.count; ++i) {
        if (cache.owned[i]) {
            UnloadFont(cache.fonts[i]);
        }
        cache.fonts[i] = Font{};
        cache.roles[i] = 0;
        cache.sizes[i] = 0;
        cache.owned[i] = false;
    }
    cache.count = 0;
    for (int i = 0; i < 5; ++i) {
        cache.fallbackReported[i] = false;
    }
    cache.defaultFont = Font{};
    cache.defaultFontInitialized = false;
}

int measureTextWithCache(FontCache& cache, int role, const std::string& text,
                         int size, float spacing) {
    const int pixelSize = readableFontSize(size);
    const std::string printable = asciiOnly(text);
    const Font& font = getFont(cache, role, pixelSize);
    const float width = MeasureTextEx(font, printable.c_str(),
        static_cast<float>(pixelSize),
        textSpacing(role, printable, pixelSize, spacing)).x;
    return static_cast<int>(std::ceil(width));
}

void drawTextWithCache(FontCache& cache, int role, const std::string& text,
                       float x, float y, int size, Color color,
                       float spacing) {
    const std::string printable = asciiOnly(text);
    const int pixelSize = readableFontSize(size);
    Font& font = getFont(cache, role, pixelSize);
    DrawTextEx(font, printable.c_str(),
               Vector2{std::round(x), std::round(y)},
               static_cast<float>(pixelSize),
               textSpacing(role, printable, pixelSize, spacing), color);
}

void drawLine(FontCache& cache, int role, const std::string& line,
              Rectangle rect, int size, Color color) {
    if (!line.empty()) {
        drawTextWithCache(cache, role, line, rect.x, rect.y, size, color, -1.0f);
    }
}

void drawTextCenteredWithCache(FontCache& cache, int role,
                               const std::string& text, Rectangle rect,
                               int size, Color color) {
    const int pixelSize = readableFontSize(size);
    const int width = measureTextWithCache(cache, role, text, size, -1.0f);
    const float x = rect.x + (rect.width - static_cast<float>(width)) * 0.5f;
    const float y = rect.y + (rect.height - static_cast<float>(pixelSize)) * 0.5f;
    drawTextWithCache(cache, role, text, x, y, size, color, -1.0f);
}

void drawTextRightWithCache(FontCache& cache, int role,
                            const std::string& text, float xRight, float y,
                            int size, Color color) {
    const int width = measureTextWithCache(cache, role, text, size, -1.0f);
    drawTextWithCache(cache, role, text, xRight - static_cast<float>(width), y,
                      size, color, -1.0f);
}

int drawTextWrappedWithCache(FontCache& cache, int role,
                             const std::string& text, Rectangle rect,
                             int size, Color color, float lineHeightMul) {
    const int baseSize = size < 14 ? 14 : size;
    const int pixelSize = readableFontSize(baseSize);
    const int lineHeight = lineHeightMul > 0.0f
        ? static_cast<int>(std::round(
              static_cast<float>(pixelSize) * lineHeightMul))
        : pixelSize;
    const float bottom = rect.y + rect.height;
    float y = rect.y;
    std::string line;
    const std::string printable = asciiOnly(text);
    for (std::string::const_iterator it = printable.begin();
         it != printable.end(); ++it) {
        if (*it == '\n') {
            if (y + static_cast<float>(pixelSize) > bottom) {
                return static_cast<int>(y - rect.y);
            }
            drawLine(cache, role, line,
                     Rectangle{rect.x, y, rect.width, rect.height},
                     baseSize, color);
            line.clear();
            y += static_cast<float>(lineHeight);
            continue;
        }
        const std::string candidate = line + *it;
        if (!line.empty() && *it == ' ' &&
            measureTextWithCache(cache, role, candidate, baseSize, -1.0f) >
                rect.width) {
            if (y + static_cast<float>(pixelSize) > bottom) {
                return static_cast<int>(y - rect.y);
            }
            drawLine(cache, role, line,
                     Rectangle{rect.x, y, rect.width, rect.height},
                     baseSize, color);
            line.clear();
            y += static_cast<float>(lineHeight);
        } else if (!line.empty() &&
                   measureTextWithCache(cache, role, candidate, baseSize,
                                        -1.0f) > rect.width) {
            const std::string::size_type split = line.find_last_of(' ');
            if (split != std::string::npos) {
                const std::string remainder = line.substr(split + 1) + *it;
                line.erase(split);
                if (y + static_cast<float>(pixelSize) > bottom) {
                    return static_cast<int>(y - rect.y);
                }
                drawLine(cache, role, line,
                         Rectangle{rect.x, y, rect.width, rect.height},
                         baseSize, color);
                y += static_cast<float>(lineHeight);
                line = remainder;
            } else {
                if (y + static_cast<float>(pixelSize) > bottom) {
                    return static_cast<int>(y - rect.y);
                }
                drawLine(cache, role, line,
                         Rectangle{rect.x, y, rect.width, rect.height},
                         baseSize, color);
                y += static_cast<float>(lineHeight);
                line.assign(1, *it);
            }
        } else {
            line += *it;
        }
    }
    if (!line.empty() && y + static_cast<float>(pixelSize) <= bottom) {
        drawLine(cache, role, line,
                 Rectangle{rect.x, y, rect.width, rect.height},
                 baseSize, color);
        y += static_cast<float>(lineHeight);
    }
    return static_cast<int>(y - rect.y);
}

std::string ellipsizeWithCache(FontCache& cache, int role,
                               const std::string& text, int size,
                               int maxWidth) {
    const std::string printable = asciiOnly(text);
    if (maxWidth <= 0) {
        return std::string();
    }
    if (measureTextWithCache(cache, role, printable, size, -1.0f) <= maxWidth) {
        return printable;
    }
    std::string result = printable;
    while (!result.empty() &&
           measureTextWithCache(cache, role, result + "...", size, -1.0f) >
               maxWidth) {
        result.erase(result.size() - 1);
    }
    return result.empty() ? std::string() : result + "...";
}

}

GameFont::GameFont() : cache_{} {}

GameFont::~GameFont() {
    unload();
}

bool GameFont::load() {
    return true;
}

void GameFont::unload() {
    clearFontCache(cache_);
}

void GameFont::drawText(int role, const std::string& text, float x, float y,
                        int size, Color color, float spacing) const {
    drawTextWithCache(cache_, role, text, x, y, size, color, spacing);
}

void GameFont::drawTextCentered(int role, const std::string& text,
                                Rectangle rect, int size, Color color) const {
    drawTextCenteredWithCache(cache_, role, text, rect, size, color);
}

void GameFont::drawTextRight(int role, const std::string& text, float xRight,
                             float y, int size, Color color) const {
    drawTextRightWithCache(cache_, role, text, xRight, y, size, color);
}

int GameFont::drawTextWrapped(int role, const std::string& text,
                              Rectangle rect, int size, Color color,
                              float lineHeightMul) const {
    return drawTextWrappedWithCache(cache_, role, text, rect, size, color,
                                    lineHeightMul);
}

int GameFont::measureText(int role, const std::string& text, int size,
                          float spacing) const {
    return measureTextWithCache(cache_, role, text, size, spacing);
}

std::string GameFont::ellipsize(int role, const std::string& text, int size,
                                int maxWidth) const {
    return ellipsizeWithCache(cache_, role, text, size, maxWidth);
}
