#pragma once

#include <string>

#include "constants.h"
#include "dynarray.h"

struct VertexView {
    int style;
    std::string tag;
    int group;
};

struct EdgeView {
    int style;
    std::string label;
    int mark;
};

struct ActionButton {
    int id;
    std::string label;
    std::string key;
    bool enabled;
};

struct PanelBlock {
    int type;
    std::string title;
    int columns;
    Vec<std::string> cells;
    Vec<int> cellStyle;
    int highlightRow;
};

struct Scene {
    Vec<VertexView> vertices;
    Vec<EdgeView> edges;
    Vec<ActionButton> buttons;
    Vec<PanelBlock> blocks;
    std::string title;
    std::string stageText;
    std::string prompt;
};
