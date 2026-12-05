#include "level32controller.h"

#include "level_scene_utils.h"

Level32Controller::Level32Controller() : LevelController(5) {
    restart();
}

void Level32Controller::restart() {
    graph_ = buildGraph32();
    machine_.init(graph_, 0);
    state_ = STATE_PLAYING;
    message_ = "Choose the cheapest street crossing the powered boundary.";
    score_.configure(100, 20, false, 0);
    score_.reset();
    log_.clear();
    log_.add(machine_.lastAction());
}

void Level32Controller::clickVertex(int) {
    if (!isPlaying()) {
        return;
    }
    registerMistake("Select a crossing street edge to grow the tree.");
}

void Level32Controller::clickEdge(int e) {
    if (!isPlaying()) {
        return;
    }
    if (!machine_.addEdge(e)) {
        registerMistake("Choose a minimum-weight street crossing the current tree boundary.");
        return;
    }
    registerCorrect(machine_.lastAction());
    finishIfReady();
}

void Level32Controller::pressAction(int) {
    if (!isPlaying()) {
        return;
    }
    registerMistake("Choose a minimum-weight crossing street.");
}

bool Level32Controller::autoStep(bool) {
    if (!isPlaying() || !machine_.autoStep()) {
        return false;
    }
    registerCorrect(machine_.lastAction());
    finishIfReady();
    return true;
}

void Level32Controller::finishIfReady() {
    if (!machine_.finished()) {
        return;
    }
    ValidationReport report = finalValidation();
    clearLevel(report.allPassed(), true);
}

void Level32Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 3.2 - Power the District";
    out.stageText = "Prim from Vault";
    out.prompt = "Choose the cheapest street crossing the powered boundary.";

    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        out.vertices[v] = VertexView{
            machine_.inTree(v) ? ST_VISITED : ST_NEUTRAL,
            machine_.inTree(v) ? "powered" : "", -1};
    }
    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    for (int i = 0; i < machine_.treeEdges().size(); ++i) {
        int edgeId = machine_.treeEdges()[i];
        out.edges[edgeId] = EdgeView{ST_ACCEPTED,
                                     fmt("%d", graph_.edge(edgeId).weight),
                                     MARK_CHECK};
    }
    IntList frontier = machine_.frontierEdges();
    for (int i = 0; i < frontier.size(); ++i) {
        int edgeId = frontier[i];
        out.edges[edgeId] = EdgeView{ST_FRONTIER,
                                     fmt("%d", graph_.edge(edgeId).weight),
                                     MARK_NONE};
    }

    Vec<std::string> edgeRows;
    edgeRows.push("street");
    edgeRows.push("weight");
    edgeRows.push("status");
    for (int i = 0; i < frontier.size(); ++i) {
        int edgeId = frontier[i];
        const Edge& edge = graph_.edge(edgeId);
        edgeRows.push(fmt("%s-%s", graph_.vertex(edge.from).label.c_str(),
                          graph_.vertex(edge.to).label.c_str()));
        edgeRows.push(fmt("%d", edge.weight));
        edgeRows.push("crossing");
    }
    addTableBlock(out, "Crossing streets", 3, edgeRows);
    IntList powered;
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        if (machine_.inTree(v)) {
            powered.push(v);
        }
    }
    addChipsBlock(out, "Powered districts", powered, graph_);
    addTextBlock(out, "Cable cost", fmt("%d", machine_.totalWeight()));
    addLogBlock(out, log_);
}

const Graph& Level32Controller::graph() const {
    return graph_;
}

std::string Level32Controller::referenceAnswer() const {
    return fmt("Minimum cable cost: %d. Prim accepts edges %s.",
               machine_.totalWeight(), intListToString(machine_.treeEdges()).c_str());
}

ValidationReport Level32Controller::finalValidation() const {
    ValidationReport report = validateMst(graph_, machine_.treeEdges(),
                                          machine_.totalWeight());
    report.merge(compareKruskalPrim(graph_));
    return report;
}
