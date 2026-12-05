#pragma once

#include "GameFont.h"
#include "UiKit.h"

#include "../core/scene.h"

class StatePanel {
public:
    StatePanel(const GameFont& font, const UiKit& ui);
    void draw(Rectangle panel, const Scene& scene) const;

private:
    const GameFont& font_;
    const UiKit& ui_;

    float drawTextBlock(const PanelBlock& block, float x, float y,
                        float width) const;
    float drawTableBlock(const PanelBlock& block, float x, float y,
                         float width) const;
    float drawChipsBlock(const PanelBlock& block, float x, float y,
                         float width) const;
    float drawLogBlock(const PanelBlock& block, float x, float y,
                       float width) const;
};
