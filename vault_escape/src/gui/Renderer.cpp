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
    DrawTriangle(tip, add(base, scale(perpendicular, 5.0f)),
                 subtract(base, scale(perpendicular, 5.0f)), color);
    DrawLineEx(before, base, width, color);
}

std::string shortLabel(const std::string& label) {
    return label.size() <= 5 ? label : label.substr(0, 5);
}

}

Renderer::Renderer(const GameFont& font, const UiKit& ui)
    : font_(font), ui_(ui) {}

Vector2 Renderer::vertexCenter(const Graph& graph, Rectangle panel,
                               int vertex) const {
    const Vertex& point = graph.vertex(vertex);
    return Vector2{panel.x + 12.0f + point.x,
                   panel.y + 44.0f + point.y};
}

void Renderer::drawGraph(Rectangle panel, const Graph& graph,
                         const Scene& scene) const {
    ui_.drawPanel(panel, "CITY MAP", font_);
    if (panel.width >= 600.0f) {
        drawLegend(Rectangle{panel.x + 124.0f, panel.y + 9.0f,
                             panel.width - 136.0f, 28.0f});
    }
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
        Vector2 start = vertexCenter(graph, panel, edge.from);
        Vector2 end = vertexCenter(graph, panel, edge.to);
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
            float labelWidth = font_.measureText(label, 12.0f);
            Rectangle pill = Rectangle{pillCenter.x - labelWidth * 0.5f - 5.0f,
                pillCenter.y - 7.0f, labelWidth + 10.0f, 16.0f};
            DrawRectangleRounded(pill, 0.35f, 5, UiKit::darkPanelColor());
            font_.drawText(label, pill.x + 5.0f, pill.y + 1.0f, 12.0f,
                           UiKit::textColor());
        }
    }

    for (int v = 0; v < graph.vertexCount(); ++v) {
        const Vertex& vertex = graph.vertex(v);
        VertexView view = v < scene.vertices.size()
            ? scene.vertices[v] : VertexView{ST_NEUTRAL, "", -1};
        Vector2 center = vertexCenter(graph, panel, v);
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
        float labelWidth = font_.measureText(label, labelSize);
        font_.drawText(label, center.x - labelWidth * 0.5f,
                       center.y - 8.0f, labelSize, UiKit::textColor());
        if (!view.tag.empty()) {
            float tagWidth = font_.measureText(view.tag, 12.0f);
            font_.drawText(view.tag, center.x - tagWidth * 0.5f,
                           center.y + 31.0f, 12.0f, ring);
        }
    }
}

void Renderer::drawLegend(Rectangle rect) const {
    const int styles[] = {
        ST_NEUTRAL, ST_CURRENT, ST_FRONTIER, ST_VISITED,
        ST_ACCEPTED, ST_REJECTED, ST_SELECTED, ST_DIM
    };
    const char* labels[] = {
        "Neutral", "Current", "Frontier", "Visited",
        "Accepted", "Rejected", "Selected", "Dim"
    };
    float cellWidth = rect.width / 8.0f;
    for (int i = 0; i < 8; ++i) {
        float x = rect.x + static_cast<float>(i) * cellWidth;
        Vector2 center = Vector2{x + 8.0f, rect.y + rect.height * 0.5f};
        DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y),
                        6.0f, styleColor(styles[i]));
        if (styles[i] == ST_CURRENT) {
            DrawCircleLines(static_cast<int>(center.x), static_cast<int>(center.y),
                            8.0f, styleColor(styles[i]));
        } else if (styles[i] == ST_FRONTIER) {
            drawDashedCircle(center, 7.0f, 1.5f, styleColor(styles[i]));
        } else if (styles[i] == ST_VISITED) {
            DrawCircleV(Vector2{center.x + 3.0f, center.y + 3.0f}, 1.5f,
                        styleColor(styles[i]));
        } else if (styles[i] == ST_ACCEPTED) {
            ui_.drawCheckIcon(Vector2{center.x + 4.0f, center.y}, 7.0f,
                              styleColor(styles[i]));
        } else if (styles[i] == ST_REJECTED) {
            ui_.drawCrossIcon(Vector2{center.x + 4.0f, center.y}, 7.0f,
                              styleColor(styles[i]));
        } else if (styles[i] == ST_SELECTED) {
            DrawRectangleLines(static_cast<int>(center.x - 8.0f),
                               static_cast<int>(center.y - 8.0f), 16, 16,
                               styleColor(styles[i]));
        } else if (styles[i] == ST_DIM) {
            DrawCircleV(center, 4.0f, Fade(styleColor(styles[i]), 0.4f));
        }
        font_.drawText(labels[i], x + 17.0f, rect.y + 4.0f, 12.0f,
                       UiKit::mutedColor());
    }
}

int Renderer::vertexAt(const Graph& graph, Rectangle panel, Vector2 point) const {
    if (point.x < panel.x || point.x > panel.x + panel.width ||
        point.y < panel.y + 38.0f || point.y > panel.y + panel.height) {
        return NONE;
    }
    int closest = NONE;
    float closestDistance = VERTEX_RADIUS;
    for (int v = 0; v < graph.vertexCount(); ++v) {
        float distance = length(subtract(point, vertexCenter(graph, panel, v)));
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
    for (int v = 0; v < graph.vertexCount(); ++v) {
        if (length(subtract(point, vertexCenter(graph, panel, v))) <=
            VERTEX_RADIUS) {
            return NONE;
        }
    }
    int closest = NONE;
    float closestDistance = 10.0f;
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        Vector2 points[21];
        edgeCurve(graph, edge, vertexCenter(graph, panel, edge.from),
                  vertexCenter(graph, panel, edge.to), points);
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
