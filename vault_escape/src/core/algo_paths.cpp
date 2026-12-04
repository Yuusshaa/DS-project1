#include "algorithms.h"

#include <stdexcept>

namespace {

std::string heapState(const MinHeap& heap) {
    std::string result("[");
    for (int i = 0; i < heap.size(); ++i) {
        if (i > 0) {
            result += ", ";
        }
        HeapItem item = heap.at(i);
        result += fmt("(%d,%d,%d)", item.key, item.a, item.b);
    }
    result += "]";
    return result;
}

void appendTrace(TraceLog* trace, const std::string& action, const std::string& state) {
    if (trace != 0) {
        trace->add(action);
        trace->add(state);
    }
}

}

bool DijkstraMachine::init(const Graph& g, int source) {
    g.vertex(source);
    graph_ = &g;
    source_ = source;
    int n = g.vertexCount();
    dist_.assign(n, INF_DIST);
    parent_.assign(n, NONE);
    parentEdge_.assign(n, NONE);
    settled_.assign(n, 0);
    settleOrder_.clear();
    lastRelaxedEdges_.clear();
    heap_.clear();
    stepCount_ = 0;
    error_.clear();

    if (g.hasNegativeWeight()) {
        error_ = "Dijkstra requires non-negative edge weights";
        lastAction_ = error_;
        return false;
    }

    dist_[source] = 0;
    heap_.push(0, source);
    lastAction_ = fmt("Start Dijkstra at %s", g.vertex(source).label.c_str());
    return true;
}

std::string DijkstraMachine::error() const {
    return error_;
}

bool DijkstraMachine::finished() const {
    return minTentative() == INF_DIST;
}

int DijkstraMachine::minTentative() const {
    int result = INF_DIST;
    for (int v = 0; v < dist_.size(); ++v) {
        if (settled_[v] == 0 && dist_[v] < result) {
            result = dist_[v];
        }
    }
    return result;
}

bool DijkstraMachine::isValidChoice(int v) const {
    return v >= 0 && v < dist_.size() && settled_[v] == 0 &&
           dist_[v] != INF_DIST && dist_[v] == minTentative();
}

IntList DijkstraMachine::validChoices() const {
    IntList choices;
    int minimum = minTentative();
    if (minimum == INF_DIST) {
        return choices;
    }
    for (int v = 0; v < dist_.size(); ++v) {
        if (settled_[v] == 0 && dist_[v] == minimum) {
            choices.push(v);
        }
    }
    return choices;
}

bool DijkstraMachine::settle(int v) {
    if (!isValidChoice(v)) {
        return false;
    }
    return settleMinimum(v);
}

bool DijkstraMachine::settleMinimum(int v) {
    settled_[v] = 1;
    settleOrder_.push(v);
    lastRelaxedEdges_.clear();
    const Vec<AdjEntry>& entries = graph_->adj(v);
    for (int i = 0; i < entries.size(); ++i) {
        const AdjEntry& entry = entries[i];
        int next = entry.to;
        if (settled_[next] != 0) {
            continue;
        }
        long long candidate = static_cast<long long>(dist_[v]) + graph_->edge(entry.edgeId).weight;
        if (candidate < dist_[next] && candidate < INF_DIST) {
            dist_[next] = static_cast<int>(candidate);
            parent_[next] = v;
            parentEdge_[next] = entry.edgeId;
            heap_.push(dist_[next], next);
            lastRelaxedEdges_.push(entry.edgeId);
        }
    }

    ++stepCount_;
    lastAction_ = fmt("Settle %s at distance %d; relaxed edges %s",
                      graph_->vertex(v).label.c_str(), dist_[v],
                      intListToString(lastRelaxedEdges_).c_str());
    return true;
}

bool DijkstraMachine::autoStep() {
    while (!heap_.empty()) {
        HeapItem item = heap_.pop();
        if (item.a < 0 || item.a >= dist_.size() || settled_[item.a] != 0 ||
            item.key != dist_[item.a]) {
            continue;
        }
        return settleMinimum(item.a);
    }
    return false;
}

int DijkstraMachine::dist(int v) const {
    return dist_[v];
}

int DijkstraMachine::parent(int v) const {
    return parent_[v];
}

int DijkstraMachine::parentEdge(int v) const {
    return parentEdge_[v];
}

bool DijkstraMachine::settled(int v) const {
    return settled_[v] != 0;
}

const IntList& DijkstraMachine::settleOrder() const {
    return settleOrder_;
}

const IntList& DijkstraMachine::lastRelaxedEdges() const {
    return lastRelaxedEdges_;
}

IntList DijkstraMachine::pathTo(int v) const {
    IntList path;
    if (v < 0 || v >= dist_.size() || dist_[v] == INF_DIST) {
        return path;
    }

    IntList reversed;
    int current = v;
    for (int steps = 0; steps <= dist_.size() && current != NONE; ++steps) {
        reversed.push(current);
        if (current == source_) {
            break;
        }
        current = parent_[current];
    }
    if (reversed.empty() || reversed.back() != source_) {
        return path;
    }
    for (int i = reversed.size() - 1; i >= 0; --i) {
        path.push(reversed[i]);
    }
    return path;
}

int DijkstraMachine::stepCount() const {
    return stepCount_;
}

std::string DijkstraMachine::lastAction() const {
    return lastAction_;
}

std::string DijkstraMachine::stateString() const {
    return fmt("dist=%s settled=%s order=%s heap=%s",
               intListToString(dist_).c_str(),
               intListToString(settled_).c_str(),
               intListToString(settleOrder_).c_str(),
               heapState(heap_).c_str());
}

DijkstraResult runDijkstra(const Graph& g, int source, TraceLog* trace) {
    DijkstraMachine machine;
    DijkstraResult result;
    result.ok = machine.init(g, source);
    result.error = machine.error();
    if (!result.ok) {
        return result;
    }
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        appendTrace(trace, machine.lastAction(), machine.stateString());
    }

    for (int v = 0; v < g.vertexCount(); ++v) {
        result.dist.push(machine.dist(v));
        result.parent.push(machine.parent(v));
        result.parentEdge.push(machine.parentEdge(v));
    }
    result.settleOrder = machine.settleOrder();
    return result;
}

void BellmanFordMachine::init(const Graph& g, int source) {
    g.vertex(source);
    graph_ = &g;
    source_ = source;
    arcs_.clear();
    dist_.assign(g.vertexCount(), INF_DIST);
    parent_.assign(g.vertexCount(), NONE);
    pass_ = 1;
    nextArc_ = 0;
    lastPassChanges_ = 0;
    lastUpdated_ = NONE;
    stepCount_ = 0;
    negativeCycleDetected_ = false;
    finished_ = false;
    negativeCycle_.clear();

    for (int edgeId = 0; edgeId < g.edgeCount(); ++edgeId) {
        const Edge& edge = g.edge(edgeId);
        Arc forward = {edge.from, edge.to, edge.weight, edge.id};
        arcs_.push(forward);
        if (!edge.directed) {
            Arc backward = {edge.to, edge.from, edge.weight, edge.id};
            arcs_.push(backward);
        }
    }

    dist_[source] = 0;
    if (arcs_.empty()) {
        finished_ = true;
    }
    lastAction_ = fmt("Start Bellman-Ford at %s", g.vertex(source).label.c_str());
}

bool BellmanFordMachine::finished() const {
    return finished_;
}

int BellmanFordMachine::arcCount() const {
    return arcs_.size();
}

const Arc& BellmanFordMachine::arc(int i) const {
    return arcs_[i];
}

int BellmanFordMachine::passNumber() const {
    return pass_;
}

int BellmanFordMachine::nextArc() const {
    return nextArc_;
}

bool BellmanFordMachine::nextArcSourceReachable() const {
    return !finished_ && nextArc_ < arcs_.size() && dist_[arcs_[nextArc_].from] != INF_DIST;
}

bool BellmanFordMachine::nextArcWouldRelax() const {
    if (!nextArcSourceReachable()) {
        return false;
    }
    const Arc& current = arcs_[nextArc_];
    long long candidate = static_cast<long long>(dist_[current.from]) + current.weight;
    return candidate < dist_[current.to];
}

bool BellmanFordMachine::decide(bool relax) {
    if (!nextArcSourceReachable() || relax != nextArcWouldRelax()) {
        return false;
    }
    const Arc current = arcs_[nextArc_];
    applyArc(nextArc_, relax);
    ++nextArc_;
    ++stepCount_;
    lastAction_ = fmt("%s arc %d: %s -> %s (weight %d)",
                      relax ? "Relax" : "Keep", current.edgeId,
                      graph_->vertex(current.from).label.c_str(),
                      graph_->vertex(current.to).label.c_str(), current.weight);
    if (nextArc_ == arcs_.size()) {
        finishPass();
    }
    return true;
}

bool BellmanFordMachine::skipUnreachable() {
    if (finished_ || nextArc_ >= arcs_.size() || nextArcSourceReachable()) {
        return false;
    }
    int skipped = 0;
    std::string completion;
    while (!finished_ && nextArc_ < arcs_.size() && !nextArcSourceReachable()) {
        ++nextArc_;
        ++stepCount_;
        ++skipped;
        if (nextArc_ == arcs_.size()) {
            finishPass();
            if (finished_) {
                completion = lastAction_;
            }
        }
    }
    if (completion.empty()) {
        lastAction_ = fmt("Skip %d arc%s with unreachable source",
                          skipped, skipped == 1 ? "" : "s");
    } else {
        lastAction_ = fmt("Skip %d arc%s with unreachable source; %s",
                          skipped, skipped == 1 ? "" : "s", completion.c_str());
    }
    return skipped > 0;
}

bool BellmanFordMachine::autoStep() {
    if (finished_) {
        return false;
    }
    if (!nextArcSourceReachable()) {
        return skipUnreachable();
    }
    return decide(nextArcWouldRelax());
}

void BellmanFordMachine::fastForwardPasses(int n) {
    if (n < 0) {
        throw std::invalid_argument("fastForwardPasses count cannot be negative");
    }
    int targetPass = pass_ + n;
    while (!finished_ && pass_ < targetPass) {
        if (nextArc_ >= arcs_.size()) {
            finishPass();
            continue;
        }
        if (!nextArcSourceReachable()) {
            ++nextArc_;
            ++stepCount_;
        } else {
            bool relax = nextArcWouldRelax();
            applyArc(nextArc_, relax);
            ++nextArc_;
            ++stepCount_;
        }
        if (nextArc_ == arcs_.size()) {
            finishPass();
        }
    }
    lastAction_ = fmt("Fast-forwarded to pass %d", pass_);
}

bool BellmanFordMachine::inDetectionPass() const {
    return pass_ == graph_->vertexCount();
}

bool BellmanFordMachine::negativeCycleDetected() const {
    return negativeCycleDetected_;
}

IntList BellmanFordMachine::negativeCycle() const {
    return negativeCycle_;
}

int BellmanFordMachine::dist(int v) const {
    return dist_[v];
}

int BellmanFordMachine::parent(int v) const {
    return parent_[v];
}

int BellmanFordMachine::lastPassChanges() const {
    return lastPassChanges_;
}

int BellmanFordMachine::stepCount() const {
    return stepCount_;
}

std::string BellmanFordMachine::lastAction() const {
    return lastAction_;
}

std::string BellmanFordMachine::stateString() const {
    std::string arcText = "none";
    if (!finished_ && nextArc_ < arcs_.size()) {
        const Arc& current = arcs_[nextArc_];
        arcText = fmt("%d:%d->%d(%d)", current.edgeId, current.from, current.to, current.weight);
    }
    return fmt("pass=%d next=%d arc=%s dist=%s changes=%d negCycle=%d",
               pass_, nextArc_, arcText.c_str(), intListToString(dist_).c_str(),
               lastPassChanges_, negativeCycleDetected_ ? 1 : 0);
}

void BellmanFordMachine::finishPass() {
    if (finished_) {
        return;
    }
    if (pass_ == graph_->vertexCount()) {
        if (lastPassChanges_ > 0) {
            negativeCycleDetected_ = true;
            detectCycle();
        }
        finished_ = true;
        lastAction_ = negativeCycleDetected_ ? "Reachable negative cycle detected" :
                                               "Detection pass found no negative cycle";
        return;
    }
    if (lastPassChanges_ == 0) {
        finished_ = true;
        lastAction_ = fmt("Pass %d made no changes; Bellman-Ford finished", pass_);
        return;
    }
    ++pass_;
    nextArc_ = 0;
    lastPassChanges_ = 0;
}

void BellmanFordMachine::detectCycle() {
    if (lastUpdated_ == NONE) {
        return;
    }
    int current = lastUpdated_;
    for (int i = 0; i < graph_->vertexCount(); ++i) {
        if (current == NONE) {
            return;
        }
        current = parent_[current];
    }
    if (current == NONE) {
        return;
    }

    IntList reverseCycle;
    int start = current;
    do {
        reverseCycle.push(current);
        current = parent_[current];
    } while (current != NONE && current != start &&
             reverseCycle.size() <= graph_->vertexCount());
    if (current != start) {
        reverseCycle.clear();
        return;
    }
    reverseCycle.push(start);
    for (int i = reverseCycle.size() - 1; i >= 0; --i) {
        negativeCycle_.push(reverseCycle[i]);
    }
}

void BellmanFordMachine::applyArc(int arcIndex, bool relax) {
    if (!relax) {
        return;
    }
    const Arc& current = arcs_[arcIndex];
    long long candidate = static_cast<long long>(dist_[current.from]) + current.weight;
    if (candidate < dist_[current.to]) {
        dist_[current.to] = static_cast<int>(candidate);
        parent_[current.to] = current.from;
        lastUpdated_ = current.to;
        ++lastPassChanges_;
    }
}

BellmanFordResult runBellmanFord(const Graph& g, int source, TraceLog* trace) {
    BellmanFordMachine machine;
    machine.init(g, source);
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        appendTrace(trace, machine.lastAction(), machine.stateString());
    }

    BellmanFordResult result;
    for (int v = 0; v < g.vertexCount(); ++v) {
        result.dist.push(machine.dist(v));
        result.parent.push(machine.parent(v));
    }
    result.negativeCycle = machine.negativeCycleDetected();
    result.cycle = machine.negativeCycle();
    result.passes = machine.passNumber();
    return result;
}
