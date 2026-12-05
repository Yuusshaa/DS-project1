#include "level12controller.h"

#include "level_scene_utils.h"

Level12Controller::Level12Controller()
    : LevelController(1), stage_(0), componentQuestion_(false),
      componentCount_(0) {
    restart();
}

void Level12Controller::restart() {
    graph_ = buildGraph12();
    bfs_.init(graph_, 0);
    dfs_.init(graph_, 5);
    stage_ = 0;
    componentQuestion_ = false;
    componentGroup_.assign(graph_.vertexCount(), NONE);
    componentCount_ = 0;
    cycle_.found = false;
    cycle_.vertices.clear();
    cycle_.edges.clear();
    state_ = STATE_PLAYING;
    score_.configure(100, 20, false, 0);
    score_.reset();
    log_.clear();
    log_.add(bfs_.lastAction());
    message_ = "Expand the front of the BFS queue from Vault.";
}

void Level12Controller::clickVertex(int v) {
    if (!isPlaying()) {
        return;
    }
    if (v < 0 || v >= graph_.vertexCount()) {
        registerMistake("Choose a district in the current traversal.");
        return;
    }
    if (stage_ == 0) {
        if (!bfs_.dequeueAndExpand(v)) {
            registerMistake("Expand the vertex at the front of the queue.");
            return;
        }
        registerCorrect(bfs_.lastAction());
        advanceTraversal();
        return;
    }
    if (stage_ == 1) {
        if (!dfs_.enter(v)) {
            registerMistake(dfs_.mustBacktrack()
                ? "Backtrack because the stack top has no unvisited neighbour."
                : "Choose an unvisited neighbour of the stack top.");
            return;
        }
        registerCorrect(dfs_.lastAction());
        advanceTraversal();
        return;
    }
    if (stage_ == 2 && !componentQuestion_) {
        if (componentGroup_[v] != NONE) {
            registerMistake("Choose a district that has not been assigned to a component.");
            return;
        }
        floodComponent(v);
        registerCorrect(fmt("Flooded component C%d from %s.", componentCount_,
                            graph_.vertex(v).label.c_str()));
        ++componentCount_;
        bool allAssigned = true;
        for (int i = 0; i < componentGroup_.size(); ++i) {
            if (componentGroup_[i] == NONE) {
                allAssigned = false;
                break;
            }
        }
        if (allAssigned) {
            componentQuestion_ = true;
            message_ = "All districts are grouped. How many components are there?";
        }
        return;
    }
    registerMistake("Choose an action for the current scouting stage.");
}

void Level12Controller::clickEdge(int e) {
    if (!isPlaying()) {
        return;
    }
    if (stage_ != 3 || e < 0 || e >= graph_.edgeCount()) {
        registerMistake("Choose a street only during the cycle stage.");
        return;
    }
    CutResult cuts = findBridgesAndArticulation(graph_);
    if (cuts.bridges.contains(e)) {
        registerMistake("That street is a bridge and is not on a cycle.");
        return;
    }
    cycle_ = findCycleUndirected(graph_);
    if (!cycle_.found) {
        registerMistake("No cycle certificate was found for that street.");
        return;
    }
    finishCycle(e);
}

void Level12Controller::pressAction(int actionId) {
    if (!isPlaying()) {
        return;
    }
    if (stage_ == 1 && actionId == ACT_BACKTRACK) {
        if (!dfs_.backtrack()) {
            registerMistake("Backtrack only when the stack top has no unvisited neighbour.");
            return;
        }
        registerCorrect(dfs_.lastAction());
        advanceTraversal();
        return;
    }
    if (stage_ == 2 && componentQuestion_ &&
        actionId >= ACT_OPTION_0 && actionId <= ACT_OPTION_3) {
        int answer = actionId - ACT_OPTION_0;
        if (answer != 1 || componentCount_ != 3) {
            registerMistake("The map has three connected components.");
            return;
        }
        registerCorrect("There are 3 connected components.");
        stage_ = 3;
        message_ = "Choose a street that lies on a cycle.";
        return;
    }
    registerMistake("That action is not available in the current scouting stage.");
}

bool Level12Controller::autoStep(bool) {
    if (!isPlaying()) {
        return false;
    }
    if (stage_ == 0) {
        if (!bfs_.autoStep()) {
            return false;
        }
        registerCorrect(bfs_.lastAction());
        advanceTraversal();
        return true;
    }
    if (stage_ == 1) {
        if (!dfs_.autoStep()) {
            return false;
        }
        registerCorrect(dfs_.lastAction());
        advanceTraversal();
        return true;
    }
    if (stage_ == 2) {
        if (componentQuestion_) {
            pressAction(ACT_OPTION_1);
            return true;
        }
        for (int v = 0; v < graph_.vertexCount(); ++v) {
            if (componentGroup_[v] == NONE) {
                clickVertex(v);
                return true;
            }
        }
        return false;
    }
    CutResult cuts = findBridgesAndArticulation(graph_);
    for (int e = 0; e < graph_.edgeCount(); ++e) {
        if (!cuts.bridges.contains(e)) {
            clickEdge(e);
            return true;
        }
    }
    return false;
}

void Level12Controller::buildScene(Scene& out) const {
    out = Scene();
    out.title = "Level 1.2 - Scout the Districts";
    if (stage_ == 0) {
        out.stageText = "Stage 1/4 - Breadth-first search";
        out.prompt = "Click the front of the queue to expand it.";
    } else if (stage_ == 1) {
        out.stageText = "Stage 2/4 - Depth-first search";
        out.prompt = dfs_.mustBacktrack()
            ? "No unvisited neighbour remains. Backtrack from the stack top."
            : "Enter an unvisited neighbour of the stack top, or backtrack when required.";
    } else if (stage_ == 2) {
        out.stageText = "Stage 3/4 - Connected components";
        out.prompt = componentQuestion_
            ? "How many connected components does the map contain?"
            : "Click an unassigned district to flood-fill its component.";
    } else {
        out.stageText = "Stage 4/4 - Find a cycle";
        out.prompt = "Click a street that lies on a cycle. Bridges are not valid.";
    }

    out.vertices.assign(graph_.vertexCount(), VertexView{ST_NEUTRAL, "", -1});
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        VertexView view = {ST_NEUTRAL, "", -1};
        if (stage_ == 0 && bfs_.discovered(v)) {
            view.style = ST_VISITED;
            view.tag = fmt("L%d", bfs_.dist(v));
            if (v == bfs_.queueFront()) {
                view.style = ST_CURRENT;
            }
        } else if (stage_ == 1 && dfs_.visited(v)) {
            view.style = ST_VISITED;
            view.tag = fmt("d%d", dfs_.disc(v));
            if (dfs_.stack().contains(v)) {
                view.style = ST_CURRENT;
            }
        } else if (stage_ >= 2 && componentGroup_[v] != NONE) {
            view.style = ST_ACCEPTED;
            view.group = componentGroup_[v];
            view.tag = fmt("C%d", componentGroup_[v] + 1);
        }
        if (stage_ == 3 && cycle_.vertices.contains(v)) {
            view.style = ST_REJECTED;
            view.tag = "cycle";
        }
        out.vertices[v] = view;
    }

    out.edges.assign(graph_.edgeCount(), EdgeView{ST_NEUTRAL, "", MARK_NONE});
    if (stage_ == 0) {
        for (int v = 0; v < graph_.vertexCount(); ++v) {
            int edge = bfs_.parentEdge(v);
            if (edge != NONE) {
                out.edges[edge] = EdgeView{ST_ACCEPTED, "", MARK_CHECK};
            }
        }
    }
    if (stage_ == 3) {
        for (int i = 0; i < cycle_.edges.size(); ++i) {
            int edge = cycle_.edges[i];
            out.edges[edge] = EdgeView{ST_REJECTED, "cycle", MARK_CROSS};
        }
    }

    if (stage_ == 0) {
        IntList queue;
        for (int i = 0; i < bfs_.queue().size(); ++i) {
            queue.push(bfs_.queue().at(i));
        }
        addChipsBlock(out, "Queue", queue, graph_);
        Vec<std::string> rows;
        rows.push("Vertex");
        rows.push("Layer");
        rows.push("Parent");
        for (int v = 0; v < graph_.vertexCount(); ++v) {
            rows.push(graph_.vertex(v).label);
            rows.push(bfs_.dist(v) == INF_DIST ? "INF" : fmt("%d", bfs_.dist(v)));
            int parent = bfs_.parent(v);
            rows.push(parent == NONE ? "-" : graph_.vertex(parent).label);
        }
        addTableBlock(out, "BFS state", 3, rows);
    } else if (stage_ == 1) {
        addChipsBlock(out, "DFS stack", dfs_.stack(), graph_);
        Vec<std::string> rows;
        rows.push("Vertex");
        rows.push("Discovery");
        rows.push("Finish");
        for (int v = 0; v < graph_.vertexCount(); ++v) {
            rows.push(graph_.vertex(v).label);
            rows.push(dfs_.disc(v) == NONE ? "-" : fmt("%d", dfs_.disc(v)));
            rows.push(dfs_.fin(v) == NONE ? "-" : fmt("%d", dfs_.fin(v)));
        }
        addTableBlock(out, "DFS state", 3, rows);
        if (dfs_.mustBacktrack()) {
            out.buttons.push(ActionButton{ACT_BACKTRACK, "Backtrack", "B", true});
        }
    } else if (stage_ == 2) {
        Vec<std::string> rows;
        rows.push("District");
        rows.push("Component");
        for (int v = 0; v < graph_.vertexCount(); ++v) {
            rows.push(graph_.vertex(v).label);
            rows.push(componentGroup_[v] == NONE ? "-" :
                      fmt("C%d", componentGroup_[v] + 1));
        }
        addTableBlock(out, "Component assignments", 2, rows);
        addTextBlock(out, "Components", fmt("%d assigned", componentCount_));
        if (componentQuestion_) {
            const char* values[] = {"2", "3", "4", "5"};
            for (int i = 0; i < 4; ++i) {
                out.buttons.push(ActionButton{ACT_OPTION_0 + i, values[i],
                                              fmt("%d", i + 1), true});
            }
        }
    } else {
        Vec<std::string> rows;
        rows.push("Street");
        rows.push("Status");
        CutResult cuts = findBridgesAndArticulation(graph_);
        for (int e = 0; e < graph_.edgeCount(); ++e) {
            const Edge& edge = graph_.edge(e);
            rows.push(fmt("%s-%s", graph_.vertex(edge.from).label.c_str(),
                          graph_.vertex(edge.to).label.c_str()));
            rows.push(cuts.bridges.contains(e) ? "bridge" : "on a cycle");
        }
        addTableBlock(out, "Cycle candidates", 2, rows);
        if (cycle_.found) {
            addTextBlock(out, "Cycle", routeLabels(graph_, cycle_.vertices));
        }
    }
    addLogBlock(out, log_);
}

const Graph& Level12Controller::graph() const {
    return graph_;
}

std::string Level12Controller::referenceAnswer() const {
    ComponentsResult components = connectedComponents(graph_);
    CycleResult cycle = findCycleUndirected(graph_);
    return fmt("BFS: %s. DFS: %s. Components: %d. Cycle: %s.",
               labelListToString(graph_, bfs_.order()).c_str(),
               labelListToString(graph_, dfs_.order()).c_str(),
               components.count,
               cycle.found ? routeLabels(graph_, cycle.vertices).c_str() : "none");
}

ValidationReport Level12Controller::finalValidation() const {
    ValidationReport report;
    IntList bfsParents;
    IntList bfsParentEdges;
    IntList dfsParents;
    IntList dfsParentEdges;
    for (int v = 0; v < graph_.vertexCount(); ++v) {
        bfsParents.push(bfs_.parent(v));
        bfsParentEdges.push(bfs_.parentEdge(v));
        int parent = dfs_.parent(v);
        dfsParents.push(parent);
        dfsParentEdges.push(parent == NONE ? NONE : graph_.findEdge(parent, v));
    }
    report.merge(validateTraversal(graph_, 0, bfs_.order(), bfsParents,
                                   bfsParentEdges, true));
    report.merge(validateTraversal(graph_, 5, dfs_.order(), dfsParents,
                                   dfsParentEdges, false));
    report.merge(validateComponents(graph_, componentGroup_, componentCount_));
    report.merge(validateCycle(graph_, cycle_.vertices));
    return report;
}

void Level12Controller::floodComponent(int source) {
    Queue<int> queue;
    componentGroup_[source] = componentCount_;
    queue.push(source);
    while (!queue.empty()) {
        int current = queue.pop();
        const Vec<AdjEntry>& entries = graph_.adj(current);
        for (int i = 0; i < entries.size(); ++i) {
            int next = entries[i].to;
            if (componentGroup_[next] == NONE) {
                componentGroup_[next] = componentCount_;
                queue.push(next);
            }
        }
    }
}

void Level12Controller::finishCycle(int edgeId) {
    registerCorrect(fmt("Street e%d lies on cycle %s.", edgeId,
                        routeLabels(graph_, cycle_.vertices).c_str()));
    clearLevel(finalValidation().allPassed(), true);
}

void Level12Controller::advanceTraversal() {
    if (stage_ == 0 && bfs_.finished()) {
        stage_ = 1;
        log_.add(dfs_.lastAction());
        message_ = "BFS complete. Explore from Dock using depth-first search.";
    } else if (stage_ == 1 && dfs_.finished()) {
        stage_ = 2;
        message_ = "DFS complete. Assign each connected component.";
    }
}
