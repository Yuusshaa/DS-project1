#include "level21controller.h"

#include "level_scene_utils.h"

Level21Controller::Level21Controller() : LevelController(2) {
    restart();
}

void Level21Controller::restart() {
    graph_ = buildGraph21();
    machine_.init(graph_, 0);
    route_.clear();
    stage_ = 0;
    currentVertex_ = 0;
    routeCost_ = 0;
    state_ = STATE_PLAYING;
    message_ = "Settle the district with the smallest tentative distance.";
    score_.configure(ScoreManager::routeHeatCapacity(15), 2, true, 15);
    score_.reset();
    log_.clear();
    log_.add(machine_.lastAction());
}

void Level21Controller::clickVertex(int v) {
    if (!isPlaying()) {
        return;
    }
    if (stage_ == 0) {
        if (!machine_.settle(v)) {
            registerMistake("Choose an unsettled district with minimum tentative distance.");
            return;
        }
        registerCorrect(machine_.lastAction());
        finishSelectionStage();
        return;
    }
    moveTo(v, false);
}

void Level21Controller::clickEdge(int) {
    if (!isPlaying()) {
        return;
    }
    registerMistake("Walk between connected districts by clicking vertices.");
}

void Level21Controller::pressAction(int) {
    if (!isPlaying()) {
        return;
    }
    registerMistake("Choose a district or continue walking the route.");
}

bool Level21Controller::autoStep(bool assisted) {
    if (!isPlaying()) {
        return false;
    }
    if (stage_ == 0) {
        if (!machine_.autoStep()) {
            finishSelectionStage();
            return false;
        }
        registerCorrect(machine_.lastAction());
        finishSelectionStage();
        return true;
    }
    int next = automaticNextVertex();
    if (next == NONE) {
        return false;
    }
    return moveTo(next, assisted);
}

bool Level21Controller::moveTo(int vertex, bool assisted) {
    if (vertex < 0 || vertex >= graph_.vertexCount() ||
        !graph_.hasEdge(currentVertex_, vertex)) {
        registerMistake("Move along a street connected to the current district.");
        return false;
    }
    int edgeId = graph_.findEdge(currentVertex_, vertex);
    const Edge& edge = graph_.edge(edgeId);
    routeCost_ += edge.weight;
    score_.setRouteCost(routeCost_);
    currentVertex_ = vertex;
    route_.push(vertex);
    if (!assisted) {
        score_.addHeat(edge.weight);
    }
    registerCorrect(fmt("Travel to %s (cost %d).",
                        graph_.vertex(vertex).label.c_str(), edge.weight));
    if (score_.exhausted()) {
        failLevel("Heat capacity exhausted before reaching Air.");
        return true;
    }
    if (vertex == 6) {
        finishRoute();
    }
    return true;
}

int Level21Controller::automaticNextVertex() const {
    DijkstraResult fromCurrent = runDijkstra(graph_, currentVertex_);
    if (!fromCurrent.ok || fromCurrent.dist[6] == INF_DIST) {
        return NONE;
    }
    IntList reversePath;
    int vertex = 6;
    while (vertex != currentVertex_) {
        reversePath.push(vertex);
        vertex = fromCurrent.parent[vertex];
        if (vertex == NONE || reversePath.size() > graph_.vertexCount()) {
            return NONE;
        }
    }
    return reversePath.empty() ? NONE : reversePath.back();
}

void Level21Controller::finishSelectionStage() {
    if (stage_ == 0 && machine_.finished()) {
        stage_ = 1;
        currentVertex_ = 0;
        route_.clear();
        route_.push(currentVertex_);
        registerCorrect("All districts are settled. Walk from Vault to Air.");
    }
}

void Level21Controller::finishRoute() {
    ValidationReport report = finalValidation();
    clearLevel(report.allPassed(), routeCost_ == 15);
}

ValidationReport Level21Controller::validateShortestPaths() const {
    IntList distances;
    IntList parents;
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        distances.push(machine_.dist(v));
        parents.push(machine_.parent(v));
    }
    return ::validateShortestPaths(graph_, 0, distances, parents);
}

void Level21Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 2.1 - Fastest Escape";
    out.stageText = stage_ == 0     ? "Stage 1/2 - Dijkstra" : "Stage 2/2 - Route to Air";
    out.prompt = stage_ == 0
        ? "Choose an unsettled district with the minimum tentative distance."
        : "Walk from Vault to Air along connected streets.";

    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        int distance = machine_.dist(v);
        VertexView view = {ST_NEUTRAL,
                           distance == INF_DIST ? "-" : fmt("d=%d", distance), -1};
        if (machine_.settled(v)) {
            view.style = ST_VISITED;
        } else if (distance != INF_DIST) {
            view.style = ST_FRONTIER;
        }
        if (stage_ == 1 && route_.contains(v)) {
            view.style = ST_ACCEPTED;
        }
        if (v == currentVertex_ && stage_ == 1) {
            view.style = ST_CURRENT;
        }
        out.vertices[v] = view;
    }

    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    for (int i = 0; i + 1 < route_.size(); ++i) {
        int edgeId = graph_.findEdge(route_[i], route_[i + 1]);
        if (edgeId != NONE) {
            out.edges[edgeId] = EdgeView{ST_ACCEPTED,
                                         fmt("%d", graph_.edge(edgeId).weight),
                                         MARK_CHECK};
        }
    }
    const IntList& relaxed = machine_.lastRelaxedEdges();
    for (int i = 0; i < relaxed.size(); ++i) {
        int edgeId = relaxed[i];
        if (edgeId >= 0 && edgeId < out.edges.size()) {
            out.edges[edgeId] = EdgeView{ST_ACCEPTED,
                                         fmt("%d", graph_.edge(edgeId).weight),
                                         MARK_CHECK};
        }
    }

    Vec<std::string> rows;
    rows.push("District");
    rows.push("dist");
    rows.push("prev");
    rows.push("state");
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        rows.push(graph_.vertex(v).label);
        rows.push(machine_.dist(v) == INF_DIST ? "INF" :
                  fmt("%d", machine_.dist(v)));
        int parent = machine_.parent(v);
        rows.push(parent == NONE ? "-" : graph_.vertex(parent).label);
        rows.push(machine_.settled(v) ? "settled" :
                  machine_.dist(v) == INF_DIST ? "unseen" : "frontier");
    }
    addTableBlock(out, "Shortest-path state", 4, rows);
    addChipsBlock(out, "Settle order", machine_.settleOrder(), graph_);
    addTextBlock(out, "Route", fmt("%s  |  cost %d  |  heat %d/%d",
                                   routeLabels(graph_, route_).c_str(), routeCost_,
                                   score_.heat(), score_.heatCapacity()));
    addLogBlock(out, log_);
}

const Graph& Level21Controller::graph() const {
    return graph_;
}

std::string Level21Controller::referenceAnswer() const {
    IntList path = machine_.pathTo(6);
    return fmt("Optimal route: %s (cost %d).", routeLabels(graph_, path).c_str(),
               machine_.dist(6));
}

ValidationReport Level21Controller::finalValidation() const {
    ValidationReport report = validateShortestPaths();
    report.merge(validateRoute(graph_, route_, routeCost_));
    return report;
}
