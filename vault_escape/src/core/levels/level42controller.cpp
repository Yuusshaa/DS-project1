#include "level42controller.h"

#include "level_scene_utils.h"

namespace {

IntList queueValues(const Queue<int>& queue) {
    IntList result;
    for (int i = 0; i < queue.size(); ++i) {
        result.push(queue.at(i));
    }
    return result;
}

}

Level42Controller::Level42Controller()
    : LevelController(7), round_(1), selectedCrew_(NONE),
      conflictDeclared_(false) {
    restart();
}

void Level42Controller::restart() {
    state_ = STATE_PLAYING;
    score_.configure(100, 20, false, 0);
    score_.reset();
    round_ = 1;
    selectedCrew_ = NONE;
    conflictDeclared_ = false;
    report_ = ValidationReport();
    log_.clear();
    startRound(1);
}

void Level42Controller::startRound(int round) {
    round_ = round;
    graph_ = buildGraph42(round_);
    machine_.init(graph_, 0);
    selectedCrew_ = NONE;
    conflictDeclared_ = false;
    log_.add(machine_.lastAction());
    advanceToDecision();
}

void Level42Controller::advanceToDecision() {
    while (!machine_.finished() &&
           machine_.pendingKind() != PN_UNCOLORED &&
           machine_.pendingKind() != PN_CONFLICT) {
        if (!machine_.advance()) {
            break;
        }
    }
}

void Level42Controller::finishRoundOne() {
    IntList colours;
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        colours.push(machine_.colour(v));
    }
    report_.merge(validateBipartite(graph_, colours));
    if (!report_.allPassed()) {
        failLevel("Round 1 crew assignment validation failed.");
        return;
    }
    message_ = "Every district has a crew. Continue to the conflict round.";
}

void Level42Controller::declareConflict() {
    if (machine_.pendingKind() != PN_CONFLICT) {
        registerMistake("There is no conflicting edge to declare.");
        return;
    }
    if (!machine_.declareConflict()) {
        registerMistake("Declare only the current same-crew conflict.");
        return;
    }
    conflictDeclared_ = true;
    selectedCrew_ = NONE;
    registerCorrect(machine_.lastAction());
    IntList cycle = machine_.oddCycle();
    report_.merge(validateOddCycle(graph_, cycle));
    clearLevel(report_.allPassed(), false);
}

void Level42Controller::clickVertex(int v) {
    if (!isPlaying()) {
        return;
    }
    if (machine_.pendingKind() != PN_UNCOLORED ||
        v != machine_.pendingNeighbor()) {
        registerMistake("Select the pending uncoloured neighbour.");
        return;
    }
    if (selectedCrew_ == NONE) {
        registerMistake("Choose Crew A or Crew B before assigning this district.");
        return;
    }
    if (!machine_.assign(selectedCrew_)) {
        registerMistake("This district must join the opposite crew.");
        return;
    }
    selectedCrew_ = NONE;
    registerCorrect(machine_.lastAction());
    advanceToDecision();
    if (round_ == 1 && machine_.finished()) {
        finishRoundOne();
    }
}

void Level42Controller::clickEdge(int e) {
    if (!isPlaying()) {
        return;
    }
    if (machine_.pendingKind() == PN_CONFLICT &&
        e == machine_.pendingEdge()) {
        declareConflict();
        return;
    }
    registerMistake("Select the current same-crew conflict edge.");
}

void Level42Controller::pressAction(int actionId) {
    if (!isPlaying()) {
        return;
    }
    if (actionId == ACT_CREW_A || actionId == ACT_CREW_B) {
        selectedCrew_ = actionId == ACT_CREW_A ? 0 : 1;
        message_ = fmt("Crew %c selected.", selectedCrew_ == 0 ? 'A' : 'B');
        return;
    }
    if (actionId == ACT_CONFLICT) {
        declareConflict();
        return;
    }
    if (actionId == ACT_NEXT_ROUND && round_ == 1 && machine_.finished()) {
        startRound(2);
        message_ = "The extra street creates a conflict. Identify its odd cycle.";
        return;
    }
    registerMistake("Choose a crew, declare the current conflict, or continue after round 1.");
}

bool Level42Controller::autoStep(bool) {
    if (!isPlaying()) {
        return false;
    }
    advanceToDecision();
    if (round_ == 1 && machine_.finished()) {
        pressAction(ACT_NEXT_ROUND);
        registerCorrect("Begin round 2.");
        return true;
    }
    if (machine_.pendingKind() == PN_CONFLICT) {
        declareConflict();
        return true;
    }
    if (machine_.pendingKind() != PN_UNCOLORED) {
        return false;
    }
    int colour = 1 - machine_.colour(machine_.currentVertex());
    if (!machine_.assign(colour)) {
        return false;
    }
    registerCorrect(machine_.lastAction());
    advanceToDecision();
    if (round_ == 1 && machine_.finished()) {
        finishRoundOne();
    }
    return true;
}

void Level42Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 4.2 - Divide the Crew";
    out.stageText = round_ == 1 ? "Round 1/2 - Two-colouring" :
                                  "Round 2/2 - Odd-cycle conflict";
    if (machine_.pendingKind() == PN_CONFLICT) {
        out.prompt = "Both ends share a crew. Declare the conflict.";
    } else if (machine_.pendingKind() == PN_UNCOLORED) {
        out.prompt = fmt("Assign %s to the crew opposite %s.",
                         graph_.vertex(machine_.pendingNeighbor()).label.c_str(),
                         graph_.vertex(machine_.currentVertex()).label.c_str());
    } else if (round_ == 1 && machine_.finished()) {
        out.prompt = "The colouring is complete. Continue to round 2.";
    } else {
        out.prompt = "Choose Crew A or Crew B for the pending district.";
    }

    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        int colour = machine_.colour(v);
        if (colour >= 0) {
            out.vertices[v] = VertexView{
                ST_VISITED, colour == 0 ? "A" : "B", colour};
        }
    }
    int current = machine_.currentVertex();
    if (current != NONE) {
        out.vertices[current].style = ST_CURRENT;
    }
    int pending = machine_.pendingNeighbor();
    if (machine_.pendingKind() == PN_UNCOLORED && pending != NONE) {
        out.vertices[pending] = VertexView{ST_FRONTIER, "PENDING", -1};
    }
    if (machine_.pendingKind() == PN_CONFLICT && pending != NONE) {
        out.vertices[pending].style = ST_FRONTIER;
        out.vertices[pending].tag = "CONFLICT";
    }

    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    int conflictEdge = conflictDeclared_ ? machine_.conflictEdge() :
                       machine_.pendingKind() == PN_CONFLICT ?
                           machine_.pendingEdge() : NONE;
    if (conflictEdge != NONE) {
        out.edges[conflictEdge] = EdgeView{ST_REJECTED, "conflict", MARK_CROSS};
    }
    IntList cycle = conflictDeclared_ ? machine_.oddCycle() : IntList();
    for (int i = 0; i + 1 < cycle.size(); ++i) {
        int edgeId = graph_.findEdge(cycle[i], cycle[i + 1]);
        if (edgeId != NONE) {
            out.edges[edgeId] = EdgeView{ST_REJECTED, "odd cycle", MARK_CROSS};
        }
    }

    Vec<std::string> rows;
    rows.push("District");
    rows.push("crew");
    rows.push("state");
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        int colour = machine_.colour(v);
        rows.push(graph_.vertex(v).label);
        rows.push(colour == 0 ? "A" : colour == 1 ? "B" : "-");
        rows.push(v == pending ? "pending" : colour >= 0 ? "assigned" : "waiting");
    }
    addTableBlock(out, "Crew assignments", 3, rows);
    addChipsBlock(out, "BFS queue", queueValues(machine_.queue()), graph_);
    addTextBlock(out, "Selected crew",
                 selectedCrew_ == NONE ? "None" :
                 selectedCrew_ == 0 ? "Crew A" : "Crew B");
    addLogBlock(out, log_);
    out.buttons.push(ActionButton{ACT_CREW_A, "Crew A", "A", true});
    out.buttons.push(ActionButton{ACT_CREW_B, "Crew B", "B", true});
    if (machine_.pendingKind() == PN_CONFLICT) {
        out.buttons.push(ActionButton{ACT_CONFLICT, "Declare conflict", "C", true});
    } else if (round_ == 1 && machine_.finished()) {
        out.buttons.push(ActionButton{ACT_NEXT_ROUND, "Next round", "N", true});
    }
}

const Graph& Level42Controller::graph() const {
    return graph_;
}

std::string Level42Controller::referenceAnswer() const {
    BipartiteResult first = checkBipartite(buildGraph42(1));
    BipartiteResult second = checkBipartite(buildGraph42(2));
    return fmt("Round 1 colouring: %s. Round 2 odd cycle: %s.",
               intListToString(first.colour).c_str(),
               labelListToString(buildGraph42(2), second.oddCycle).c_str());
}

ValidationReport Level42Controller::finalValidation() const {
    return report_;
}
