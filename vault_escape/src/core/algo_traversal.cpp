#include "algorithms.h"

#include <stdexcept>

namespace {

IntList queueToList(const Queue<int>& queue) {
    IntList values;
    for (int i = 0; i < queue.size(); ++i) {
        values.push(queue.at(i));
    }
    return values;
}

void traceStep(TraceLog* trace, const std::string& action, const std::string& state) {
    if (trace != 0) {
        trace->add(action);
        trace->add(state);
    }
}

struct DfsFrame {
    int vertex;
    int nextAdjacency;
};

}

void BfsMachine::init(const Graph& g, int source) {
    g.vertex(source);
    graph_ = &g;
    int n = g.vertexCount();
    discovered_.assign(n, 0);
    dist_.assign(n, INF_DIST);
    parent_.assign(n, NONE);
    parentEdge_.assign(n, NONE);
    queue_.clear();
    order_.clear();
    lastDiscovered_.clear();
    current_ = NONE;
    stepCount_ = 0;
    discovered_[source] = 1;
    dist_[source] = 0;
    queue_.push(source);
    lastAction_ = fmt("Start BFS at %s", g.vertex(source).label.c_str());
}

bool BfsMachine::finished() const {
    return queue_.empty();
}

int BfsMachine::queueFront() const {
    return finished() ? NONE : queue_.front();
}

bool BfsMachine::dequeueAndExpand(int v) {
    if (finished() || v != queueFront()) {
        return false;
    }
    current_ = queue_.pop();
    order_.push(current_);
    lastDiscovered_.clear();
    const Vec<AdjEntry>& entries = graph_->adj(current_);
    for (int i = 0; i < entries.size(); ++i) {
        int next = entries[i].to;
        if (discovered_[next] == 0) {
            discovered_[next] = 1;
            dist_[next] = dist_[current_] + 1;
            parent_[next] = current_;
            parentEdge_[next] = entries[i].edgeId;
            queue_.push(next);
            lastDiscovered_.push(next);
        }
    }
    ++stepCount_;
    lastAction_ = fmt("Expand %s; discovered %s",
                      graph_->vertex(current_).label.c_str(),
                      labelListToString(*graph_, lastDiscovered_).c_str());
    return true;
}

bool BfsMachine::autoStep() {
    return !finished() && dequeueAndExpand(queueFront());
}

const Queue<int>& BfsMachine::queue() const {
    return queue_;
}

const IntList& BfsMachine::order() const {
    return order_;
}

const IntList& BfsMachine::lastDiscovered() const {
    return lastDiscovered_;
}

int BfsMachine::current() const {
    return current_;
}

bool BfsMachine::discovered(int v) const {
    return discovered_[v] != 0;
}

int BfsMachine::dist(int v) const {
    return dist_[v];
}

int BfsMachine::parent(int v) const {
    return parent_[v];
}

int BfsMachine::parentEdge(int v) const {
    return parentEdge_[v];
}

int BfsMachine::stepCount() const {
    return stepCount_;
}

std::string BfsMachine::lastAction() const {
    return lastAction_;
}

std::string BfsMachine::stateString() const {
    return fmt("queue=%s order=%s dist=%s",
               intListToString(queueToList(queue_)).c_str(),
               intListToString(order_).c_str(),
               intListToString(dist_).c_str());
}

void DfsMachine::init(const Graph& g, int source) {
    g.vertex(source);
    graph_ = &g;
    int n = g.vertexCount();
    visited_.assign(n, 0);
    parent_.assign(n, NONE);
    disc_.assign(n, NONE);
    fin_.assign(n, NONE);
    stack_.clear();
    order_.clear();
    timer_ = 0;
    stepCount_ = 0;

    visited_[source] = 1;
    disc_[source] = ++timer_;
    stack_.push(source);
    order_.push(source);
    lastAction_ = fmt("Start DFS at %s", g.vertex(source).label.c_str());
}

bool DfsMachine::finished() const {
    return stack_.empty();
}

int DfsMachine::top() const {
    return finished() ? NONE : stack_.back();
}

const IntList& DfsMachine::stack() const {
    return stack_;
}

bool DfsMachine::canEnter(int v) const {
    if (finished() || v < 0 || v >= graph_->vertexCount() || visited_[v] != 0) {
        return false;
    }
    const Vec<AdjEntry>& entries = graph_->adj(top());
    for (int i = 0; i < entries.size(); ++i) {
        if (entries[i].to == v) {
            return true;
        }
    }
    return false;
}

bool DfsMachine::enter(int v) {
    if (!canEnter(v)) {
        return false;
    }
    int from = top();
    int edgeId = graph_->findEdge(from, v);
    visited_[v] = 1;
    parent_[v] = from;
    disc_[v] = ++timer_;
    stack_.push(v);
    order_.push(v);
    ++stepCount_;
    lastAction_ = fmt("Enter %s from %s via edge %d",
                      graph_->vertex(v).label.c_str(),
                      graph_->vertex(from).label.c_str(), edgeId);
    return true;
}

bool DfsMachine::mustBacktrack() const {
    if (finished()) {
        return false;
    }
    const Vec<AdjEntry>& entries = graph_->adj(top());
    for (int i = 0; i < entries.size(); ++i) {
        if (visited_[entries[i].to] == 0) {
            return false;
        }
    }
    return true;
}

bool DfsMachine::backtrack() {
    if (!mustBacktrack()) {
        return false;
    }
    int leaving = stack_.pop();
    fin_[leaving] = ++timer_;
    ++stepCount_;
    lastAction_ = fmt("Backtrack from %s", graph_->vertex(leaving).label.c_str());
    return true;
}

bool DfsMachine::autoStep() {
    if (finished()) {
        return false;
    }
    const Vec<AdjEntry>& entries = graph_->adj(top());
    for (int i = 0; i < entries.size(); ++i) {
        if (visited_[entries[i].to] == 0) {
            return enter(entries[i].to);
        }
    }
    return backtrack();
}

const IntList& DfsMachine::order() const {
    return order_;
}

bool DfsMachine::visited(int v) const {
    return visited_[v] != 0;
}

int DfsMachine::parent(int v) const {
    return parent_[v];
}

int DfsMachine::disc(int v) const {
    return disc_[v];
}

int DfsMachine::fin(int v) const {
    return fin_[v];
}

int DfsMachine::stepCount() const {
    return stepCount_;
}

std::string DfsMachine::lastAction() const {
    return lastAction_;
}

std::string DfsMachine::stateString() const {
    return fmt("stack=%s order=%s disc=%s fin=%s",
               intListToString(stack_).c_str(),
               intListToString(order_).c_str(),
               intListToString(disc_).c_str(),
               intListToString(fin_).c_str());
}

ComponentsResult connectedComponents(const Graph& g, TraceLog* trace) {
    if (!g.isFullyUndirected()) {
        throw std::invalid_argument("connectedComponents requires an undirected graph");
    }

    ComponentsResult result;
    result.count = 0;
    result.comp.assign(g.vertexCount(), NONE);
    Queue<int> queue;
    for (int source = 0; source < g.vertexCount(); ++source) {
        if (result.comp[source] != NONE) {
            continue;
        }
        result.comp[source] = result.count;
        queue.push(source);
        if (trace != 0) {
            trace->add(fmt("Start component %d at %s", result.count,
                           g.vertex(source).label.c_str()));
        }
        while (!queue.empty()) {
            int current = queue.pop();
            if (trace != 0) {
                trace->add(fmt("Visit %s in component %d",
                               g.vertex(current).label.c_str(), result.count));
            }
            const Vec<AdjEntry>& entries = g.adj(current);
            for (int i = 0; i < entries.size(); ++i) {
                int next = entries[i].to;
                if (result.comp[next] == NONE) {
                    result.comp[next] = result.count;
                    queue.push(next);
                }
            }
        }
        ++result.count;
    }
    return result;
}

CycleResult findCycleUndirected(const Graph& g, TraceLog* trace) {
    if (!g.isFullyUndirected()) {
        throw std::invalid_argument("findCycleUndirected requires an undirected graph");
    }

    CycleResult result;
    result.found = false;
    IntList state;
    IntList parent;
    IntList parentEdge;
    IntList discovery;
    state.assign(g.vertexCount(), 0);
    parent.assign(g.vertexCount(), NONE);
    parentEdge.assign(g.vertexCount(), NONE);
    discovery.assign(g.vertexCount(), NONE);
    int timer = 0;
    Vec<DfsFrame> frames;

    for (int source = 0; source < g.vertexCount(); ++source) {
        if (state[source] != 0) {
            continue;
        }
        state[source] = 1;
        discovery[source] = ++timer;
        DfsFrame first = {source, 0};
        frames.push(first);
        if (trace != 0) {
            trace->add(fmt("Start cycle search at %s", g.vertex(source).label.c_str()));
        }

        while (!frames.empty()) {
            DfsFrame& frame = frames.back();
            const Vec<AdjEntry>& entries = g.adj(frame.vertex);
            if (frame.nextAdjacency == entries.size()) {
                state[frame.vertex] = 2;
                frames.pop();
                continue;
            }

            AdjEntry next = entries[frame.nextAdjacency++];
            int current = frame.vertex;
            if (next.to == current) {
                result.found = true;
                result.vertices.push(current);
                result.vertices.push(current);
                result.edges.push(next.edgeId);
                if (trace != 0) {
                    trace->add(fmt("Cycle found at self-loop edge %d", next.edgeId));
                }
                return result;
            }
            if (next.edgeId == parentEdge[current]) {
                continue;
            }
            if (state[next.to] == 0) {
                parent[next.to] = current;
                parentEdge[next.to] = next.edgeId;
                state[next.to] = 1;
                discovery[next.to] = ++timer;
                DfsFrame child = {next.to, 0};
                frames.push(child);
                continue;
            }
            if (state[next.to] == 1 && discovery[next.to] < discovery[current]) {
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
                for (int i = chain.size() - 1; i >= 0; --i) {
                    result.vertices.push(chain[i]);
                }
                result.vertices.push(next.to);
                for (int i = chain.size() - 1; i > 0; --i) {
                    result.edges.push(parentEdge[chain[i - 1]]);
                }
                result.edges.push(next.edgeId);
                result.found = true;
                if (trace != 0) {
                    trace->add(fmt("Cycle found using edge %d", next.edgeId));
                }
                return result;
            }
        }
    }

    if (trace != 0) {
        trace->add("No undirected cycle found");
    }
    return result;
}

BfsResult runBfs(const Graph& g, int source, TraceLog* trace) {
    BfsMachine machine;
    machine.init(g, source);
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        traceStep(trace, machine.lastAction(), machine.stateString());
    }

    BfsResult result;
    result.order = machine.order();
    result.dist = IntList();
    result.parent = IntList();
    result.parentEdge = IntList();
    for (int i = 0; i < g.vertexCount(); ++i) {
        result.dist.push(machine.dist(i));
        result.parent.push(machine.parent(i));
        result.parentEdge.push(machine.parentEdge(i));
    }
    return result;
}

DfsResult runDfs(const Graph& g, int source, TraceLog* trace) {
    DfsMachine machine;
    machine.init(g, source);
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        traceStep(trace, machine.lastAction(), machine.stateString());
    }

    DfsResult result;
    result.order = machine.order();
    for (int i = 0; i < g.vertexCount(); ++i) {
        result.parent.push(machine.parent(i));
        result.disc.push(machine.disc(i));
        result.fin.push(machine.fin(i));
    }
    return result;
}
