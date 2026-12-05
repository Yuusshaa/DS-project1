#include "level51controller.h"

#include "level_scene_utils.h"

Level51Controller::Level51Controller()
    : LevelController(8), submitted_(false) {
    restart();
}

void Level51Controller::restart() {
    graph_ = buildGraph51();
    machine_.init(graph_);
    selectedBridges_.clear();
    selectedArticulation_.clear();
    submitted_ = false;
    report_ = ValidationReport();
    state_ = STATE_PLAYING;
    score_.configure(100, 20, false, 0);
    score_.reset();
    log_.clear();
    log_.add(machine_.lastAction());
}

void Level51Controller::clickVertex(int v) {
    if (!isPlaying()) {
        return;
    }
    if (v < 0 || v >= graph_.vertexCount()) {
        registerMistake("Select a district to mark or unmark as an articulation point.");
        return;
    }
    int index = selectedArticulation_.indexOf(v);
    if (index == NONE) {
        selectedArticulation_.push(v);
    } else {
        selectedArticulation_.removeAt(index);
    }
    submitted_ = false;
    message_ = "Articulation-point mark updated.";
}

void Level51Controller::clickEdge(int e) {
    if (!isPlaying()) {
        return;
    }
    if (e < 0 || e >= graph_.edgeCount()) {
        registerMistake("Select a street to mark or unmark as a bridge.");
        return;
    }
    int index = selectedBridges_.indexOf(e);
    if (index == NONE) {
        selectedBridges_.push(e);
    } else {
        selectedBridges_.removeAt(index);
    }
    submitted_ = false;
    message_ = "Bridge mark updated.";
}

void Level51Controller::pressAction(int actionId) {
    if (!isPlaying()) {
        return;
    }
    if (actionId == ACT_SUBMIT) {
        submit();
        return;
    }
    registerMistake("Submit your bridge and articulation-point marks.");
}

void Level51Controller::submit() {
    CutResult cuts = findBridgesAndArticulation(graph_);
    const IntList& actualBridges = cuts.bridges;
    const IntList& actualArticulation = cuts.articulation;

    int wrong = 0;
    int missing = 0;
    for (int i = 0; i < selectedBridges_.size(); ++i) {
        if (!actualBridges.contains(selectedBridges_[i])) {
            ++wrong;
        }
    }
    for (int i = 0; i < actualBridges.size(); ++i) {
        if (!selectedBridges_.contains(actualBridges[i])) {
            ++missing;
        }
    }
    for (int i = 0; i < selectedArticulation_.size(); ++i) {
        if (!actualArticulation.contains(selectedArticulation_[i])) {
            ++wrong;
        }
    }
    for (int i = 0; i < actualArticulation.size(); ++i) {
        if (!selectedArticulation_.contains(actualArticulation[i])) {
            ++missing;
        }
    }

    submitted_ = true;
    report_ = validateBridgesArticulation(graph_, selectedBridges_,
                                          selectedArticulation_);
    int errors = wrong + missing;
    for (int i = 0; i < errors && isPlaying(); ++i) {
        registerMistake("The submitted bridge or articulation-point set is incomplete or incorrect.");
    }
    if (!isPlaying()) {
        return;
    }
    if (errors == 0) {
        clearLevel(report_.allPassed(), true);
        return;
    }
    message_ = fmt("%d wrong, %d missing", wrong, missing);
}

void Level51Controller::selectCorrectAnswer() {
    CutResult cuts = findBridgesAndArticulation(graph_);
    selectedBridges_ = cuts.bridges;
    selectedArticulation_ = cuts.articulation;
    submitted_ = true;
    registerCorrect("Mark all bridges and articulation points.");
    report_ = validateBridgesArticulation(graph_, selectedBridges_,
                                          selectedArticulation_);
    clearLevel(report_.allPassed(), true);
}

bool Level51Controller::autoStep(bool assisted) {
    if (!isPlaying()) {
        return false;
    }
    if (assisted && !machine_.finished()) {
        if (!machine_.autoStep()) {
            return false;
        }
        log_.add(machine_.lastAction());
        log_.add(machine_.stateString());
        if (!machine_.finished()) {
            message_ = machine_.lastAction();
            return true;
        }
    }
    selectCorrectAnswer();
    return true;
}

void Level51Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 5.1 - Find the Cut Streets";
    out.stageText = "Bridges and articulation points";
    out.prompt = machine_.finished()
        ? "Mark every bridge and articulation point, then submit."
        : "Trace the low-link search, or mark the cut vertices and streets.";

    CutResult cuts = findBridgesAndArticulation(graph_);
    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        if (selectedArticulation_.contains(v)) {
            bool correct = cuts.articulation.contains(v);
            out.vertices[v] = VertexView{
                submitted_ && !correct ? ST_REJECTED : ST_SELECTED,
                "AP?", -1};
            if (submitted_ && !correct) {
                out.vertices[v].tag = "AP? x";
            }
        }
        if (machine_.current() == v && !selectedArticulation_.contains(v)) {
            out.vertices[v].style = ST_CURRENT;
        }
    }
    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    for (int i = 0; i < selectedBridges_.size(); ++i) {
        int e = selectedBridges_[i];
        bool correct = cuts.bridges.contains(e);
        out.edges[e] = EdgeView{
            submitted_ && !correct ? ST_REJECTED : ST_SELECTED,
            "bridge?", submitted_ && !correct ? MARK_CROSS : MARK_NONE};
    }

    Vec<std::string> rows;
    rows.push("Vertex");
    rows.push("disc");
    rows.push("low");
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        rows.push(graph_.vertex(v).label);
        rows.push(machine_.disc(v) == NONE ? "-" : fmt("%d", machine_.disc(v)));
        rows.push(machine_.low(v) == NONE ? "-" : fmt("%d", machine_.low(v)));
    }
    addTableBlock(out, "Low-link values", 3, rows);
    addTextBlock(out, "Bridge rule", "Bridge: low[child] > disc[parent]");
    addTextBlock(out, "Articulation rule",
                 "Articulation: low[child] >= disc[parent]; root needs 2+ children");
    addTextBlock(out, "Search",
                 machine_.finished() ? "DFS complete" : machine_.lastAction());
    addLogBlock(out, log_);
    out.buttons.push(ActionButton{ACT_SUBMIT, "Submit", "S", true});
}

const Graph& Level51Controller::graph() const {
    return graph_;
}

std::string Level51Controller::referenceAnswer() const {
    CutResult cuts = findBridgesAndArticulation(graph_);
    return fmt("Bridges: %s. Articulation points: %s.",
               intListToString(cuts.bridges).c_str(),
               intListToString(cuts.articulation).c_str());
}

ValidationReport Level51Controller::finalValidation() const {
    return validateBridgesArticulation(graph_, selectedBridges_,
                                       selectedArticulation_);
}
