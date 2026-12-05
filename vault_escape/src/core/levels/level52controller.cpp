#include "level52controller.h"

#include "level_scene_utils.h"

namespace {

int edgeForPathStep(const Graph& graph, int from, int to) {
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        if ((edge.from == from && edge.to == to) ||
            (edge.from == to && edge.to == from)) {
            return e;
        }
    }
    return NONE;
}

}

Level52Controller::Level52Controller()
    : LevelController(9), stage_(1), lastBottleneck_(0) {
    restart();
}

void Level52Controller::restart() {
    graph_ = buildGraph52();
    machine_.init(graph_, 0, 5);
    stage_ = 1;
    path_.clear();
    cutSide_.assign(graph_.vertexCount(), 0);
    cutSide_[0] = 1;
    lastBottleneck_ = 0;
    report_ = ValidationReport();
    state_ = STATE_PLAYING;
    score_.configure(100, 20, false, 0);
    score_.reset();
    log_.clear();
    log_.add(machine_.lastAction());
}

bool Level52Controller::hasResidualHop(int from, int to) const {
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        const Edge& edge = graph_.edge(e);
        if (edge.from == from && edge.to == to &&
            machine_.residualForward(e) > 0) {
            return true;
        }
        if (edge.from == to && edge.to == from &&
            machine_.residualBackward(e) > 0) {
            return true;
        }
    }
    return false;
}

void Level52Controller::evaluatePath() {
    if (!machine_.isAugmentingPath(path_)) {
        path_.clear();
        registerMistake("That is not a valid residual path from Vault to Air.");
        return;
    }
    IntList shortest = machine_.shortestAugmentingPath();
    if (path_.size() != shortest.size()) {
        path_.clear();
        registerMistake("Edmonds-Karp needs a shortest path");
        return;
    }
    lastBottleneck_ = machine_.bottleneck(path_);
    if (!machine_.augment(path_)) {
        path_.clear();
        registerMistake("That residual path is no longer available.");
        return;
    }
    path_.clear();
    registerCorrect(machine_.lastAction());
    log_.add(fmt("Bottleneck: %d", lastBottleneck_));
    log_.add(machine_.stateString());
    if (machine_.finished()) {
        message_ = "No augmenting path remains. Confirm that the flow is maximum.";
    }
}

void Level52Controller::enterCutStage() {
    if (!machine_.finished()) {
        registerMistake("An augmenting path still exists.");
        return;
    }
    stage_ = 2;
    path_.clear();
    message_ = "Select the source side of a minimum cut, then submit.";
    registerCorrect("No augmenting path remains; build the minimum cut.");
}

void Level52Controller::toggleCutVertex(int v) {
    if (v < 0 || v >= graph_.vertexCount()) {
        registerMistake("Select a district to add to or remove from the source side.");
        return;
    }
    if (v == 0) {
        registerMistake("Vault must remain in the source side.");
        return;
    }
    cutSide_[v] = cutSide_[v] == 0 ? 1 : 0;
    message_ = fmt("%s moved to side %c.",
                   graph_.vertex(v).label.c_str(), cutSide_[v] != 0 ? 'S' : 'T');
}

void Level52Controller::clickVertex(int v) {
    if (!isPlaying()) {
        return;
    }
    if (stage_ == 2) {
        toggleCutVertex(v);
        return;
    }
    if (v < 0 || v >= graph_.vertexCount()) {
        path_.clear();
        registerMistake("Click a valid district to build a residual path.");
        return;
    }
    if (path_.empty()) {
        if (v != 0) {
            registerMistake("Start the augmenting path at Vault.");
            return;
        }
        path_.push(v);
        message_ = "Path started at Vault. Follow residual streets to Air.";
        return;
    }
    int current = path_.back();
    if (path_.contains(v) || !hasResidualHop(current, v)) {
        path_.clear();
        registerMistake("That hop has no residual capacity; the path was cleared.");
        return;
    }
    path_.push(v);
    if (v == 5) {
        evaluatePath();
    } else {
        message_ = fmt("Residual path: %s.",
                       labelListToString(graph_, path_).c_str());
    }
}

void Level52Controller::clickEdge(int) {
    if (isPlaying()) {
        registerMistake("Build the augmenting path by selecting districts.");
    }
}

void Level52Controller::submitCut() {
    int capacity = machine_.cutCapacity(cutSide_);
    if (capacity != machine_.flowValue()) {
        registerMistake(fmt("Your cut capacity is %d; max flow is %d",
                            capacity, machine_.flowValue()));
        return;
    }
    IntList flow;
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        flow.push(machine_.flow(e));
    }
    report_ = validateFlow(graph_, 0, 5, flow, machine_.flowValue(), cutSide_);
    clearLevel(report_.allPassed(), true);
}

void Level52Controller::pressAction(int actionId) {
    if (!isPlaying()) {
        return;
    }
    if (actionId == ACT_UNDO && stage_ == 1) {
        if (!path_.empty()) {
            path_.pop();
        }
        message_ = "Removed the last district from the path.";
        return;
    }
    if (actionId == ACT_CLEAR && stage_ == 1) {
        path_.clear();
        message_ = "Augmenting path cleared.";
        return;
    }
    if (actionId == ACT_NO_MORE_PATHS && stage_ == 1) {
        enterCutStage();
        return;
    }
    if (actionId == ACT_SUBMIT && stage_ == 2) {
        submitCut();
        return;
    }
    registerMistake("Use Undo or Clear while building a path, No More Paths after max flow, or Submit for the cut.");
}

bool Level52Controller::autoStep(bool) {
    if (!isPlaying()) {
        return false;
    }
    if (stage_ == 1) {
        IntList shortest = machine_.shortestAugmentingPath();
        if (shortest.empty()) {
            enterCutStage();
            return true;
        }
        lastBottleneck_ = machine_.bottleneck(shortest);
        if (!machine_.augment(shortest)) {
            return false;
        }
        registerCorrect(machine_.lastAction());
        log_.add(fmt("Bottleneck: %d", lastBottleneck_));
        log_.add(machine_.stateString());
        path_.clear();
        return true;
    }

    IntList sourceSide = machine_.sourceSide();
    for (int v = 1; v < graph_.vertexCount(); ++v) {
        if (cutSide_[v] != sourceSide[v]) {
            toggleCutVertex(v);
            return true;
        }
    }
    submitCut();
    return true;
}

void Level52Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 5.2 - Escape Through the Network";
    out.stageText = stage_ == 1 ? "Stage 1/2 - Edmonds-Karp flow" :
                                  "Stage 2/2 - Minimum cut";
    out.prompt = stage_ == 1
        ? machine_.finished()
            ? "No residual path remains. Confirm the maximum flow."
            : "Build a shortest residual path from Vault to Air."
        : "Choose the source side S of a minimum cut.";

    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        if (stage_ == 2) {
            out.vertices[v] = VertexView{
                cutSide_[v] != 0 ? ST_SELECTED : ST_NEUTRAL,
                cutSide_[v] != 0 ? "S" : "T", cutSide_[v]};
        } else if (path_.contains(v)) {
            out.vertices[v] = VertexView{ST_CURRENT, "PATH", -1};
        } else if (v == 0) {
            out.vertices[v] = VertexView{ST_CURRENT, "SOURCE", -1};
        } else if (v == 5) {
            out.vertices[v] = VertexView{ST_FRONTIER, "SINK", -1};
        }
    }

    IntList shownPath = path_.empty() ? machine_.lastPath() : path_;
    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        int flow = machine_.flow(e);
        int capacity = graph_.edge(e).capacity;
        if (flow > 0) {
            out.edges[e] = EdgeView{ST_VISITED, fmt("%d/%d", flow, capacity),
                                    MARK_NONE};
        }
        if (flow == capacity) {
            out.edges[e] = EdgeView{ST_ACCEPTED, fmt("%d/%d", flow, capacity),
                                    MARK_CHECK};
        }
    }
    for (int i = 0; i + 1 < shownPath.size(); ++i) {
        int edgeId = edgeForPathStep(graph_, shownPath[i], shownPath[i + 1]);
        if (edgeId != NONE) {
            out.edges[edgeId] = EdgeView{
                ST_CURRENT,
                fmt("%d/%d", machine_.flow(edgeId), graph_.edge(edgeId).capacity),
                MARK_STAR};
        }
    }

    Vec<std::string> rows;
    rows.push("Edge");
    rows.push("flow/cap");
    rows.push("resid fwd");
    rows.push("resid back");
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        const Edge& edge = graph_.edge(e);
        rows.push(fmt("%s->%s", graph_.vertex(edge.from).label.c_str(),
                      graph_.vertex(edge.to).label.c_str()));
        rows.push(fmt("%d/%d", machine_.flow(e), edge.capacity));
        rows.push(fmt("%d", machine_.residualForward(e)));
        rows.push(fmt("%d", machine_.residualBackward(e)));
    }
    addTableBlock(out, "Residual network", 4, rows);
    addTextBlock(out, "Flow",
                 fmt("Value: %d | Last bottleneck: %d",
                     machine_.flowValue(), lastBottleneck_));
    addLogBlock(out, log_);
    if (stage_ == 1 && !machine_.finished()) {
        out.buttons.push(ActionButton{ACT_UNDO, "Undo", "U", true});
        out.buttons.push(ActionButton{ACT_CLEAR, "Clear", "C", true});
    }
    if (stage_ == 1 && machine_.finished()) {
        out.buttons.push(ActionButton{ACT_NO_MORE_PATHS, "No more paths", "N", true});
    }
    if (stage_ == 2) {
        out.buttons.push(ActionButton{ACT_SUBMIT, "Submit cut", "S", true});
    }
}

const Graph& Level52Controller::graph() const {
    return graph_;
}

std::string Level52Controller::referenceAnswer() const {
    FlowResult result = runEdmondsKarp(graph_, 0, 5);
    return fmt("Maximum flow: %d. Minimum cut capacity: %d.",
               result.value, result.cutCapacity);
}

ValidationReport Level52Controller::finalValidation() const {
    IntList flow;
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        flow.push(machine_.flow(e));
    }
    return validateFlow(graph_, 0, 5, flow, machine_.flowValue(), cutSide_);
}
