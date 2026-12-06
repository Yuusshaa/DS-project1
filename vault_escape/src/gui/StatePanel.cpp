#include "StatePanel.h"

#include <string>

namespace {

std::string wrapLine(const std::string& text, float width, float size,
                     const GameFont& font, int& offset) {
    while (offset < static_cast<int>(text.size()) && text[offset] == ' ') {
        ++offset;
    }
    int start = offset;
    int lastSpace = -1;
    while (offset < static_cast<int>(text.size())) {
        if (text[offset] == ' ') {
            lastSpace = offset;
        }
        std::string candidate = text.substr(static_cast<unsigned int>(start),
                                            static_cast<unsigned int>(offset - start + 1));
        if (font.measureText(candidate, size) > width && offset > start) {
            if (lastSpace >= start) {
                offset = lastSpace + 1;
                return text.substr(static_cast<unsigned int>(start),
                                   static_cast<unsigned int>(lastSpace - start));
            }
            return text.substr(static_cast<unsigned int>(start),
                               static_cast<unsigned int>(offset - start));
        }
        ++offset;
    }
    std::string line = text.substr(static_cast<unsigned int>(start));
    offset = static_cast<int>(text.size());
    return line;
}

std::string stripStylePrefix(const std::string& text, Color& color) {
    if (!text.empty() && text[0] == '*') {
        color = UiKit::tealColor();
        return text.substr(1);
    }
    if (!text.empty() && text[0] == '!') {
        color = UiKit::redColor();
        return text.substr(1);
    }
    if (!text.empty() && text[0] == '>') {
        color = UiKit::goldColor();
        return text.substr(1);
    }
    color = UiKit::textColor();
    return text;
}

}

StatePanel::StatePanel(const GameFont& font, const UiKit& ui)
    : font_(font), ui_(ui) {}

void StatePanel::draw(Rectangle panel, const Scene& scene) const {
    ui_.drawPanel(panel, "STATE", font_);
    float left = panel.x + 12.0f;
    float top = panel.y + 42.0f;
    float width = panel.width - 24.0f;
    float bottom = panel.y + panel.height - 10.0f;
    BeginScissorMode(static_cast<int>(left), static_cast<int>(top),
                     static_cast<int>(width), static_cast<int>(bottom - top));
    float y = top;
    bool overflow = false;
    for (int i = 0; i < scene.blocks.size(); ++i) {
        const PanelBlock& block = scene.blocks[i];
        if (y >= bottom) {
            overflow = true;
            break;
        }
        if (block.type == PB_TEXT) {
            y += drawTextBlock(block, left, y, width);
        } else if (block.type == PB_TABLE) {
            y += drawTableBlock(block, left, y, width);
        } else if (block.type == PB_CHIPS) {
            y += drawChipsBlock(block, left, y, width);
        } else if (block.type == PB_LOG) {
            y += drawLogBlock(block, left, y, width);
        }
        y += 8.0f;
        if (y > bottom) {
            overflow = true;
            break;
        }
    }
    if (overflow) {
        font_.drawText("...", left + width - 26.0f, bottom - 18.0f, 16.0f,
                       UiKit::goldColor());
    }
    EndScissorMode();
}

float StatePanel::drawTextBlock(const PanelBlock& block, float x, float y,
                                float width) const {
    float startY = y;
    font_.drawText(block.title, x, y, 14.0f, UiKit::goldColor());
    y += 19.0f;
    float lineHeight = 16.0f;
    for (int c = 0; c < block.cells.size(); ++c) {
        const std::string& text = block.cells[c];
        int offset = 0;
        while (offset < static_cast<int>(text.size())) {
            std::string line = wrapLine(text, width, 12.0f, font_, offset);
            if (line.empty() && offset < static_cast<int>(text.size())) {
                ++offset;
            } else {
                font_.drawText(line, x, y, 12.0f, UiKit::textColor());
                y += lineHeight;
            }
        }
        if (text.empty()) {
            y += lineHeight;
        }
    }
    return y - startY;
}

float StatePanel::drawTableBlock(const PanelBlock& block, float x, float y,
                                 float width) const {
    float startY = y;
    font_.drawText(block.title, x, y, 14.0f, UiKit::goldColor());
    y += 19.0f;
    int columns = block.columns > 0 ? block.columns : 1;
    float columnWidth = width / static_cast<float>(columns);
    float rowHeight = 18.0f;
    int rows = block.cells.size() / columns;
    for (int row = 0; row < rows; ++row) {
        bool header = row == 0;
        if (!header && block.highlightRow == row - 1) {
            DrawRectangleRounded(Rectangle{x, y, width, rowHeight - 1.0f},
                                 0.12f, 4, Fade(UiKit::goldColor(), 0.18f));
        }
        for (int column = 0; column < columns; ++column) {
            int index = row * columns + column;
            Color color = header ? UiKit::goldColor() : UiKit::textColor();
            std::string cell = block.cells[index];
            if (index < block.cellStyle.size()) {
                color = block.cellStyle[index] == ST_REJECTED ? UiKit::redColor() :
                        block.cellStyle[index] == ST_ACCEPTED ? UiKit::greenColor() :
                        block.cellStyle[index] == ST_CURRENT ? UiKit::goldColor() :
                        block.cellStyle[index] == ST_FRONTIER ? UiKit::blueColor() :
                        block.cellStyle[index] == ST_VISITED ? UiKit::tealColor() : color;
            } else if (!header) {
                cell = stripStylePrefix(cell, color);
            }
            font_.drawText(ui_.fitText(cell, columnWidth - 6.0f, 12.0f, font_),
                           x + static_cast<float>(column) * columnWidth + 2.0f,
                           y + 2.0f, 12.0f, color);
        }
        y += rowHeight;
    }
    return y - startY;
}

float StatePanel::drawChipsBlock(const PanelBlock& block, float x, float y,
                                 float width) const {
    float startY = y;
    font_.drawText(block.title, x, y, 14.0f, UiKit::goldColor());
    y += 20.0f;
    float chipX = x;
    float rowHeight = 24.0f;
    int chipCount = 0;
    for (int c = 0; c < block.cells.size(); ++c) {
        std::string text = block.cells[c];
        float chipWidth = font_.measureText(text, 12.0f) + 18.0f;
        if (chipWidth > width) {
            text = ui_.fitText(text, width - 16.0f, 12.0f, font_);
            chipWidth = width;
        }
        if (chipX > x && chipX + chipWidth > x + width) {
            chipX = x;
            y += rowHeight;
        }
        Rectangle chip = Rectangle{chipX, y, chipWidth, 22.0f};
        DrawRectangleRounded(chip, 0.45f, 6, UiKit::darkPanelColor());
        DrawRectangleRoundedLines(chip, 0.45f, 6, UiKit::borderColor());
        font_.drawText(text, chipX + 9.0f, y + 5.0f, 12.0f, UiKit::tealColor());
        chipX += chipWidth + 5.0f;
        ++chipCount;
    }
    if (chipCount == 0) {
        font_.drawText("-", x, y, 12.0f, UiKit::mutedColor());
        y += rowHeight;
    } else {
        y += rowHeight;
    }
    return y - startY;
}

float StatePanel::drawLogBlock(const PanelBlock& block, float x, float y,
                               float width) const {
    float startY = y;
    font_.drawText(block.title, x, y, 14.0f, UiKit::goldColor());
    y += 19.0f;
    int start = block.cells.size() > 6 ? block.cells.size() - 6 : 0;
    for (int i = start; i < block.cells.size(); ++i) {
        std::string line = ui_.fitText(block.cells[i], width, 12.0f, font_);
        Color color = i == block.cells.size() - 1 ? UiKit::tealColor()
                                                  : UiKit::mutedColor();
        font_.drawText(line, x, y, 12.0f, color);
        y += 16.0f;
    }
    return y - startY;
}
