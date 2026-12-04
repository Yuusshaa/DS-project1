#include "algorithms.h"

#include "sorting.h"

#include <stdexcept>

namespace {

struct IntLess {
    bool operator()(int left, int right) const {
        return left < right;
    }
};

void appendTrace(TraceLog* trace, const std::string& action, const std::string& state) {
    if (trace != 0) {
        trace->add(action);
        trace->add(state);
    }
}

}

void LowLinkMachine::init(const Graph& g) {
    if (!g.isFullyUndirected()) {
        throw std::invalid_argument("Low-link search requires an undirected graph");
    }
    graph_ = &g;
    disc_.assign(g.vertexCount(), NONE);
    low_.assign(g.vertexCount(), NONE);
    parent_.assign(g.vertexCount(), NONE);
    parentEdge_.assign(g.vertexCount(), NONE);
    adjacencyCursor_.assign(g.vertexCount(), 0);
    articulation_.assign(g.vertexCount(), 0);
    rootChildren_.assign(g.vertexCount(), 0);
    stack_.clear();
    bridges_.clear();
    timer_ = 0;
    nextRoot_ = 0;
    stepCount_ = 0;
    lastAction_ = fmt("Initialize low-link search on %d vertices", g.vertexCount());
}

bool LowLinkMachine::finished() const {
    return stack_.empty() && nextRoot_ >= graph_->vertexCount();
}

bool LowLinkMachine::autoStep() {
    if (finished()) {
        return false;
    }
    if (stack_.empty()) {
        while (nextRoot_ < graph_->vertexCount() && disc_[nextRoot_] != NONE) {
            ++nextRoot_;
        }
        if (nextRoot_ >= graph_->vertexCount()) {
            return false;
        }
        int root = nextRoot_++;
        disc_[root] = ++timer_;
        low_[root] = disc_[root];
        stack_.push(root);
        ++stepCount_;
        lastAction_ = fmt("Discover root %s: disc=%d low=%d",
                          graph_->vertex(root).label.c_str(), disc_[root], low_[root]);
        return true;
    }

    int currentVertex = stack_.back();
    const Vec<AdjEntry>& entries = graph_->adj(currentVertex);
    if (adjacencyCursor_[currentVertex] < entries.size()) {
        const AdjEntry entry = entries[adjacencyCursor_[currentVertex]];
        ++adjacencyCursor_[currentVertex];
        if (entry.edgeId == parentEdge_[currentVertex]) {
            ++stepCount_;
            lastAction_ = fmt("Skip parent edge %d at %s",
                              entry.edgeId, graph_->vertex(currentVertex).label.c_str());
            return true;
        }
        if (disc_[entry.to] == NONE) {
            parent_[entry.to] = currentVertex;
            parentEdge_[entry.to] = entry.edgeId;
            if (parent_[currentVertex] == NONE) {
                ++rootChildren_[currentVertex];
            }
            disc_[entry.to] = ++timer_;
            low_[entry.to] = disc_[entry.to];
            stack_.push(entry.to);
            ++stepCount_;
            lastAction_ = fmt("Discover %s from %s via edge %d: disc=%d low=%d",
                              graph_->vertex(entry.to).label.c_str(),
                              graph_->vertex(currentVertex).label.c_str(),
                              entry.edgeId, disc_[entry.to], low_[entry.to]);
            return true;
        }

        if (disc_[entry.to] < disc_[currentVertex] &&
            disc_[entry.to] < low_[currentVertex]) {
            low_[currentVertex] = disc_[entry.to];
        }
        ++stepCount_;
        lastAction_ = fmt("Examine edge %d from %s to %s: low=%d",
                          entry.edgeId, graph_->vertex(currentVertex).label.c_str(),
                          graph_->vertex(entry.to).label.c_str(), low_[currentVertex]);
        return true;
    }

    stack_.pop();
    int parentVertex = parent_[currentVertex];
    if (parentVertex == NONE) {
        if (rootChildren_[currentVertex] > 1) {
            articulation_[currentVertex] = 1;
        }
    } else {
        if (low_[currentVertex] > disc_[parentVertex]) {
            bridges_.push(parentEdge_[currentVertex]);
        }
        if (parent_[parentVertex] != NONE && low_[currentVertex] >= disc_[parentVertex]) {
            articulation_[parentVertex] = 1;
        }
        if (low_[currentVertex] < low_[parentVertex]) {
            low_[parentVertex] = low_[currentVertex];
        }
    }
    ++stepCount_;
    lastAction_ = fmt("Finish %s: disc=%d low=%d",
                      graph_->vertex(currentVertex).label.c_str(),
                      disc_[currentVertex], low_[currentVertex]);
    return true;
}

int LowLinkMachine::disc(int v) const {
    return disc_[v];
}

int LowLinkMachine::low(int v) const {
    return low_[v];
}

int LowLinkMachine::parent(int v) const {
    return parent_[v];
}

const IntList& LowLinkMachine::stack() const {
    return stack_;
}

const IntList& LowLinkMachine::bridges() const {
    return bridges_;
}

bool LowLinkMachine::isArticulation(int v) const {
    return articulation_[v] != 0;
}

int LowLinkMachine::current() const {
    return stack_.empty() ? NONE : stack_.back();
}

int LowLinkMachine::stepCount() const {
    return stepCount_;
}

std::string LowLinkMachine::lastAction() const {
    return lastAction_;
}

std::string LowLinkMachine::stateString() const {
    return fmt("current=%d stack=%s disc=%s low=%s bridges=%s articulation=%s",
               current(), intListToString(stack_).c_str(),
               intListToString(disc_).c_str(), intListToString(low_).c_str(),
               intListToString(bridges_).c_str(), intListToString(articulation_).c_str());
}

CutResult findBridgesAndArticulation(const Graph& g, TraceLog* trace) {
    LowLinkMachine machine;
    machine.init(g);
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        appendTrace(trace, machine.lastAction(), machine.stateString());
    }

    CutResult result;
    for (int v = 0; v < g.vertexCount(); ++v) {
        result.disc.push(machine.disc(v));
        result.low.push(machine.low(v));
        if (machine.isArticulation(v)) {
            result.articulation.push(v);
        }
    }
    result.bridges = machine.bridges();
    mergeSort(result.bridges, IntLess());
    return result;
}
