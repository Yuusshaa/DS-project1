#include "UiKit.h"

#include <cmath>

UiKit::UiKit() : canvas_{}, ready_(false) {}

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

void UiKit::drawPanel(Rectangle rect, const std::string& title,
                      const GameFont& font) const {
    DrawRectangleRounded(rect, 0.025f, 8, panelColor());
    DrawRectangleRoundedLines(rect, 0.025f, 8, borderColor());
    font.drawText(fitText(title, rect.width - 28.0f, 20.0f, font),
                  rect.x + 14.0f, rect.y + 12.0f, 20.0f, goldColor());
}

void UiKit::drawButton(Rectangle rect, const std::string& label, bool enabled,
                       bool hovered, const std::string& key,
                       const GameFont& font) const {
    Color fill = enabled ? darkPanelColor() : Color{35, 40, 37, 255};
    Color border = enabled ? borderColor() : Color{64, 69, 65, 255};
    if (enabled && hovered) {
        fill = Color{51, 69, 58, 255};
        border = goldColor();
    }
    DrawRectangleRounded(rect, 0.16f, 8, fill);
    DrawRectangleRoundedLines(rect, 0.16f, 8, border);
    const bool compact = rect.height < 44.0f;
    const float labelSize = compact ? 14.0f : 17.0f;
    const float keySize = compact ? 12.0f : 13.0f;
    const float labelX = rect.x + 14.0f;
    const float keyWidth = key.empty() ? 0.0f : font.measureText(key, keySize);
    const float labelWidth = rect.width - 30.0f -
        (key.empty() ? 0.0f : keyWidth + 14.0f);
    Color labelColor = enabled ? textColor() : mutedColor();
    const float labelY = compact
        ? rect.y + (rect.height - labelSize) * 0.5f : rect.y + 9.0f;
    font.drawText(fitText(label, labelWidth, labelSize, font),
                  labelX, labelY, labelSize, labelColor);
    if (!key.empty()) {
        const float keyY = compact
            ? rect.y + (rect.height - keySize) * 0.5f
            : rect.y + rect.height - 19.0f;
        font.drawText(key, rect.x + rect.width - keyWidth - 12.0f,
                      keyY, keySize,
                      enabled ? tealColor() : mutedColor());
    }
}

void UiKit::drawHeatMeter(Rectangle rect, int heat, int capacity,
                          const GameFont& font) const {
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
    font.drawText(fitText(std::to_string(heat) + " / " +
                  std::to_string(capacity) + " heat", rect.width - 16.0f,
                  14.0f, font), rect.x + 8.0f,
                  rect.y + 6.0f, 14.0f, textColor());
}

void UiKit::drawStars(int cx, int cy, int stars, float size) const {
    for (int i = 0; i < 3; ++i) {
        Vector2 points[10];
        float centerX = static_cast<float>(cx) +
                        (static_cast<float>(i) - 1.0f) * size * 2.4f;
        for (int p = 0; p < 10; ++p) {
            float angle = -PI * 0.5f + static_cast<float>(p) * PI / 5.0f;
            float radius = p % 2 == 0 ? size : size * 0.46f;
            points[p] = Vector2{centerX + std::cos(angle) * radius,
                                static_cast<float>(cy) + std::sin(angle) * radius};
        }
        Color color = i < stars ? goldColor() : Color{74, 81, 72, 255};
        for (int p = 1; p < 9; p += 2) {
            DrawTriangle(points[0], points[p], points[p + 1], color);
        }
        DrawTriangle(points[0], points[9], points[1], color);
    }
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
    if (font.measureText(text, size) <= width) {
        return text;
    }
    std::string result = text;
    while (!result.empty() && font.measureText(result + "...", size) > width) {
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
