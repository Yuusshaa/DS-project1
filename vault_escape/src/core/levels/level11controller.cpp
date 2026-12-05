#include "level11controller.h"

#include "level_scene_utils.h"

namespace {

bool hasNeighbour(const Graph& graph, int from, int to) {
    const Vec<AdjEntry>& entries = graph.adj(from);
    for (int i = 0; i < entries.size(); ++i) {
        if (entries[i].to == to) {
            return true;
        }
    }
    return false;
}

}

Level11Controller::Level11Controller() : LevelController(0) {
    restart();
}

void Level11Controller::restart() {
    graph_ = buildGraph11();
    question_ = 0;
    representation_ = ACT_TAB_LIST;
    selectedVertices_.clear();
    state_ = STATE_PLAYING;
    score_.configure(100, 20, false, 0);
    score_.reset();
    log_.clear();
    message_ = "Inspect the map and answer each representation question.";
}

void Level11Controller::clickVertex(int v) {
    if (!isPlaying()) {
        return;
    }
    if (question_ != 1 || v < 0 || v >= graph_.vertexCount()) {
        registerMistake("Select neighbours only for the Metro question.");
        return;
    }
    int at = selectedVertices_.indexOf(v);
    if (at == NONE) {
        selectedVertices_.push(v);
    } else {
        selectedVertices_.removeAt(at);
    }
}

void Level11Controller::clickEdge(int e) {
    if (!isPlaying()) {
        return;
    }
    int target = graph_.findEdge(2, 4);
    if (question_ != 2 || e != target) {
        registerMistake("Choose the fifth record in the edge list.");
        return;
    }
    completeQuestion("Selected edge e4, Metro-Mall.");
}

void Level11Controller::pressAction(int actionId) {
    if (!isPlaying()) {
        return;
    }
    if (actionId == ACT_TAB_LIST || actionId == ACT_TAB_MATRIX ||
        actionId == ACT_TAB_EDGES) {
        representation_ = actionId;
        return;
    }
    if (question_ == 1 && actionId == ACT_CONFIRM) {
        answerNeighbours();
        return;
    }
    if (question_ != 1 && actionId >= ACT_OPTION_0 &&
        actionId <= ACT_OPTION_3) {
        answerOption(actionId - ACT_OPTION_0);
        return;
    }
    registerMistake("Choose an answer for the current map question.");
}

bool Level11Controller::autoStep(bool) {
    if (!isPlaying()) {
        return false;
    }
    if (question_ == 1) {
        const Vec<AdjEntry>& entries = graph_.adj(2);
        selectedVertices_.clear();
        for (int i = 0; i < entries.size(); ++i) {
            selectedVertices_.push(entries[i].to);
        }
        answerNeighbours();
        return true;
    }
    if (question_ == 2) {
        clickEdge(graph_.findEdge(2, 4));
        return true;
    }
    pressAction(ACT_OPTION_0 + correctOption());
    return true;
}

void Level11Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 1.1 - Map the City";
    out.stageText = question_ < 7 ? fmt("Question %d/7", question_ + 1) :
                                    "Questions complete";
    out.prompt = question_ < 7 ? questionText() : message_;
    out.vertices.assign(graph_.vertexCount(),
                        VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        if (selectedVertices_.contains(v)) {
            out.vertices[v] = VertexView{ST_SELECTED, "selected", -1};
        }
    }
    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        const Edge& edge = graph_.edge(e);
        out.edges[e] = EdgeView{ST_NEUTRAL, fmt("%d", edge.weight), MARK_NONE};
    }

    out.buttons.push(ActionButton{ACT_TAB_LIST, "Adjacency list", "L", true});
    out.buttons.push(ActionButton{ACT_TAB_MATRIX, "Adjacency matrix", "M", true});
    out.buttons.push(ActionButton{ACT_TAB_EDGES, "Edge list", "E", true});
    if (question_ == 1) {
        out.buttons.push(ActionButton{ACT_CONFIRM, "Confirm neighbours", "Enter", true});
    } else if (question_ != 2 && question_ < 7) {
        for (int i = 0; i < 4; ++i) {
            out.buttons.push(ActionButton{ACT_OPTION_0 + i, optionText(i),
                                          fmt("%d", i + 1), true});
        }
    }
    addRepresentationBlock(out);
    addLogBlock(out, log_);
}

const Graph& Level11Controller::graph() const {
    return graph_;
}

std::string Level11Controller::referenceAnswer() const {
    IntList neighbours;
    const Vec<AdjEntry>& entries = graph_.adj(2);
    for (int i = 0; i < entries.size(); ++i) {
        neighbours.push(entries[i].to);
    }
    return fmt("Bank degree %d; Metro neighbours %s; edge e%d; Mall-to-Docks matrix %d/%d; "
               "Mall list length %d; matrix memory O(V^2); adjacency-list iteration O(deg).",
               graph_.degree(1), labelListToString(graph_, neighbours).c_str(),
               graph_.findEdge(2, 4), graph_.matrixEntry(4, 5),
               graph_.matrixEntry(5, 4), graph_.degree(4));
}

ValidationReport Level11Controller::finalValidation() const {
    ValidationReport report;
    const Vec<AdjEntry>& metro = graph_.adj(2);
    report.add("All seven map questions answered", question_ == 7);
    report.add("Bank degree matches the graph", graph_.degree(1) == 3);
    report.add("Metro has the expected three out-neighbours",
               metro.size() == 3 && hasNeighbour(graph_, 2, 0) &&
               hasNeighbour(graph_, 2, 1) && hasNeighbour(graph_, 2, 4));
    report.add("The fifth edge record is Metro-Mall",
               graph_.edge(4).from == 2 && graph_.edge(4).to == 4);
    report.add("Mall-to-Docks is one-way",
               graph_.matrixEntry(4, 5) == 1 &&
               graph_.matrixEntry(5, 4) == 0);
    report.add("Mall adjacency-list length matches the graph",
               graph_.degree(4) == 3);
    return report;
}

void Level11Controller::answerOption(int option) {
    if (option != correctOption()) {
        registerMistake("That option does not match the map question.");
        return;
    }
    completeQuestion(fmt("Answered question %d: %s", question_ + 1,
                          optionText(option).c_str()));
}

void Level11Controller::answerNeighbours() {
    bool correct = true;
    for (int i = 0; i < graph_.vertexCount(); ++i) {
        if (selectedVertices_.contains(i) != hasNeighbour(graph_, 2, i)) {
            correct = false;
        }
    }
    if (!correct) {
        registerMistake("Select exactly Vault, Bank, and Mall.");
        return;
    }
    completeQuestion(fmt("Metro neighbours: %s",
                         labelListToString(graph_, selectedVertices_).c_str()));
}

void Level11Controller::completeQuestion(const std::string& action) {
    registerCorrect(action);
    selectedVertices_.clear();
    ++question_;
    if (question_ == 7) {
        clearLevel(finalValidation().allPassed(), true);
    }
}

int Level11Controller::correctOption() const {
    if (question_ == 0) {
        return graph_.degree(1) == 3 ? 0 : NONE;
    }
    if (question_ == 3) {
        return graph_.matrixEntry(4, 5) == 1 &&
               graph_.matrixEntry(5, 4) == 0 ? 3 : NONE;
    }
    if (question_ == 4) {
        return graph_.degree(4) == 3 ? 0 : NONE;
    }
    if (question_ == 5) {
        return 1;
    }
    if (question_ == 6) {
        return 2;
    }
    return NONE;
}

std::string Level11Controller::questionText() const {
    if (question_ == 0) {
        return "What is the degree of Bank?";
    }
    if (question_ == 1) {
        return "Select all out-neighbours of Metro, then confirm.";
    }
    if (question_ == 2) {
        return "Click the street stored as record number 5 in the edge list.";
    }
    if (question_ == 3) {
        return "Which matrix statement correctly describes Mall to Docks?";
    }
    if (question_ == 4) {
        return "How many entries are in Mall's adjacency list?";
    }
    if (question_ == 5) {
        return "Which representation needs O(V^2) memory?";
    }
    return "Which representation iterates neighbours in O(deg)?";
}

std::string Level11Controller::optionText(int option) const {
    if (question_ == 0) {
        const int values[] = {graph_.degree(1), 4, 2, 5};
        return fmt("%d", values[option]);
    }
    if (question_ == 3) {
        const char* values[] = {
            "A[Docks][Mall]=1; A[Mall][Docks]=0",
            "A[Mall][Docks]=0; A[Docks][Mall]=1",
            "A[Mall][Docks]=1; A[Docks][Mall]=1",
            "A[Mall][Docks]=1; A[Docks][Mall]=0"
        };
        return values[option];
    }
    if (question_ == 4) {
        const int values[] = {graph_.degree(4), 2, 4, 5};
        return fmt("%d", values[option]);
    }
    if (question_ == 5) {
        const char* values[] = {"Adjacency list", "Adjacency matrix",
                                "Edge list", "None of these"};
        return values[option];
    }
    if (question_ == 6) {
        const char* values[] = {"Edge list", "Adjacency matrix",
                                "Adjacency list", "None of these"};
        return values[option];
    }
    return "";
}

void Level11Controller::addRepresentationBlock(Scene& out) const {
    if (representation_ == ACT_TAB_LIST) {
        PanelBlock block = makePanelBlock(PB_TABLE, "Adjacency list", 2);
        block.cells.push("Vertex");
        block.cells.push("Out-neighbours");
        for (int v = 0; v < graph_.vertexCount(); ++v) {
            block.cells.push(graph_.vertex(v).label);
            IntList neighbours;
            const Vec<AdjEntry>& entries = graph_.adj(v);
            for (int i = 0; i < entries.size(); ++i) {
                neighbours.push(entries[i].to);
            }
            block.cells.push(labelListToString(graph_, neighbours));
        }
        out.blocks.push(block);
        return;
    }
    if (representation_ == ACT_TAB_MATRIX) {
        PanelBlock block = makePanelBlock(PB_TABLE, "Weighted adjacency matrix", 
                                          graph_.vertexCount() + 1);
        block.cells.push("Vertex");
        for (int v = 0; v < graph_.vertexCount(); ++v) {
            block.cells.push(graph_.vertex(v).label);
        }
        for (int u = 0; u < graph_.vertexCount(); ++u) {
            block.cells.push(graph_.vertex(u).label);
            for (int v = 0; v < graph_.vertexCount(); ++v) {
                block.cells.push(graph_.matrixEntry(u, v)
                    ? fmt("%d", graph_.matrixWeight(u, v)) : "0");
            }
        }
        out.blocks.push(block);
        return;
    }
    PanelBlock block = makePanelBlock(PB_TABLE, "Edge list", 5);
    block.cells.push("Edge");
    block.cells.push("From");
    block.cells.push("To");
    block.cells.push("Weight");
    block.cells.push("Direction");
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        const Edge& edge = graph_.edge(e);
        block.cells.push(fmt("e%d", e));
        block.cells.push(graph_.vertex(edge.from).label);
        block.cells.push(graph_.vertex(edge.to).label);
        block.cells.push(fmt("%d", edge.weight));
        block.cells.push(edge.directed ? "directed" : "undirected");
    }
    out.blocks.push(block);
}
