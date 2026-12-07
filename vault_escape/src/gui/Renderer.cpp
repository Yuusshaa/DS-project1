#include "Renderer.h"

#include <cmath>

namespace {

const float VERTEX_RADIUS = 30.0f;
const float PI_VALUE = 3.14159265358979323846f;

Color paletteColor(int group) {
    static const Color palette[] = {
        {69, 117, 104, 255}, {81, 103, 151, 255}, {145, 105, 68, 255},
        {121, 82, 133, 255}, {63, 124, 145, 255}, {143, 87, 83, 255}
    };
    return palette[group % 6];
}

Color styleColor(int style) {
    switch (style) {
    case ST_CURRENT: return UiKit::goldColor();
    case ST_FRONTIER: return UiKit::blueColor();
    case ST_VISITED: return UiKit::tealColor();
    case ST_ACCEPTED: return UiKit::greenColor();
    case ST_REJECTED: return UiKit::redColor();
    case ST_SELECTED: return UiKit::textColor();
    case ST_DIM: return Color{106, 116, 108, 255};
    default: return UiKit::mutedColor();
    }
}

Vector2 add(Vector2 left, Vector2 right) {
    return Vector2{left.x + right.x, left.y + right.y};
}

Vector2 subtract(Vector2 left, Vector2 right) {
    return Vector2{left.x - right.x, left.y - right.y};
}

Vector2 scale(Vector2 value, float amount) {
    return Vector2{value.x * amount, value.y * amount};
}

float length(Vector2 value) {
    return std::sqrt(value.x * value.x + value.y * value.y);
}

Vector2 quadraticPoint(Vector2 start, Vector2 control, Vector2 end, float t) {
    float inverse = 1.0f - t;
    return Vector2{
        inverse * inverse * start.x + 2.0f * inverse * t * control.x +
            t * t * end.x,
        inverse * inverse * start.y + 2.0f * inverse * t * control.y +
            t * t * end.y
    };
}

bool hasReverseDirectedEdge(const Graph& graph, const Edge& edge) {
    if (!edge.directed) {
        return false;
    }
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& other = graph.edge(e);
        if (other.directed && other.from == edge.to && other.to == edge.from) {
            return true;
        }
    }
    return false;
}

void edgeCurve(const Graph& graph, const Edge& edge, Vector2 start, Vector2 end,
               Vector2 points[21]) {
    Vector2 centerDelta = subtract(end, start);
    float centerDistance = length(centerDelta);
    if (centerDistance > 0.0f) {
        Vector2 direction = scale(centerDelta, 1.0f / centerDistance);
        start = add(start, scale(direction, VERTEX_RADIUS + 2.0f));
        end = subtract(end, scale(direction, VERTEX_RADIUS + 2.0f));
    }
    Vector2 delta = subtract(end, start);
    float distance = length(delta);
    Vector2 perpendicular = distance > 0.0f
        ? Vector2{-delta.y / distance, delta.x / distance}
        : Vector2{0.0f, 0.0f};
    float offset = hasReverseDirectedEdge(graph, edge) ? 12.0f : 0.0f;
    Vector2 control = add(scale(add(start, end), 0.5f),
                          scale(perpendicular, offset));
    for (int i = 0; i <= 20; ++i) {
        float t = static_cast<float>(i) / 20.0f;
        points[i] = quadraticPoint(start, control, end, t);
    }
}

float pointSegmentDistance(Vector2 point, Vector2 start, Vector2 end) {
    Vector2 segment = subtract(end, start);
    float denominator = segment.x * segment.x + segment.y * segment.y;
    if (denominator <= 0.0f) {
        return length(subtract(point, start));
    }
    Vector2 relative = subtract(point, start);
    float t = (relative.x * segment.x + relative.y * segment.y) / denominator;
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    return length(subtract(point, add(start, scale(segment, t))));
}

void drawDashedCircle(Vector2 center, float radius, float thickness, Color color) {
    for (int segment = 0; segment < 16; ++segment) {
        float startAngle = static_cast<float>(segment) * 2.0f * PI_VALUE / 16.0f;
        float endAngle = startAngle + 0.20f;
        Vector2 start = Vector2{center.x + std::cos(startAngle) * radius,
                                center.y + std::sin(startAngle) * radius};
        Vector2 end = Vector2{center.x + std::cos(endAngle) * radius,
                              center.y + std::sin(endAngle) * radius};
        DrawLineEx(start, end, thickness, color);
    }
}

void drawNodeRing(Vector2 center, int style, Color color) {
    if (style == ST_FRONTIER) {
        drawDashedCircle(center, VERTEX_RADIUS + 2.0f, 3.0f, color);
    } else if (style == ST_CURRENT) {
        DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y),
                        VERTEX_RADIUS + 3.0f, color);
        DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y),
                        VERTEX_RADIUS + 7.0f, color);
    } else {
        DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y),
                        VERTEX_RADIUS, color);
    }
}

void drawArrow(Vector2 before, Vector2 tip, Color color, float width) {
    Vector2 direction = subtract(tip, before);
    float distance = length(direction);
    if (distance <= 0.0f) {
        return;
    }
    direction = scale(direction, 1.0f / distance);
    Vector2 perpendicular = Vector2{-direction.y, direction.x};
    Vector2 base = subtract(tip, scale(direction, 11.0f));
    UiKit::drawTriangleSafe(tip, add(base, scale(perpendicular, 5.0f)),
                            subtract(base, scale(perpendicular, 5.0f)), color);
    DrawLineEx(before, base, width, color);
}

std::string shortLabel(const std::string& label) {
    return label.size() <= 5 ? label : label.substr(0, 5);
}

}

Renderer::Renderer(const GameFont& font, const UiKit& ui)
    : font_(font), ui_(ui) {}

Renderer::GraphTransform Renderer::graphTransform(
    const Graph& graph, Rectangle panel) const {
    GraphTransform transform = {1.0f, 0.0f, 0.0f};
    if (graph.vertexCount() <= 0) {
        return transform;
    }

    float minX = graph.vertex(0).x;
    float maxX = minX;
    float minY = graph.vertex(0).y;
    float maxY = minY;
    for (int vertex = 1; vertex < graph.vertexCount(); ++vertex) {
        const Vertex& point = graph.vertex(vertex);
        minX = point.x < minX ? point.x : minX;
        maxX = point.x > maxX ? point.x : maxX;
        minY = point.y < minY ? point.y : minY;
        maxY = point.y > maxY ? point.y : maxY;
    }

    const float margin = VERTEX_RADIUS + 8.0f;
    const float left = panel.x + margin;
    const float right = panel.x + panel.width - margin;
    const float top = panel.y + 42.0f + margin;
    const float bottom = panel.y + panel.height - margin;
    const float rangeX = maxX > minX ? maxX - minX : 1.0f;
    const float rangeY = maxY > minY ? maxY - minY : 1.0f;
    const float scaleX = (right - left) / rangeX;
    const float scaleY = (bottom - top) / rangeY;
    transform.scale = scaleX < scaleY ? scaleX : scaleY;
    const float drawnWidth = rangeX * transform.scale;
    const float drawnHeight = rangeY * transform.scale;
    transform.offsetX = left + (right - left - drawnWidth) * 0.5f -
                        minX * transform.scale;
    transform.offsetY = top + (bottom - top - drawnHeight) * 0.5f -
                        minY * transform.scale;
    return transform;
}

Vector2 Renderer::vertexCenter(const Graph& graph,
                               const GraphTransform& transform,
                               int vertex) const {
    const Vertex& point = graph.vertex(vertex);
    return Vector2{transform.offsetX + point.x * transform.scale,
                   transform.offsetY + point.y * transform.scale};
}

void Renderer::drawGraph(Rectangle panel, const Graph& graph,
                         const Scene& scene) const {
    ui_.drawPanel(panel, "CITY MAP", font_);
    const GraphTransform transform = graphTransform(graph, panel);
    bool weighted = false;
    for (int e = 0; e < graph.edgeCount(); ++e) {
        if (graph.edge(e).weight != 1) {
            weighted = true;
            break;
        }
    }

    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        EdgeView view = e < scene.edges.size()
            ? scene.edges[e] : EdgeView{ST_NEUTRAL, "", MARK_NONE};
        Vector2 start = vertexCenter(graph, transform, edge.from);
        Vector2 end = vertexCenter(graph, transform, edge.to);
        Vector2 points[21];
        edgeCurve(graph, edge, start, end, points);
        Color color = styleColor(view.style);
        float width = view.style == ST_CURRENT ? 5.0f : 3.0f;
        if (view.style == ST_DIM) {
            color = Fade(color, 0.35f);
        }
        bool dashed = view.style == ST_FRONTIER || view.style == ST_REJECTED;
        for (int i = 0; i < 20; ++i) {
            if (!dashed || i % 2 == 0) {
                DrawLineEx(points[i], points[i + 1], width, color);
            }
        }
        if (edge.directed) {
            drawArrow(points[19], points[20], color, width);
        }
        Vector2 midpoint = points[10];
        if (view.style == ST_ACCEPTED || view.mark == MARK_CHECK) {
            ui_.drawCheckIcon(Vector2{midpoint.x + 13.0f, midpoint.y - 7.0f},
                              14.0f, UiKit::greenColor());
        } else if (view.style == ST_REJECTED || view.mark == MARK_CROSS) {
            ui_.drawCrossIcon(Vector2{midpoint.x + 13.0f, midpoint.y - 7.0f},
                              13.0f, UiKit::redColor());
        } else if (view.mark == MARK_STAR) {
            DrawCircleV(Vector2{midpoint.x + 12.0f, midpoint.y - 6.0f},
                        4.0f, UiKit::goldColor());
        }

        std::string label = view.label;
        if (label.empty() && weighted) {
            label = std::to_string(edge.weight);
        }
        if (!label.empty()) {
            Vector2 pillCenter = Vector2{midpoint.x, midpoint.y - 12.0f};
            float labelWidth = font_.measureText(FR_UI, label, TS_TAG);
            Rectangle pill = Rectangle{pillCenter.x - labelWidth * 0.5f - 5.0f,
                pillCenter.y - 7.0f, labelWidth + 10.0f, 16.0f};
            DrawRectangleRounded(pill, 0.35f, 5, UiKit::darkPanelColor());
            font_.drawText(FR_UI, label, pill.x + 5.0f, pill.y + 1.0f, TS_TAG,
                           UiKit::textColor());
        }
    }

    for (int v = 0; v < graph.vertexCount(); ++v) {
        const Vertex& vertex = graph.vertex(v);
        VertexView view = v < scene.vertices.size()
            ? scene.vertices[v] : VertexView{ST_NEUTRAL, "", -1};
        Vector2 center = vertexCenter(graph, transform, v);
        Color fill = view.group >= 0 ? paletteColor(view.group)
                                     : UiKit::darkPanelColor();
        Color ring = styleColor(view.style);
        if (view.style == ST_DIM) {
            fill = Fade(fill, 0.42f);
            ring = Fade(ring, 0.45f);
        }
        DrawCircleV(center, VERTEX_RADIUS, fill);
        drawNodeRing(center, view.style, ring);
        if (view.style == ST_VISITED) {
            DrawCircleV(Vector2{center.x + 18.0f, center.y + 17.0f},
                        3.0f, UiKit::tealColor());
        } else if (view.style == ST_SELECTED) {
            float side = VERTEX_RADIUS + 6.0f;
            const float lengthValue = 9.0f;
            Vector2 corners[4] = {
                {center.x - side, center.y - side},
                {center.x + side, center.y - side},
                {center.x + side, center.y + side},
                {center.x - side, center.y + side}
            };
            for (int i = 0; i < 4; ++i) {
                float xDirection = i == 0 || i == 3 ? 1.0f : -1.0f;
                float yDirection = i == 0 || i == 1 ? 1.0f : -1.0f;
                Vector2 horizontal = Vector2{xDirection * lengthValue, 0.0f};
                Vector2 vertical = Vector2{0.0f, yDirection * lengthValue};
                DrawLineEx(corners[i], add(corners[i], horizontal), 2.0f,
                           UiKit::textColor());
                DrawLineEx(corners[i], add(corners[i],
                    vertical), 2.0f,
                    UiKit::textColor());
            }
        }
        if (view.style == ST_ACCEPTED) {
            ui_.drawCheckIcon(Vector2{center.x + 22.0f, center.y - 20.0f},
                              14.0f, UiKit::greenColor());
        } else if (view.style == ST_REJECTED) {
            ui_.drawCrossIcon(Vector2{center.x + 22.0f, center.y - 20.0f},
                              13.0f, UiKit::redColor());
        }
        std::string label = shortLabel(vertex.label);
        float labelSize = label.size() > 4 ? 12.0f : 14.0f;
        float labelWidth = font_.measureText(FR_UI, label, labelSize);
        font_.drawText(FR_UI, label, center.x - labelWidth * 0.5f,
                       center.y - 8.0f, labelSize, UiKit::textColor());
        if (!view.tag.empty()) {
            float tagWidth = font_.measureText(FR_UI, view.tag, TS_TAG);
            font_.drawText(FR_UI, view.tag, center.x - tagWidth * 0.5f,
                           center.y + 31.0f, TS_TAG, ring);
        }
    }
}

void Renderer::drawSceneFit(Rectangle panel, const Graph& graph,
                            const Scene& scene) const {
    ui_.drawPanel(panel, "CITY MAP", font_);
    if (graph.vertexCount() <= 0) {
        return;
    }

    float minX = graph.vertex(0).x;
    float maxX = minX;
    float minY = graph.vertex(0).y;
    float maxY = minY;
    for (int v = 1; v < graph.vertexCount(); ++v) {
        const Vertex& vertex = graph.vertex(v);
        minX = vertex.x < minX ? vertex.x : minX;
        maxX = vertex.x > maxX ? vertex.x : maxX;
        minY = vertex.y < minY ? vertex.y : minY;
        maxY = vertex.y > maxY ? vertex.y : maxY;
    }

    const Rectangle bounds = {
        panel.x + 12.0f, panel.y + 42.0f,
        panel.width - 24.0f, panel.height - 52.0f
    };
    const float rangeX = maxX - minX > 0.0f ? maxX - minX : 1.0f;
    const float rangeY = maxY - minY > 0.0f ? maxY - minY : 1.0f;
    float zoomX = (bounds.width - 32.0f) / rangeX;
    float zoomY = (bounds.height - 32.0f) / rangeY;
    const float zoom = zoomX < zoomY ? zoomX : zoomY;
    const float drawnWidth = rangeX * zoom;
    const float drawnHeight = rangeY * zoom;
    const float offsetX = bounds.x + (bounds.width - drawnWidth) * 0.5f;
    const float offsetY = bounds.y + (bounds.height - drawnHeight) * 0.5f;
    const auto fitVertex = [minX, minY, zoom, offsetX, offsetY](
        const Vertex& vertex) {
        return Vector2{offsetX + (vertex.x - minX) * zoom,
                       offsetY + (vertex.y - minY) * zoom};
    };

    BeginScissorMode(static_cast<int>(bounds.x), static_cast<int>(bounds.y),
                     static_cast<int>(bounds.width),
                     static_cast<int>(bounds.height));
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        const EdgeView view = e < scene.edges.size()
            ? scene.edges[e] : EdgeView{ST_NEUTRAL, "", MARK_NONE};
        const Vector2 start = fitVertex(graph.vertex(edge.from));
        const Vector2 end = fitVertex(graph.vertex(edge.to));
        Vector2 direction = subtract(end, start);
        const float distance = length(direction);
        if (distance <= 0.0f) {
            continue;
        }
        direction = scale(direction, 1.0f / distance);
        const Vector2 clippedStart = add(start, scale(direction, 13.0f));
        const Vector2 clippedEnd = subtract(end, scale(direction, 13.0f));
        Color color = styleColor(view.style);
        if (view.style == ST_DIM) {
            color = Fade(color, 0.4f);
        }
        DrawLineEx(clippedStart, clippedEnd,
                   view.style == ST_CURRENT ? 3.0f : 2.0f, color);
        if (edge.directed) {
            drawArrow(clippedStart, clippedEnd, color, 2.0f);
        }
        if (!view.label.empty()) {
            const Vector2 midpoint = scale(add(start, end), 0.5f);
            font_.drawTextCentered(FR_MONO, view.label,
                Rectangle{midpoint.x - 26.0f, midpoint.y - 12.0f,
                          52.0f, 20.0f},
                TS_WEIGHT, UiKit::textColor());
        }
    }

    for (int v = 0; v < graph.vertexCount(); ++v) {
        const Vertex& vertex = graph.vertex(v);
        const VertexView view = v < scene.vertices.size()
            ? scene.vertices[v] : VertexView{ST_NEUTRAL, "", -1};
        const Vector2 center = fitVertex(vertex);
        Color fill = view.group >= 0 ? paletteColor(view.group)
                                     : UiKit::darkPanelColor();
        Color ring = styleColor(view.style);
        if (view.style == ST_DIM) {
            fill = Fade(fill, 0.42f);
            ring = Fade(ring, 0.45f);
        }
        DrawCircleV(center, 13.0f, fill);
        DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y),
                        13.0f, ring);
        font_.drawTextCentered(FR_UI, shortLabel(vertex.label),
            Rectangle{center.x - 13.0f, center.y - 10.0f, 26.0f, 20.0f},
            TS_TAG, UiKit::textColor());
    }
    EndScissorMode();
}

int Renderer::vertexAt(const Graph& graph, Rectangle panel,
                       Vector2 point) const {
    if (point.x < panel.x || point.x > panel.x + panel.width ||
        point.y < panel.y + 38.0f || point.y > panel.y + panel.height) {
        return NONE;
    }
    const GraphTransform transform = graphTransform(graph, panel);
    int closest = NONE;
    float closestDistance = VERTEX_RADIUS;
    for (int v = 0; v < graph.vertexCount(); ++v) {
        float distance = length(subtract(point,
                                         vertexCenter(graph, transform, v)));
        if (distance <= closestDistance) {
            closest = v;
            closestDistance = distance;
        }
    }
    return closest;
}

int Renderer::edgeAt(const Graph& graph, const Scene& scene, Rectangle panel,
                     Vector2 point) const {
    if (point.x < panel.x || point.x > panel.x + panel.width ||
        point.y < panel.y + 38.0f || point.y > panel.y + panel.height) {
        return NONE;
    }
    const GraphTransform transform = graphTransform(graph, panel);
    for (int v = 0; v < graph.vertexCount(); ++v) {
        if (length(subtract(point, vertexCenter(graph, transform, v))) <=
            VERTEX_RADIUS) {
            return NONE;
        }
    }
    int closest = NONE;
    float closestDistance = 10.0f;
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        Vector2 points[21];
        edgeCurve(graph, edge, vertexCenter(graph, transform, edge.from),
                  vertexCenter(graph, transform, edge.to), points);
        for (int i = 0; i < 20; ++i) {
            float distance = pointSegmentDistance(point, points[i], points[i + 1]);
            if (distance <= closestDistance) {
                closest = e;
                closestDistance = distance;
            }
        }
    }
    (void)scene;
    return closest;
}
