#include "UiKit.h"

#include <cmath>

UiKit::UiKit()
    : canvas_{}, ready_(false), debugRects_{}, debugRectCount_(0),
      debugEnabled_(false) {}

UiKit::~UiKit() {
    shutdown();
}

bool UiKit::initialize() {
    shutdown();
    canvas_ = LoadRenderTexture(CANVAS_WIDTH, CANVAS_HEIGHT);
    ready_ = canvas_.id != 0;
    if (ready_) {
        SetTextureFilter(canvas_.texture, TEXTURE_FILTER_POINT);
    }
    return ready_;
}

void UiKit::shutdown() {
    if (ready_) {
        UnloadRenderTexture(canvas_);
    }
    canvas_ = RenderTexture2D{};
    ready_ = false;
}

void UiKit::beginCanvas() const {
    BeginTextureMode(canvas_);
    DrawRectangleGradientV(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT,
                           backgroundTop(), backgroundBottom());
}

Rectangle UiKit::destinationRect() const {
    float scaleX = static_cast<float>(GetScreenWidth()) /
                   static_cast<float>(CANVAS_WIDTH);
    float scaleY = static_cast<float>(GetScreenHeight()) /
                   static_cast<float>(CANVAS_HEIGHT);
    float scale = scaleX < scaleY ? scaleX : scaleY;
    float width = static_cast<float>(CANVAS_WIDTH) * scale;
    float height = static_cast<float>(CANVAS_HEIGHT) * scale;
    return Rectangle{
        (static_cast<float>(GetScreenWidth()) - width) * 0.5f,
        (static_cast<float>(GetScreenHeight()) - height) * 0.5f,
        width,
        height
    };
}

void UiKit::endCanvas() const {
    EndTextureMode();
    ClearBackground(BLACK);
    Rectangle destination = destinationRect();
    Rectangle source = Rectangle{0.0f, 0.0f,
        static_cast<float>(canvas_.texture.width),
        -static_cast<float>(canvas_.texture.height)};
    DrawTexturePro(canvas_.texture, source, destination, Vector2{0.0f, 0.0f},
                   0.0f, WHITE);
}

Vector2 UiKit::canvasMouse() const {
    Vector2 mouse = GetMousePosition();
    Rectangle destination = destinationRect();
    if (!CheckCollisionPointRec(mouse, destination) ||
        destination.width <= 0.0f || destination.height <= 0.0f) {
        return Vector2{-1.0f, -1.0f};
    }
    return Vector2{
        (mouse.x - destination.x) * static_cast<float>(CANVAS_WIDTH) /
            destination.width,
        (mouse.y - destination.y) * static_cast<float>(CANVAS_HEIGHT) /
            destination.height
    };
}

bool UiKit::saveCanvas(const char* path) const {
    if (!ready_ || path == 0 || path[0] == '\0') {
        return false;
    }
    Image image = LoadImageFromTexture(canvas_.texture);
    if (image.data == 0) {
        return false;
    }
    ImageFlipVertical(&image);
    bool saved = ExportImage(image, path);
    UnloadImage(image);
    return saved;
}

bool UiKit::saveCanvasScaled(const char* path, int width, int height) const {
    if (!ready_ || path == 0 || path[0] == '\0' || width <= 0 || height <= 0) {
        return false;
    }
    Image canvas = LoadImageFromTexture(canvas_.texture);
    if (canvas.data == 0) {
        return false;
    }
    ImageFlipVertical(&canvas);
    const float scaleX = static_cast<float>(width) / CANVAS_WIDTH;
    const float scaleY = static_cast<float>(height) / CANVAS_HEIGHT;
    const float scale = scaleX < scaleY ? scaleX : scaleY;
    const int contentWidth = static_cast<int>(
        std::round(static_cast<float>(CANVAS_WIDTH) * scale));
    const int contentHeight = static_cast<int>(
        std::round(static_cast<float>(CANVAS_HEIGHT) * scale));
    ImageResize(&canvas, contentWidth, contentHeight);
    Image output = GenImageColor(width, height, BLACK);
    if (output.data == 0) {
        UnloadImage(canvas);
        return false;
    }
    const Rectangle destination = {
        static_cast<float>((width - contentWidth) / 2),
        static_cast<float>((height - contentHeight) / 2),
        static_cast<float>(contentWidth),
        static_cast<float>(contentHeight)
    };
    ImageDrawImagePro(&output, canvas,
        Rectangle{0.0f, 0.0f, static_cast<float>(contentWidth),
                  static_cast<float>(contentHeight)},
        destination, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    const bool saved = ExportImage(output, path);
    UnloadImage(output);
    UnloadImage(canvas);
    return saved;
}

void UiKit::beginDebugFrame(bool enabled) {
    debugEnabled_ = enabled;
    debugRectCount_ = 0;
}

void UiKit::trackDebugRect(Rectangle rect) const {
    if (debugEnabled_ && debugRectCount_ < 256) {
        debugRects_[debugRectCount_++] = rect;
    }
}

void UiKit::drawDebugOverlay(const GameFont& font) const {
    if (!debugEnabled_) {
        return;
    }
    DrawRectangleLines(0, 0, CANVAS_WIDTH, CANVAS_HEIGHT, Color{0, 229, 255, 190});
    for (int i = 0; i < debugRectCount_; ++i) {
        const Rectangle rect = debugRects_[i];
        const bool overflow = rect.x < 0.0f || rect.y < 0.0f ||
            rect.x + rect.width > static_cast<float>(CANVAS_WIDTH) ||
            rect.y + rect.height > static_cast<float>(CANVAS_HEIGHT);
        DrawRectangleLinesEx(rect, 1.0f, overflow
            ? Color{255, 59, 48, 230} : Color{0, 229, 255, 150});
    }
    DrawRectangle(8, 8, 254, 26, Fade(Color{7, 11, 13, 255}, 0.92f));
    font.drawText(FR_MONO,
        "F3 UI DEBUG  //  " + std::to_string(debugRectCount_) + " RECTS",
        16.0f, 13.0f, TS_TAG, Color{0, 229, 255, 255});
}

void UiKit::drawPanel(Rectangle rect, const std::string& title,
                      const GameFont& font) const {
    trackDebugRect(rect);
    DrawRectangleRounded(rect, 0.025f, 8, panelColor());
    DrawRectangleRoundedLines(rect, 0.025f, 8, borderColor());
    font.drawText(FR_UI_BOLD, fitText(title, rect.width - 28.0f, TS_H3, font),
                  rect.x + 14.0f, rect.y + 12.0f, TS_H3, goldColor());
}

void UiKit::drawButton(Rectangle rect, const std::string& label, bool enabled,
                       bool hovered, const std::string& key,
                       const GameFont& font) const {
    trackDebugRect(rect);
    Color fill = enabled ? darkPanelColor() : Color{35, 40, 37, 255};
    Color border = enabled ? borderColor() : Color{64, 69, 65, 255};
    if (enabled && hovered) {
        fill = Color{51, 69, 58, 255};
        border = goldColor();
    }
    DrawRectangleRounded(rect, 0.16f, 8, fill);
    DrawRectangleRoundedLines(rect, 0.16f, 8, border);
    const bool compact = rect.height < 44.0f;
    const float labelSize = compact ? TS_TAG : TS_LABEL;
    const float keySize = TS_TAG;
    const float keyWidth = key.empty() ? 0.0f
        : static_cast<float>(font.measureText(FR_MONO, key, keySize));
    const float labelWidth = rect.width - 22.0f -
        (key.empty() ? 0.0f : keyWidth + 8.0f);
    Color labelColor = enabled ? textColor() : mutedColor();
    const Rectangle labelRect = {
        rect.x + 11.0f, rect.y + 4.0f, labelWidth, rect.height - 8.0f
    };
    font.drawTextCentered(FR_UI_BOLD, fitText(label, labelWidth, labelSize, font),
                          labelRect, static_cast<int>(labelSize), labelColor);
    if (!key.empty()) {
        const float keyY = compact
            ? rect.y + (rect.height - keySize) * 0.5f
            : rect.y + rect.height - 19.0f;
        font.drawText(FR_MONO, key, rect.x + rect.width - keyWidth - 10.0f,
                      keyY, static_cast<int>(keySize),
                      enabled ? tealColor() : mutedColor());
    }
}

void UiKit::drawHeatMeter(Rectangle rect, int heat, int capacity,
                          const GameFont& font) const {
    trackDebugRect(rect);
    DrawRectangleRounded(rect, 0.12f, 8, darkPanelColor());
    DrawRectangleRoundedLines(rect, 0.12f, 8, borderColor());
    float ratio = capacity > 0
        ? static_cast<float>(heat) / static_cast<float>(capacity) : 0.0f;
    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    Rectangle fill = Rectangle{rect.x + 3.0f, rect.y + 3.0f,
        (rect.width - 6.0f) * ratio, rect.height - 6.0f};
    Color color = ratio >= 0.75f ? redColor() :
                  ratio >= 0.45f ? coralColor() : tealColor();
    if (fill.width > 0.0f) {
        DrawRectangleRounded(fill, 0.12f, 8, Fade(color, 0.75f));
    }
    font.drawText(FR_UI, fitText(std::to_string(heat) + " / " +
                  std::to_string(capacity) + " heat", rect.width - 16.0f,
                  TS_TAG, font), rect.x + 8.0f,
                  rect.y + 6.0f, TS_TAG, textColor());
}

void UiKit::drawStars(int cx, int cy, int stars, float size) const {
    if (stars < 0) {
        stars = 0;
    } else if (stars > 3) {
        stars = 3;
    }
    const float diameter = size;
    const float centerStep = diameter * 1.35f;
    for (int i = 0; i < 3; ++i) {
        const float centerX = static_cast<float>(cx) +
            (static_cast<float>(i) - 1.0f) * centerStep;
        const bool earned = i < stars;
        drawStar(Vector2{centerX, static_cast<float>(cy)}, diameter * 0.5f,
                 earned, earned ? Color{231, 190, 103, 255}
                                : Color{108, 121, 112, 255},
                 earned ? Color{135, 96, 38, 255}
                        : Color{144, 158, 148, 255});
    }
}

void UiKit::drawStar(Vector2 center, float outerRadius, bool filled,
                     Color fill, Color outline) const {
    const float pi = 3.14159265358979323846f;
    Vector2 points[10];
    for (int i = 0; i < 10; ++i) {
        const float angle = (-90.0f + static_cast<float>(i) * 36.0f) *
                            pi / 180.0f;
        const float radius = i % 2 == 0 ? outerRadius : outerRadius * 0.42f;
        points[i] = Vector2{center.x + std::cos(angle) * radius,
                            center.y + std::sin(angle) * radius};
    }
    if (filled) {
        for (int i = 0; i < 10; ++i) {
            drawTriangleSafe(center, points[i], points[(i + 1) % 10], fill);
        }
    } else {
        DrawCircleV(center, outerRadius * 0.55f, Fade(fill, 0.14f));
    }
    for (int i = 0; i < 10; ++i) {
        DrawLineEx(points[i], points[(i + 1) % 10], 2.0f, outline);
    }
}

void UiKit::drawTriangleSafe(Vector2 a, Vector2 b, Vector2 c, Color color) {
    const float area = (b.x - a.x) * (c.y - a.y) -
                       (b.y - a.y) * (c.x - a.x);
    if (std::fabs(area) <= 0.000001f) {
        return;
    }
    if (area > 0.0f) {
        const Vector2 temporary = b;
        b = c;
        c = temporary;
    }
    DrawTriangle(a, b, c, color);
}

void UiKit::drawCheckIcon(Vector2 center, float size, Color color) const {
    DrawLineEx(Vector2{center.x - size * 0.5f, center.y},
               Vector2{center.x - size * 0.12f, center.y + size * 0.36f},
               3.0f, color);
    DrawLineEx(Vector2{center.x - size * 0.12f, center.y + size * 0.36f},
               Vector2{center.x + size * 0.54f, center.y - size * 0.42f},
               3.0f, color);
}

void UiKit::drawCrossIcon(Vector2 center, float size, Color color) const {
    DrawLineEx(Vector2{center.x - size * 0.4f, center.y - size * 0.4f},
               Vector2{center.x + size * 0.4f, center.y + size * 0.4f},
               3.0f, color);
    DrawLineEx(Vector2{center.x + size * 0.4f, center.y - size * 0.4f},
               Vector2{center.x - size * 0.4f, center.y + size * 0.4f},
               3.0f, color);
}

std::string UiKit::fitText(const std::string& text, float width, float size,
                           const GameFont& font) const {
    if (font.measureText(FR_UI, text, size) <= width) {
        return text;
    }
    std::string result = text;
    while (!result.empty() && font.measureText(FR_UI, result + "...", size) > width) {
        result.erase(result.size() - 1);
    }
    return result.empty() ? std::string() : result + "...";
}

Color UiKit::backgroundTop() { return Color{14, 22, 20, 255}; }
Color UiKit::backgroundBottom() { return Color{22, 34, 30, 255}; }
Color UiKit::panelColor() { return Color{29, 42, 35, 255}; }
Color UiKit::darkPanelColor() { return Color{22, 33, 29, 255}; }
Color UiKit::borderColor() { return Color{76, 101, 82, 255}; }
Color UiKit::goldColor() { return Color{231, 190, 103, 255}; }
Color UiKit::tealColor() { return Color{99, 185, 166, 255}; }
Color UiKit::coralColor() { return Color{220, 119, 99, 255}; }
Color UiKit::textColor() { return Color{242, 238, 220, 255}; }
Color UiKit::mutedColor() { return Color{164, 181, 164, 255}; }
Color UiKit::blueColor() { return Color{96, 150, 230, 255}; }
Color UiKit::greenColor() { return Color{110, 200, 120, 255}; }
Color UiKit::redColor() { return Color{225, 90, 80, 255}; }
