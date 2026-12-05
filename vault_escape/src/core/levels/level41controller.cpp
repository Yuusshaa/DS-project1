#include "level41controller.h"

#include "level_scene_utils.h"

Level41Controller::Level41Controller()
    : LevelController(6), round_(1), cycleDeclared_(false) {
    restart();
}

void Level41Controller::restart() {
    state_ = STATE_PLAYING;
    score_.configure(100, 20, false, 0);
    score_.reset();
    round_ = 1;
    cycleDeclared_ = false;
    report_ = ValidationReport();
    log_.clear();
    startRound(1);
}

void Level41Controller::startRound(int round) {
    round_ = round;
    graph_ = buildGraph41(round_);
    machine_.init(graph_);
    cycleDeclared_ = false;
    log_.add(machine_.lastAction());
}

void Level41Controller::finishRoundOne() {
    report_.merge(validateTopoOrder(graph_, machine_.order()));
    if (!report_.allPassed()) {
        failLevel("Round 1 topological order validation failed.");
        return;
    }
    message_ = "All tasks are ordered. Continue to the cycle-detection round.";
}

void Level41Controller::declareImpossible() {
    if (!machine_.stuck()) {
        registerMistake("The task queue is not empty yet.");
        return;
    }
    IntList cycle = machine_.cycleCertificate();
    report_.merge(validateTopoImpossible(graph_, cycle));
    if (!report_.allPassed()) {
        failLevel("Cycle certificate validation failed.");
        return;
    }
    cycleDeclared_ = true;
    log_.add(fmt("Cycle certificate: %s",
                 labelListToString(graph_, cycle).c_str()));
    clearLevel(report_.allPassed(), true);
}

void Level41Controller::clickVertex(int v) {
    if (!isPlaying()) {
        return;
    }
    if (round_ == 1 && machine_.completed()) {
        registerMistake("Continue to the next round after ordering every task.");
        return;
    }
    if (round_ == 2 && machine_.stuck()) {
        registerMistake("Declare the cycle because no task is ready.");
        return;
    }
    if (!machine_.isAvailable(v)) {
        if (v < 0 || v >= graph_.vertexCount()) {
            registerMistake("Select an available task.");
        } else {
            registerMistake(fmt("Task still has %d prerequisite(s).",
                                machine_.indegree(v)));
        }
        return;
    }
    if (!machine_.take(v)) {
        registerMistake("Select an available task.");
        return;
    }
    registerCorrect(machine_.lastAction());
    if (round_ == 1 && machine_.completed()) {
        finishRoundOne();
    }
}

void Level41Controller::clickEdge(int) {
    if (isPlaying()) {
        registerMistake("Select an available task, not a dependency.");
    }
}

void Level41Controller::pressAction(int actionId) {
    if (!isPlaying()) {
        return;
    }
    if (actionId == ACT_NEXT_ROUND && round_ == 1 && machine_.completed()) {
        startRound(2);
        message_ = "The task queue is ready. Order the remaining tasks or identify the cycle.";
        return;
    }
    if (actionId == ACT_IMPOSSIBLE && round_ == 2) {
        declareImpossible();
        return;
    }
    registerMistake(actionId == ACT_IMPOSSIBLE
        ? "A cycle can only be declared when no task is ready."
        : "Continue after round 1, or declare the cycle when no task is ready.");
}

bool Level41Controller::autoStep(bool) {
    if (!isPlaying()) {
        return false;
    }
    if (round_ == 1 && machine_.completed()) {
        pressAction(ACT_NEXT_ROUND);
        registerCorrect("Begin round 2.");
        return true;
    }
    if (round_ == 2 && machine_.stuck()) {
        declareImpossible();
        return true;
    }
    if (!machine_.autoStep()) {
        return false;
    }
    registerCorrect(machine_.lastAction());
    if (round_ == 1 && machine_.completed()) {
        finishRoundOne();
    }
    return true;
}

void Level41Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 4.1 - Plan the Escape";
    out.stageText = round_ == 1 ? "Round 1/2 - Kahn task ordering" :
                                  "Round 2/2 - Detect the dependency cycle";
    if (round_ == 1 && machine_.completed()) {
        out.prompt = "Every task is ordered. Continue to round 2.";
    } else if (round_ == 2 && machine_.stuck()) {
        out.prompt = "No task is ready. Declare that the plan is impossible.";
    } else {
        out.prompt = "Select a task with no remaining prerequisites.";
    }

    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    const IntList& order = machine_.order();
    const IntList& ready = machine_.ready();
    IntList cycle = cycleDeclared_ ? machine_.cycleCertificate() : IntList();
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        if (machine_.removed(v)) {
            out.vertices[v] = VertexView{
                ST_VISITED, fmt("#%d", order.indexOf(v) + 1), -1};
        } else if (ready.contains(v)) {
            out.vertices[v] = VertexView{ST_FRONTIER, "READY", -1};
        } else if (cycleDeclared_) {
            out.vertices[v] = VertexView{ST_REJECTED, "BLOCKED", -1};
        }
        if (cycle.contains(v)) {
            out.vertices[v].style = ST_REJECTED;
            out.vertices[v].tag = "BLOCKED";
        }
    }

    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        if (machine_.removed(graph_.edge(e).from)) {
            out.edges[e] = EdgeView{ST_DIM, "", MARK_NONE};
        }
    }
    if (cycleDeclared_) {
        for (int i = 0; i + 1 < cycle.size(); ++i) {
            int edgeId = graph_.findEdge(cycle[i], cycle[i + 1]);
            if (edgeId != NONE) {
                out.edges[edgeId] = EdgeView{ST_REJECTED, "cycle", MARK_CROSS};
            }
        }
    }

    Vec<std::string> rows;
    rows.push("Task");
    rows.push("in-degree");
    rows.push("state");
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        rows.push(graph_.vertex(v).label);
        rows.push(fmt("%d", machine_.indegree(v)));
        rows.push(machine_.removed(v) ? "taken" :
                  ready.contains(v) ? "READY" :
                  cycleDeclared_ ? "BLOCKED" : "waiting");
    }
    addTableBlock(out, "Task plan", 3, rows);
    addChipsBlock(out, "Ready", ready, graph_);
    addChipsBlock(out, "Order", order, graph_);
    addLogBlock(out, log_);

    if (round_ == 1 && machine_.completed()) {
        out.buttons.push(ActionButton{ACT_NEXT_ROUND, "Next round", "N", true});
    } else if (round_ == 2 && machine_.stuck()) {
        out.buttons.push(ActionButton{ACT_IMPOSSIBLE, "Impossible", "I", true});
    }
}

const Graph& Level41Controller::graph() const {
    return graph_;
}

std::string Level41Controller::referenceAnswer() const {
    TopoResult first = runKahn(buildGraph41(1));
    TopoResult second = runKahn(buildGraph41(2));
    return fmt("Round 1 order: %s. Round 2 cycle: %s.",
               labelListToString(buildGraph41(1), first.order).c_str(),
               labelListToString(buildGraph41(2), second.cycle).c_str());
}

ValidationReport Level41Controller::finalValidation() const {
    return report_;
}
