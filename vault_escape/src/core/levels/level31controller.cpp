#include "level31controller.h"

#include "level_scene_utils.h"

Level31Controller::Level31Controller()
    : LevelController(4), selectedEdge_(NONE) {
    restart();
}

void Level31Controller::restart() {
    graph_ = buildGraph31();
    machine_.init(graph_);
    selectedEdge_ = NONE;
    state_ = STATE_PLAYING;
    message_ = "Select a minimum-weight unprocessed street.";
    score_.configure(100, 20, false, 0);
    score_.reset();
    log_.clear();
    log_.add(machine_.lastAction());
}

void Level31Controller::clickVertex(int) {
    if (!isPlaying()) {
        return;
    }
    registerMistake("Select a street edge to make a Kruskal decision.");
}

void Level31Controller::clickEdge(int e) {
    if (!isPlaying()) {
        return;
    }
    if (!machine_.isValidPick(e)) {
        registerMistake("Choose an unprocessed edge tied for the smallest remaining weight.");
        return;
    }
    selectedEdge_ = e;
    const Edge& edge = graph_.edge(e);
    message_ = fmt("Selected edge %s-%s (weight %d). Accept or reject it.",
                   graph_.vertex(edge.from).label.c_str(),
                   graph_.vertex(edge.to).label.c_str(), edge.weight);
}

bool Level31Controller::processChoice(bool accept) {
    if (selectedEdge_ == NONE) {
        registerMistake("Select a minimum-weight edge before deciding.");
        return false;
    }
    if (!machine_.process(selectedEdge_, accept)) {
        registerMistake(machine_.wouldAccept(selectedEdge_)
            ? "Accept this edge because it joins two components."
            : "Reject this edge because it would create a cycle.");
        return false;
    }
    selectedEdge_ = NONE;
    registerCorrect(machine_.lastAction());
    finishIfReady();
    return true;
}

void Level31Controller::pressAction(int actionId) {
    if (!isPlaying()) {
        return;
    }
    if (actionId == ACT_ACCEPT) {
        processChoice(true);
    } else if (actionId == ACT_REJECT) {
        processChoice(false);
    } else {
        registerMistake("Choose Accept or Reject for the selected edge.");
    }
}

bool Level31Controller::autoStep(bool) {
    if (!isPlaying() || !machine_.autoStep()) {
        return false;
    }
    selectedEdge_ = NONE;
    registerCorrect(machine_.lastAction());
    finishIfReady();
    return true;
}

void Level31Controller::finishIfReady() {
    if (!machine_.finished()) {
        return;
    }
    ValidationReport report = finalValidation();
    clearLevel(report.allPassed(), true);
}

void Level31Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 3.1 - Build the Tunnel";
    out.stageText = "Kruskal + Union-Find";
    out.prompt = selectedEdge_ == NONE
        ? "Choose a minimum-weight unprocessed street."
        : "Accept if it joins components; reject if it closes a cycle.";

    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        out.vertices[v] = VertexView{ST_NEUTRAL,
                                     fmt("C%d", machine_.findRoot(v)), -1};
    }
    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        int status = machine_.edgeStatus(e);
        if (status == 1) {
            out.edges[e] = EdgeView{ST_ACCEPTED, fmt("%d", graph_.edge(e).weight),
                                    MARK_CHECK};
        } else if (status == 2) {
            out.edges[e] = EdgeView{ST_REJECTED, fmt("%d", graph_.edge(e).weight),
                                    MARK_CROSS};
        } else if (e == selectedEdge_) {
            out.edges[e] = EdgeView{ST_CURRENT, fmt("%d", graph_.edge(e).weight),
                                    MARK_STAR};
        } else if (machine_.isValidPick(e)) {
            out.edges[e] = EdgeView{ST_FRONTIER, fmt("%d", graph_.edge(e).weight),
                                    MARK_NONE};
        }
    }

    Vec<std::string> edgeRows;
    edgeRows.push("#");
    edgeRows.push("w");
    edgeRows.push("street");
    edgeRows.push("status");
    const IntList& sorted = machine_.sortedEdges();
    for (int i = 0; i < sorted.size(); ++i) {
        int edgeId = sorted[i];
        int status = machine_.edgeStatus(edgeId);
        const char* label = status == 1 ? "accepted" :
                            status == 2 ? "rejected" :
                            edgeId == selectedEdge_ ? "picked" :
                            machine_.isValidPick(edgeId) ? "available" : "pending";
        appendEdgeTableRow(edgeRows, graph_, edgeId, label);
    }
    addTableBlock(out, "Streets by weight", 4, edgeRows);

    Vec<std::string> unionRows;
    unionRows.push("District");
    unionRows.push("parent");
    unionRows.push("rank");
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        unionRows.push(graph_.vertex(v).label);
        unionRows.push(graph_.vertex(machine_.ufParent(v)).label);
        unionRows.push(fmt("%d", machine_.ufRank(v)));
    }
    addTableBlock(out, "Union-Find", 3, unionRows);
    addTextBlock(out, "Network",
                 fmt("Components: %d | Tunnel cost: %d",
                     machine_.componentCount(), machine_.totalWeight()));
    out.buttons.push(ActionButton{ACT_ACCEPT, "Accept", "A", selectedEdge_ != NONE});
    out.buttons.push(ActionButton{ACT_REJECT, "Reject", "R", selectedEdge_ != NONE});
    addLogBlock(out, log_);
}

const Graph& Level31Controller::graph() const {
    return graph_;
}

std::string Level31Controller::referenceAnswer() const {
    return fmt("Minimum tunnel cost: %d. Kruskal accepts edges %s.",
               machine_.totalWeight(),
               intListToString(machine_.acceptedEdges()).c_str());
}

ValidationReport Level31Controller::finalValidation() const {
    ValidationReport report = validateMst(graph_, machine_.acceptedEdges(),
                                          machine_.totalWeight());
    report.merge(compareKruskalPrim(graph_));
    return report;
}
