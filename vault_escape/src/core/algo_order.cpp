#include "algorithms.h"

#include "sorting.h"

#include <stdexcept>

namespace {

struct DfsFrame {
    int vertex;
    int nextAdjacency;
};

IntList queueToList(const Queue<int>& queue) {
    IntList values;
    for (int i = 0; i < queue.size(); ++i) {
        values.push(queue.at(i));
    }
    return values;
}

IntList makeOddCycle(const IntList& parent, int current, int neighbor) {
    IntList fromCurrent;
    IntList fromNeighbor;
    int vertex = current;
    while (vertex != NONE) {
        fromCurrent.push(vertex);
        vertex = parent[vertex];
    }
    vertex = neighbor;
    while (vertex != NONE) {
        fromNeighbor.push(vertex);
        vertex = parent[vertex];
    }

    int currentLca = NONE;
    int neighborLca = NONE;
    for (int i = 0; i < fromCurrent.size() && currentLca == NONE; ++i) {
        for (int j = 0; j < fromNeighbor.size(); ++j) {
            if (fromCurrent[i] == fromNeighbor[j]) {
                currentLca = i;
                neighborLca = j;
                break;
            }
        }
    }
    if (currentLca == NONE) {
        return IntList();
    }
    IntList cycle;
    for (int i = 0; i <= currentLca; ++i) {
        cycle.push(fromCurrent[i]);
    }
    for (int i = neighborLca - 1; i >= 0; --i) {
        cycle.push(fromNeighbor[i]);
    }
    cycle.push(current);
    return cycle;
}

IntList findRemainingDirectedCycle(const Graph& graph, const IntList& removed) {
    IntList state;
    IntList parent;
    IntList discovery;
    state.assign(graph.vertexCount(), 0);
    parent.assign(graph.vertexCount(), NONE);
    discovery.assign(graph.vertexCount(), NONE);
    Vec<DfsFrame> frames;
    int timer = 0;

    for (int source = 0; source < graph.vertexCount(); ++source) {
        if (removed[source] != 0 || state[source] != 0) {
            continue;
        }
        state[source] = 1;
        discovery[source] = ++timer;
        DfsFrame first = {source, 0};
        frames.push(first);

        while (!frames.empty()) {
            DfsFrame& frame = frames.back();
            const Vec<AdjEntry>& entries = graph.adj(frame.vertex);
            if (frame.nextAdjacency == entries.size()) {
                state[frame.vertex] = 2;
                frames.pop();
                continue;
            }
            int current = frame.vertex;
            AdjEntry next = entries[frame.nextAdjacency++];
            if (removed[next.to] != 0) {
                continue;
            }
            if (state[next.to] == 0) {
                parent[next.to] = current;
                state[next.to] = 1;
                discovery[next.to] = ++timer;
                DfsFrame child = {next.to, 0};
                frames.push(child);
                continue;
            }
            if (state[next.to] != 1 || discovery[next.to] > discovery[current]) {
                continue;
            }

            IntList chain;
            int vertex = current;
            while (vertex != next.to && vertex != NONE) {
                chain.push(vertex);
                vertex = parent[vertex];
            }
            if (vertex == NONE) {
                continue;
            }
            chain.push(next.to);
            IntList cycle;
            for (int i = chain.size() - 1; i >= 0; --i) {
                cycle.push(chain[i]);
            }
            cycle.push(next.to);
            return cycle;
        }
    }
    return IntList();
}

void appendTrace(TraceLog* trace, const std::string& action, const std::string& state) {
    if (trace != 0) {
        trace->add(action);
        trace->add(state);
    }
}

}

void KahnMachine::init(const Graph& g) {
    if (!g.isFullyDirected()) {
        throw std::invalid_argument("Kahn topological sort requires a directed graph");
    }
    graph_ = &g;
    indegree_.assign(g.vertexCount(), 0);
    removed_.assign(g.vertexCount(), 0);
    available_.assign(g.vertexCount(), 0);
    readyQueue_.clear();
    readyView_.clear();
    order_.clear();
    stepCount_ = 0;
    readyCount_ = 0;
    for (int e = 0; e < g.edgeCount(); ++e) {
        ++indegree_[g.edge(e).to];
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (indegree_[v] == 0) {
            available_[v] = 1;
            readyQueue_.push(v);
            ++readyCount_;
        }
    }
    lastAction_ = fmt("Initialize Kahn with %d available vertices", readyCount_);
}

bool KahnMachine::finished() const {
    return completed() || stuck();
}

bool KahnMachine::completed() const {
    return order_.size() == graph_->vertexCount();
}

bool KahnMachine::stuck() const {
    return !completed() && readyCount_ == 0;
}

int KahnMachine::indegree(int v) const {
    return indegree_[v];
}

bool KahnMachine::removed(int v) const {
    return removed_[v] != 0;
}

const IntList& KahnMachine::ready() const {
    readyView_.clear();
    for (int i = 0; i < readyQueue_.size(); ++i) {
        int v = readyQueue_.at(i);
        if (available_[v] != 0) {
            readyView_.push(v);
        }
    }
    return readyView_;
}

bool KahnMachine::isAvailable(int v) const {
    return v >= 0 && v < graph_->vertexCount() &&
           available_[v] != 0;
}

bool KahnMachine::take(int v) {
    if (!isAvailable(v)) {
        return false;
    }
    available_[v] = 0;
    --readyCount_;
    removed_[v] = 1;
    order_.push(v);
    const Vec<AdjEntry>& entries = graph_->adj(v);
    for (int i = 0; i < entries.size(); ++i) {
        int next = entries[i].to;
        --indegree_[next];
        if (indegree_[next] == 0) {
            available_[next] = 1;
            readyQueue_.push(next);
            ++readyCount_;
        }
    }
    ++stepCount_;
    lastAction_ = fmt("Take %s", graph_->vertex(v).label.c_str());
    return true;
}

bool KahnMachine::autoStep() {
    while (!readyQueue_.empty()) {
        int v = readyQueue_.pop();
        if (available_[v] != 0) {
            return take(v);
        }
    }
    return false;
}

const IntList& KahnMachine::order() const {
    return order_;
}

IntList KahnMachine::remainingVertices() const {
    IntList result;
    for (int v = 0; v < graph_->vertexCount(); ++v) {
        if (removed_[v] == 0) {
            result.push(v);
        }
    }
    return result;
}

IntList KahnMachine::cycleCertificate() const {
    return stuck() ? findRemainingDirectedCycle(*graph_, removed_) : IntList();
}

int KahnMachine::stepCount() const {
    return stepCount_;
}

std::string KahnMachine::lastAction() const {
    return lastAction_;
}

std::string KahnMachine::stateString() const {
    return fmt("ready=%s order=%s indegree=%s removed=%s",
               intListToString(ready()).c_str(), intListToString(order_).c_str(),
               intListToString(indegree_).c_str(), intListToString(removed_).c_str());
}

TopoResult runKahn(const Graph& g, TraceLog* trace) {
    KahnMachine machine;
    machine.init(g);
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        appendTrace(trace, machine.lastAction(), machine.stateString());
    }
    TopoResult result;
    result.ok = machine.completed();
    result.order = machine.order();
    result.remaining = machine.remainingVertices();
    result.cycle = machine.cycleCertificate();
    return result;
}

void BipartiteMachine::init(const Graph& g, int root) {
    if (!g.isFullyUndirected()) {
        throw std::invalid_argument("Bipartite check requires an undirected graph");
    }
    g.vertex(root);
    graph_ = &g;
    colour_.assign(g.vertexCount(), -1);
    parent_.assign(g.vertexCount(), NONE);
    parentEdge_.assign(g.vertexCount(), NONE);
    queue_.clear();
    current_ = NONE;
    cursor_ = 0;
    pendingNeighbor_ = NONE;
    pendingEdge_ = NONE;
    pendingKind_ = PN_NONE;
    conflictEdge_ = NONE;
    conflictDeclared_ = false;
    oddCycle_.clear();
    stepCount_ = 0;
    colour_[root] = 0;
    queue_.push(root);
    lastAction_ = fmt("Start two-colouring at %s with colour 0",
                      g.vertex(root).label.c_str());
}

bool BipartiteMachine::finished() const {
    return conflictDeclared_ ||
           (queue_.empty() && current_ == NONE && pendingKind_ == PN_NONE);
}

int BipartiteMachine::currentVertex() const {
    return current_;
}

int BipartiteMachine::pendingNeighbor() const {
    return pendingNeighbor_;
}

int BipartiteMachine::pendingEdge() const {
    return pendingEdge_;
}

int BipartiteMachine::pendingKind() const {
    return pendingKind_;
}

bool BipartiteMachine::assign(int colourValue) {
    if (pendingKind_ != PN_UNCOLORED || colourValue < 0 || colourValue > 1 ||
        colourValue != 1 - colour_[current_]) {
        return false;
    }
    colour_[pendingNeighbor_] = colourValue;
    parent_[pendingNeighbor_] = current_;
    parentEdge_[pendingNeighbor_] = pendingEdge_;
    queue_.push(pendingNeighbor_);
    lastAction_ = fmt("Colour %s with %d",
                      graph_->vertex(pendingNeighbor_).label.c_str(), colourValue);
    pendingNeighbor_ = NONE;
    pendingEdge_ = NONE;
    pendingKind_ = PN_NONE;
    ++cursor_;
    ++stepCount_;
    return true;
}

bool BipartiteMachine::declareConflict() {
    if (pendingKind_ != PN_CONFLICT) {
        return false;
    }
    conflictDeclared_ = true;
    conflictEdge_ = pendingEdge_;
    buildOddCycle();
    ++stepCount_;
    lastAction_ = fmt("Declare colour conflict on edge %d", conflictEdge_);
    return true;
}

bool BipartiteMachine::advance() {
    if (conflictDeclared_ || pendingKind_ == PN_UNCOLORED ||
        pendingKind_ == PN_CONFLICT) {
        return false;
    }
    bool moved = false;
    if (pendingKind_ == PN_OK) {
        pendingKind_ = PN_NONE;
        pendingNeighbor_ = NONE;
        pendingEdge_ = NONE;
        ++cursor_;
        moved = true;
    }

    while (true) {
        if (current_ == NONE) {
            if (queue_.empty()) {
                return moved;
            }
            current_ = queue_.pop();
            cursor_ = 0;
            moved = true;
        }
        const Vec<AdjEntry>& entries = graph_->adj(current_);
        if (cursor_ >= entries.size()) {
            current_ = NONE;
            moved = true;
            continue;
        }

        const AdjEntry& entry = entries[cursor_];
        int neighbor = entry.to;
        if (colour_[neighbor] == -1) {
            pendingNeighbor_ = neighbor;
            pendingEdge_ = entry.edgeId;
            pendingKind_ = PN_UNCOLORED;
            lastAction_ = fmt("Examine %s -> %s: uncoloured",
                              graph_->vertex(current_).label.c_str(),
                              graph_->vertex(neighbor).label.c_str());
            ++stepCount_;
            return true;
        }
        if (colour_[neighbor] == colour_[current_]) {
            pendingNeighbor_ = neighbor;
            pendingEdge_ = entry.edgeId;
            conflictEdge_ = entry.edgeId;
            pendingKind_ = PN_CONFLICT;
            lastAction_ = fmt("Conflict on edge %d (%s-%s)",
                              entry.edgeId, graph_->vertex(current_).label.c_str(),
                              graph_->vertex(neighbor).label.c_str());
            ++stepCount_;
            return true;
        }
        moved = true;
        ++cursor_;
        lastAction_ = fmt("Confirm opposite colours across edge %d", entry.edgeId);
    }
}

bool BipartiteMachine::autoStep() {
    if (finished()) {
        return false;
    }
    if (pendingKind_ == PN_CONFLICT) {
        return declareConflict();
    }
    if (pendingKind_ == PN_UNCOLORED) {
        return assign(1 - colour_[current_]);
    }
    return advance();
}

int BipartiteMachine::colour(int v) const {
    return colour_[v];
}

const Queue<int>& BipartiteMachine::queue() const {
    return queue_;
}

bool BipartiteMachine::bipartiteSoFar() const {
    return !conflictDeclared_ && pendingKind_ != PN_CONFLICT;
}

int BipartiteMachine::conflictEdge() const {
    return conflictEdge_;
}

IntList BipartiteMachine::oddCycle() const {
    return conflictDeclared_ ? oddCycle_ : IntList();
}

int BipartiteMachine::stepCount() const {
    return stepCount_;
}

std::string BipartiteMachine::lastAction() const {
    return lastAction_;
}

std::string BipartiteMachine::stateString() const {
    return fmt("current=%d pending=%d kind=%d queue=%s colour=%s",
               current_, pendingNeighbor_, pendingKind_,
               intListToString(queueToList(queue_)).c_str(),
               intListToString(colour_).c_str());
}

void BipartiteMachine::buildOddCycle() {
    oddCycle_ = makeOddCycle(parent_, current_, pendingNeighbor_);
}

BipartiteResult checkBipartite(const Graph& g, TraceLog* trace) {
    if (!g.isFullyUndirected()) {
        throw std::invalid_argument("Bipartite check requires an undirected graph");
    }
    BipartiteResult result;
    result.bipartite = true;
    result.colour.assign(g.vertexCount(), -1);
    result.conflictEdge = NONE;
    IntList parent;
    parent.assign(g.vertexCount(), NONE);
    Queue<int> queue;
    for (int root = 0; root < g.vertexCount(); ++root) {
        if (result.colour[root] != -1) {
            continue;
        }
        if (trace != 0) {
            trace->add(fmt("Start two-colouring at %s with colour 0",
                           g.vertex(root).label.c_str()));
        }
        result.colour[root] = 0;
        queue.push(root);
        while (!queue.empty()) {
            int current = queue.pop();
            const Vec<AdjEntry>& entries = g.adj(current);
            for (int i = 0; i < entries.size(); ++i) {
                int neighbor = entries[i].to;
                if (result.colour[neighbor] == -1) {
                    result.colour[neighbor] = 1 - result.colour[current];
                    parent[neighbor] = current;
                    queue.push(neighbor);
                    if (trace != 0) {
                        trace->add(fmt("Colour %s with %d",
                                       g.vertex(neighbor).label.c_str(),
                                       result.colour[neighbor]));
                    }
                } else if (result.colour[neighbor] == result.colour[current]) {
                    result.bipartite = false;
                    result.conflictEdge = entries[i].edgeId;
                    result.oddCycle = makeOddCycle(parent, current, neighbor);
                    if (trace != 0) {
                        trace->add(fmt("Conflict on edge %d (%s-%s)",
                                       entries[i].edgeId,
                                       g.vertex(current).label.c_str(),
                                       g.vertex(neighbor).label.c_str()));
                    }
                    return result;
                }
            }
        }
    }
    return result;
}
