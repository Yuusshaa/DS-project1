#pragma once

#include "GameFont.h"
#include "UiKit.h"

#include "../core/graph.h"
#include "../core/scene.h"

class Renderer {
public:
    Renderer(const GameFont& font, const UiKit& ui);

    void drawGraph(Rectangle panel, const Graph& graph,
                   const Scene& scene) const;
    void drawSceneFit(Rectangle panel, const Graph& graph,
                      const Scene& scene) const;
    int vertexAt(const Graph& graph, Rectangle panel, Vector2 point) const;
    int edgeAt(const Graph& graph, const Scene& scene, Rectangle panel,
               Vector2 point) const;

private:
    struct GraphTransform {
        float scale;
        float offsetX;
        float offsetY;
    };

    const GameFont& font_;
    const UiKit& ui_;

    GraphTransform graphTransform(const Graph& graph, Rectangle panel) const;
    Vector2 vertexCenter(const Graph& graph,
                         const GraphTransform& transform, int vertex) const;
};
