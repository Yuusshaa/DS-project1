#pragma once

#include "../levelcontroller.h"

inline PanelBlock makePanelBlock(int type, const std::string& title, int columns) {
    PanelBlock block;
    block.type = type;
    block.title = title;
    block.columns = columns;
    block.highlightRow = -1;
    return block;
}

inline void addTextBlock(Scene& scene, const std::string& title,
                         const std::string& text) {
    PanelBlock block = makePanelBlock(PB_TEXT, title, 1);
    block.cells.push(text);
    scene.blocks.push(block);
}

inline void addTableBlock(Scene& scene, const std::string& title, int columns,
                          const Vec<std::string>& cells, int highlightRow = -1) {
    PanelBlock block = makePanelBlock(PB_TABLE, title, columns);
    block.cells = cells;
    block.highlightRow = highlightRow;
    scene.blocks.push(block);
}

inline void addChipsBlock(Scene& scene, const std::string& title,
                          const IntList& values, const Graph& graph) {
    PanelBlock block = makePanelBlock(PB_CHIPS, title, 1);
    for (int i = 0; i < values.size(); ++i) {
        block.cells.push(graph.vertex(values[i]).label);
    }
    scene.blocks.push(block);
}

inline void addLogBlock(Scene& scene, const TraceLog& log, int limit = 8) {
    PanelBlock block = makePanelBlock(PB_LOG, "Algorithm log", 1);
    int start = log.size() > limit ? log.size() - limit : 0;
    for (int i = start; i < log.size(); ++i) {
        block.cells.push(log.line(i));
    }
    scene.blocks.push(block);
}

inline void appendVertexTableRow(Vec<std::string>& cells, const Graph& graph,
                                 int vertex, const std::string& value,
                                 const std::string& state) {
    cells.push(graph.vertex(vertex).label);
    cells.push(value);
    cells.push(state);
}

inline void appendEdgeTableRow(Vec<std::string>& cells, const Graph& graph,
                               int edgeId, const std::string& status) {
    const Edge& edge = graph.edge(edgeId);
    cells.push(fmt("%d", edgeId));
    cells.push(fmt("%d", edge.weight));
    cells.push(fmt("%s-%s", graph.vertex(edge.from).label.c_str(),
                   graph.vertex(edge.to).label.c_str()));
    cells.push(status);
}

inline std::string routeLabels(const Graph& graph, const IntList& path) {
    std::string result;
    for (int i = 0; i < path.size(); ++i) {
        if (i > 0) {
            result += " -> ";
        }
        result += graph.vertex(path[i]).label;
    }
    return result;
}
