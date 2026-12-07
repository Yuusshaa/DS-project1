#include "StatePanel.h"

#include <string>

namespace {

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
    ui_.drawPanel(panel, "LIVE DATA", font_);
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
        if (block.type != PB_TEXT && block.type != PB_TABLE &&
            block.type != PB_CHIPS) {
            continue;
        }
        if (y >= bottom) {
            overflow = true;
            break;
        }
        if (block.type == PB_TEXT) {
            y += drawTextBlock(block, left, y, width);
        } else if (block.type == PB_TABLE) {
            y += drawTableBlock(block, left, y, width);
        } else {
            y += drawChipsBlock(block, left, y, width);
        }
        y += 8.0f;
        if (y > bottom) {
            overflow = true;
            break;
        }
    }
    if (overflow) {
        font_.drawText(FR_UI, "...", left + width - 26.0f, bottom - 20.0f, TS_SMALL,
                       UiKit::goldColor());
    }
    EndScissorMode();
}

float StatePanel::drawTextBlock(const PanelBlock& block, float x, float y,
                                float width) const {
    std::string line = block.title;
    if (!block.cells.empty()) {
        line += ": " + block.cells[0];
    }
    font_.drawText(FR_UI, ui_.fitText(line, width, TS_TAG, font_),
                   x, y, TS_TAG, UiKit::textColor());
    return 20.0f;
}

float StatePanel::drawTableBlock(const PanelBlock& block, float x, float y,
                                 float width) const {
    float startY = y;
    font_.drawText(FR_UI, block.title, x, y, TS_TAG, UiKit::goldColor());
    y += 20.0f;
    int columns = block.columns > 0 ? block.columns : 1;
    const bool residualNetwork = block.title == "Residual network" &&
        columns == 4;
    const float residualColumnRatios[] = {0.34f, 0.24f, 0.21f, 0.21f};
    float rowHeight = 20.0f;
    int rows = block.cells.size() / columns;
    for (int row = 0; row < rows; ++row) {
        bool header = row == 0;
        if (!header && block.highlightRow == row - 1) {
            DrawRectangleRounded(Rectangle{x, y, width, rowHeight - 1.0f},
                                 0.12f, 4, Fade(UiKit::goldColor(), 0.18f));
        }
        float columnX = x;
        for (int column = 0; column < columns; ++column) {
            int index = row * columns + column;
            Color color = header ? UiKit::goldColor() : UiKit::textColor();
            std::string cell = block.cells[index];
            const float columnWidth = residualNetwork
                ? width * residualColumnRatios[column]
                : width / static_cast<float>(columns);
            if (index < block.cellStyle.size()) {
                color = block.cellStyle[index] == ST_REJECTED ? UiKit::redColor() :
                        block.cellStyle[index] == ST_ACCEPTED ? UiKit::greenColor() :
                        block.cellStyle[index] == ST_CURRENT ? UiKit::goldColor() :
                        block.cellStyle[index] == ST_FRONTIER ? UiKit::blueColor() :
                        block.cellStyle[index] == ST_VISITED ? UiKit::tealColor() : color;
            } else if (!header) {
                cell = stripStylePrefix(cell, color);
            }
            if (residualNetwork && header && column == 2) {
                cell = "fwd";
            } else if (residualNetwork && header && column == 3) {
                cell = "back";
            }
            font_.drawText(FR_UI, ui_.fitText(cell, columnWidth - 6.0f,
                           TS_TAG, font_), columnX + 2.0f, y + 1.0f,
                           TS_TAG, color);
            columnX += columnWidth;
        }
        y += rowHeight;
    }
    return y - startY;
}
float StatePanel::drawChipsBlock(const PanelBlock& block, float x, float y,
                                 float width) const {
    float startY = y;
    font_.drawText(FR_UI, block.title, x, y, TS_TAG, UiKit::goldColor());
    y += 20.0f;
    float chipX = x;
    float rowHeight = 26.0f;
    int chipCount = 0;
    for (int c = 0; c < block.cells.size(); ++c) {
        std::string text = block.cells[c];
        float chipWidth = font_.measureText(FR_UI, text, TS_TAG) + 18.0f;
        if (chipWidth > width) {
            text = ui_.fitText(text, width - 16.0f, TS_TAG, font_);
            chipWidth = width;
        }
        if (chipX > x && chipX + chipWidth > x + width) {
            chipX = x;
            y += rowHeight;
        }
        Rectangle chip = Rectangle{chipX, y, chipWidth, 24.0f};
        DrawRectangleRounded(chip, 0.45f, 6, UiKit::darkPanelColor());
        DrawRectangleRoundedLines(chip, 0.45f, 6, UiKit::borderColor());
        font_.drawText(FR_UI, text, chipX + 9.0f, y + 3.0f, TS_TAG, UiKit::tealColor());
        chipX += chipWidth + 5.0f;
        ++chipCount;
    }
    if (chipCount == 0) {
        font_.drawText(FR_UI, "-", x, y, TS_TAG, UiKit::mutedColor());
        y += rowHeight;
    } else {
        y += rowHeight;
    }
    return y - startY;
}
