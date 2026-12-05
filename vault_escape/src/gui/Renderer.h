#pragma once

#include "GameFont.h"
#include "UiKit.h"

#include "../core/graph.h"
#include "../core/scene.h"

class Renderer {
public:
    Renderer(const GameFont& font, const UiKit& ui);

    void drawGraph(Rectangle panel, const Graph& graph, const Scene& scene) const;
    void drawLegend(Rectangle rect) const;
    int vertexAt(const Graph& graph, Rectangle panel, Vector2 point) const;
    int edgeAt(const Graph& graph, const Scene& scene, Rectangle panel,
               Vector2 point) const;

private:
    const GameFont& font_;
    const UiKit& ui_;

    Vector2 vertexCenter(const Graph& graph, Rectangle panel, int vertex) const;
};
