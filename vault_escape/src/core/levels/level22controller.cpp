#include "level22controller.h"

#include "level_scene_utils.h"

Level22Controller::Level22Controller() : LevelController(3), round_(1) {
    restart();
}

void Level22Controller::restart() {
    state_ = STATE_PLAYING;
    score_.configure(100, 20, false, 0);
    score_.reset();
    report_ = ValidationReport();
    round_ = 1;
    roundOneValidated_ = false;
    log_.clear();
    startRound(1);
}

void Level22Controller::startRound(int round) {
    round_ = round;
    graph_ = buildGraph22(round_);
    machine_.init(graph_, 0);
    if (round_ == 2) {
        machine_.fastForwardPasses(graph_.vertexCount() - 1);
    }
    log_.add(machine_.lastAction());
    if (round_ == 2) {
        log_.add("Fast-forwarded to the negative-cycle detection pass.");
    }
    skipUnreachableArcs();
}

void Level22Controller::skipUnreachableArcs() {
    while (!machine_.finished() && !machine_.nextArcSourceReachable()) {
        if (!machine_.skipUnreachable()) {
            break;
        }
        log_.add(machine_.lastAction());
    }
    if (round_ == 1 && machine_.finished()) {
        finishRoundOne();
    }
    if (round_ == 2 && machine_.negativeCycleDetected()) {
        finishNegativeCycle();
    }
}

void Level22Controller::finishRoundOne() {
    if (roundOneValidated_) {
        return;
    }
    roundOneValidated_ = true;
    IntList distances;
    IntList parents;
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        distances.push(machine_.dist(v));
        parents.push(machine_.parent(v));
    }
    report_ = validateShortestPaths(graph_, 0, distances, parents);
    if (report_.allPassed()) {
        registerCorrect("Round 1 distances are verified. Continue to the detection round.");
    } else {
        failLevel("Round 1 distance validation failed.");
    }
}

bool Level22Controller::decide(bool relax) {
    if (!isPlaying()) {
        return false;
    }
    skipUnreachableArcs();
    if (machine_.finished()) {
        return false;
    }
    bool expectedRelax = machine_.nextArcWouldRelax();
    if (!machine_.decide(relax)) {
        registerMistake(expectedRelax
            ? "This reachable arc can still be relaxed."
            : "This reachable arc does not improve its destination.");
        return false;
    }
    registerCorrect(machine_.lastAction());
    if (round_ == 2 && expectedRelax) {
        while (!machine_.finished()) {
            if (!machine_.autoStep()) {
                break;
            }
            log_.add(machine_.lastAction());
            log_.add(machine_.stateString());
        }
        if (machine_.negativeCycleDetected()) {
            finishNegativeCycle();
        }
        return true;
    }
    skipUnreachableArcs();
    if (round_ == 1 && machine_.finished()) {
        finishRoundOne();
    }
    if (round_ == 2 && machine_.negativeCycleDetected()) {
        finishNegativeCycle();
    }
    return true;
}

void Level22Controller::clickVertex(int) {
    if (!isPlaying()) {
        return;
    }
    registerMistake("Inspect the highlighted arc using an action or edge click.");
}

void Level22Controller::clickEdge(int e) {
    if (!isPlaying()) {
        return;
    }
    if (machine_.finished() || !machine_.nextArcSourceReachable()) {
        registerMistake("Select the currently highlighted reachable arc.");
        return;
    }
    const Arc& arc = machine_.arc(machine_.nextArc());
    if (arc.edgeId != e || !machine_.nextArcWouldRelax()) {
        registerMistake("Only a highlighted arc that can relax is clickable.");
        return;
    }
    decide(true);
}

void Level22Controller::pressAction(int actionId) {
    if (!isPlaying()) {
        return;
    }
    if (actionId == ACT_RELAX) {
        decide(true);
        return;
    }
    if (actionId == ACT_NO_CHANGE) {
        decide(false);
        return;
    }
    if (actionId == ACT_NEXT_ROUND && round_ == 1 && machine_.finished()) {
        startRound(2);
        message_ = "Detection pass ready. Inspect each reachable arc.";
        return;
    }
    registerMistake("Use Relax, No Change, or continue when the round is complete.");
}

bool Level22Controller::autoStep(bool) {
    if (!isPlaying()) {
        return false;
    }
    skipUnreachableArcs();
    if (machine_.finished()) {
        if (round_ != 1) {
            return false;
        }
        pressAction(ACT_NEXT_ROUND);
        return true;
    }
    return decide(machine_.nextArcWouldRelax());
}

void Level22Controller::finishNegativeCycle() {
    if (!isPlaying()) {
        return;
    }
    report_.merge(validateNegativeCycle(graph_, 0, machine_.negativeCycle()));
    clearLevel(report_.allPassed(), false);
}

void Level22Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 2.2 - Toll Trap";
    out.stageText = round_ == 1 ? "Round 1/2 - Relaxation passes" :
                                  "Round 2/2 - Negative-cycle detection";
    if (machine_.finished()) {
        out.prompt = round_ == 1
            ? "Distances verified. Continue to the detection round."
            : "No reachable arcs remain to inspect.";
    } else if (machine_.nextArcSourceReachable()) {
        const Arc& arc = machine_.arc(machine_.nextArc());
        out.prompt = fmt("Check %s -> %s (weight %d): relax or no change?",
                         graph_.vertex(arc.from).label.c_str(),
                         graph_.vertex(arc.to).label.c_str(), arc.weight);
    } else {
        out.prompt = "Unreachable arcs are skipped automatically.";
    }

    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        int distance = machine_.dist(v);
        VertexView view = {distance == INF_DIST ? ST_NEUTRAL : ST_VISITED,
                           distance == INF_DIST ? "-" : fmt("d=%d", distance), -1};
        if (v == 0) {
            view.style = ST_CURRENT;
        }
        out.vertices[v] = view;
    }
    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    if (!machine_.finished() && machine_.nextArcSourceReachable()) {
        const Arc& arc = machine_.arc(machine_.nextArc());
        out.edges[arc.edgeId] = EdgeView{
            ST_CURRENT, fmt("%s -> %s", graph_.vertex(arc.from).label.c_str(),
                            graph_.vertex(arc.to).label.c_str()), MARK_STAR};
    }
    IntList cycle = machine_.negativeCycle();
    for (int i = 0; i + 1 < cycle.size(); ++i) {
        int edgeId = graph_.findEdge(cycle[i], cycle[i + 1]);
        if (edgeId != NONE) {
            out.edges[edgeId] = EdgeView{ST_REJECTED, "cycle", MARK_CROSS};
        }
    }

    Vec<std::string> rows;
    rows.push("District");
    rows.push("dist");
    rows.push("prev");
    rows.push("state");
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        rows.push(graph_.vertex(v).label);
        rows.push(machine_.dist(v) == INF_DIST ? "INF" : fmt("%d", machine_.dist(v)));
        int parent = machine_.parent(v);
        rows.push(parent == NONE ? "-" : graph_.vertex(parent).label);
        rows.push(machine_.dist(v) == INF_DIST ? "unreachable" : "reachable");
    }
    addTableBlock(out, "Bellman-Ford distances", 4, rows);
    addTextBlock(out, "Pass state",
                 fmt("Pass %d of %d | Arc %d of %d",
                     machine_.passNumber(), graph_.vertexCount(),
                     machine_.nextArc() + 1, machine_.arcCount()));
    if (round_ == 1 && machine_.finished()) {
        out.buttons.push(ActionButton{ACT_NEXT_ROUND, "Detection round", "N", true});
    } else if (!machine_.finished()) {
        out.buttons.push(ActionButton{ACT_RELAX, "Relax", "R", true});
        out.buttons.push(ActionButton{ACT_NO_CHANGE, "No change", "N", true});
    }
    addLogBlock(out, log_);
}

const Graph& Level22Controller::graph() const {
    return graph_;
}

std::string Level22Controller::referenceAnswer() const {
    BellmanFordResult roundOne = runBellmanFord(buildGraph22(1), 0);
    std::string answer = fmt("Round 1 distances: %s. ",
                             intListToString(roundOne.dist).c_str());
    IntList cycle = machine_.negativeCycle();
    if (!cycle.empty()) {
        answer += fmt("Round 2 reachable cycle: %s.",
                      labelListToString(graph_, cycle).c_str());
    } else {
        answer += "Round 2 detection pass is in progress.";
    }
    return answer;
}

ValidationReport Level22Controller::finalValidation() const {
    return report_;
}
