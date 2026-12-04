#include "algorithms.h"

#include "sorting.h"

#include <stdexcept>

namespace {

struct EdgeWeightLess {
    const Graph* graph;

    bool operator()(int left, int right) const {
        const Edge& a = graph->edge(left);
        const Edge& b = graph->edge(right);
        return a.weight < b.weight || (a.weight == b.weight && a.id < b.id);
    }
};

int outsideVertex(const Graph& graph, const IntList& inTree, int edgeId) {
    const Edge& edge = graph.edge(edgeId);
    if (inTree[edge.from] != inTree[edge.to]) {
        return inTree[edge.from] != 0 ? edge.to : edge.from;
    }
    return NONE;
}

struct PrimEdgeLess {
    const Graph* graph;
    const IntList* inTree;

    bool operator()(int left, int right) const {
        const Edge& a = graph->edge(left);
        const Edge& b = graph->edge(right);
        if (a.weight != b.weight) {
            return a.weight < b.weight;
        }
        int outsideA = outsideVertex(*graph, *inTree, left);
        int outsideB = outsideVertex(*graph, *inTree, right);
        if (outsideA != outsideB) {
            return outsideA < outsideB;
        }
        return a.id < b.id;
    }
};

void appendTrace(TraceLog* trace, const std::string& action, const std::string& state) {
    if (trace != 0) {
        trace->add(action);
        trace->add(state);
    }
}

}

void KruskalMachine::init(const Graph& g) {
    if (!g.isFullyUndirected()) {
        throw std::invalid_argument("Kruskal requires an undirected graph");
    }
    graph_ = &g;
    sortedEdges_.clear();
    status_.assign(g.edgeCount(), 0);
    ufParent_.assign(g.vertexCount(), 0);
    ufRank_.assign(g.vertexCount(), 0);
    acceptedEdges_.clear();
    nextIndex_ = 0;
    totalWeight_ = 0;
    componentCount_ = g.vertexCount();
    stepCount_ = 0;
    for (int v = 0; v < g.vertexCount(); ++v) {
        ufParent_[v] = v;
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        sortedEdges_.push(e);
    }
    EdgeWeightLess less = {&g};
    mergeSort(sortedEdges_, less);
    lastAction_ = fmt("Initialize Kruskal with %d edges", g.edgeCount());
}

bool KruskalMachine::finished() const {
    return (graph_->vertexCount() > 0 &&
            acceptedEdges_.size() == graph_->vertexCount() - 1) ||
           defaultNext() == NONE;
}

const IntList& KruskalMachine::sortedEdges() const {
    return sortedEdges_;
}

int KruskalMachine::edgeStatus(int e) const {
    graph_->edge(e);
    return status_[e];
}

int KruskalMachine::defaultNext() const {
    return nextIndex_ < sortedEdges_.size() ? sortedEdges_[nextIndex_] : NONE;
}

bool KruskalMachine::isValidPick(int e) const {
    if (e < 0 || e >= graph_->edgeCount() || status_[e] != 0) {
        return false;
    }
    int next = defaultNext();
    return next != NONE && graph_->edge(e).weight == graph_->edge(next).weight;
}

bool KruskalMachine::wouldAccept(int e) const {
    if (e < 0 || e >= graph_->edgeCount()) {
        return false;
    }
    const Edge& edge = graph_->edge(e);
    return findRoot(edge.from) != findRoot(edge.to);
}

bool KruskalMachine::process(int e, bool accept) {
    if (!isValidPick(e) || accept != wouldAccept(e)) {
        return false;
    }
    const Edge& edge = graph_->edge(e);
    if (accept) {
        status_[e] = 1;
        acceptedEdges_.push(e);
        totalWeight_ += edge.weight;
        int fromRoot = findRootCompress(edge.from);
        int toRoot = findRootCompress(edge.to);
        if (fromRoot != toRoot) {
            if (ufRank_[fromRoot] < ufRank_[toRoot]) {
                ufParent_[fromRoot] = toRoot;
            } else if (ufRank_[fromRoot] > ufRank_[toRoot]) {
                ufParent_[toRoot] = fromRoot;
            } else {
                ufParent_[toRoot] = fromRoot;
                ++ufRank_[fromRoot];
            }
            --componentCount_;
        }
    } else {
        status_[e] = 2;
    }
    while (nextIndex_ < sortedEdges_.size() && status_[sortedEdges_[nextIndex_]] != 0) {
        ++nextIndex_;
    }
    ++stepCount_;
    lastAction_ = fmt("%s edge %d (%s-%s, weight %d)",
                      accept ? "Accept" : "Reject", e,
                      graph_->vertex(edge.from).label.c_str(),
                      graph_->vertex(edge.to).label.c_str(), edge.weight);
    return true;
}

bool KruskalMachine::autoStep() {
    int edgeId = defaultNext();
    return edgeId != NONE && process(edgeId, wouldAccept(edgeId));
}

int KruskalMachine::findRoot(int v) const {
    graph_->vertex(v);
    int root = v;
    while (ufParent_[root] != root) {
        root = ufParent_[root];
    }
    return root;
}

int KruskalMachine::ufParent(int v) const {
    graph_->vertex(v);
    return ufParent_[v];
}

int KruskalMachine::ufRank(int v) const {
    graph_->vertex(v);
    return ufRank_[v];
}

int KruskalMachine::componentCount() const {
    return componentCount_;
}

const IntList& KruskalMachine::acceptedEdges() const {
    return acceptedEdges_;
}

int KruskalMachine::totalWeight() const {
    return totalWeight_;
}

bool KruskalMachine::isSpanningTree() const {
    return graph_->vertexCount() > 0 &&
           acceptedEdges_.size() == graph_->vertexCount() - 1 &&
           componentCount_ == 1;
}

int KruskalMachine::stepCount() const {
    return stepCount_;
}

std::string KruskalMachine::lastAction() const {
    return lastAction_;
}

std::string KruskalMachine::stateString() const {
    return fmt("accepted=%s weight=%d components=%d status=%s",
               intListToString(acceptedEdges_).c_str(), totalWeight_,
               componentCount_, intListToString(status_).c_str());
}

int KruskalMachine::findRootCompress(int v) {
    int root = v;
    while (ufParent_[root] != root) {
        root = ufParent_[root];
    }
    while (ufParent_[v] != v) {
        int next = ufParent_[v];
        ufParent_[v] = root;
        v = next;
    }
    return root;
}

void PrimMachine::init(const Graph& g, int start) {
    if (!g.isFullyUndirected()) {
        throw std::invalid_argument("Prim requires an undirected graph");
    }
    g.vertex(start);
    graph_ = &g;
    inTree_.assign(g.vertexCount(), 0);
    frontier_.clear();
    treeEdges_.clear();
    totalWeight_ = 0;
    stepCount_ = 0;
    inTree_[start] = 1;
    addFrontierFrom(start);
    lastAction_ = fmt("Start Prim at %s", g.vertex(start).label.c_str());
}

bool PrimMachine::finished() const {
    return spansAll() || frontierEdges().empty();
}

bool PrimMachine::inTree(int v) const {
    return inTree_[v] != 0;
}

bool PrimMachine::isCrossing(int e) const {
    const Edge& edge = graph_->edge(e);
    return inTree_[edge.from] != inTree_[edge.to];
}

IntList PrimMachine::frontierEdges() const {
    IntList result;
    for (int e = 0; e < graph_->edgeCount(); ++e) {
        if (isCrossing(e)) {
            result.push(e);
        }
    }
    PrimEdgeLess less = {graph_, &inTree_};
    mergeSort(result, less);
    return result;
}

bool PrimMachine::isValidPick(int e) const {
    if (e < 0 || e >= graph_->edgeCount() || !isCrossing(e)) {
        return false;
    }
    int minimum = 0;
    bool found = false;
    for (int candidate = 0; candidate < graph_->edgeCount(); ++candidate) {
        if (isCrossing(candidate)) {
            int weight = graph_->edge(candidate).weight;
            if (!found || weight < minimum) {
                minimum = weight;
                found = true;
            }
        }
    }
    return found && graph_->edge(e).weight == minimum;
}

bool PrimMachine::addEdge(int e) {
    if (!isValidPick(e)) {
        return false;
    }
    return addValidEdge(e);
}

bool PrimMachine::addValidEdge(int e) {
    const Edge& edge = graph_->edge(e);
    int addedVertex = inTree_[edge.from] != 0 ? edge.to : edge.from;
    treeEdges_.push(e);
    totalWeight_ += edge.weight;
    inTree_[addedVertex] = 1;
    addFrontierFrom(addedVertex);
    ++stepCount_;
    lastAction_ = fmt("Add edge %d (%s-%s, weight %d)",
                      e, graph_->vertex(edge.from).label.c_str(),
                      graph_->vertex(edge.to).label.c_str(), edge.weight);
    return true;
}

bool PrimMachine::autoStep() {
    while (!frontier_.empty()) {
        HeapItem item = frontier_.pop();
        if (item.b < 0 || item.b >= graph_->edgeCount() ||
            !isCrossing(item.b) || graph_->edge(item.b).weight != item.key) {
            continue;
        }
        return addValidEdge(item.b);
    }
    return false;
}

const IntList& PrimMachine::treeEdges() const {
    return treeEdges_;
}

int PrimMachine::totalWeight() const {
    return totalWeight_;
}

bool PrimMachine::spansAll() const {
    for (int v = 0; v < inTree_.size(); ++v) {
        if (inTree_[v] == 0) {
            return false;
        }
    }
    return true;
}

int PrimMachine::stepCount() const {
    return stepCount_;
}

std::string PrimMachine::lastAction() const {
    return lastAction_;
}

std::string PrimMachine::stateString() const {
    return fmt("tree=%s weight=%d inTree=%s frontier=%s",
               intListToString(treeEdges_).c_str(), totalWeight_,
               intListToString(inTree_).c_str(),
               intListToString(frontierEdges()).c_str());
}

void PrimMachine::addFrontierFrom(int v) {
    const Vec<AdjEntry>& entries = graph_->adj(v);
    for (int i = 0; i < entries.size(); ++i) {
        int edgeId = entries[i].edgeId;
        if (isCrossing(edgeId)) {
            const Edge& edge = graph_->edge(edgeId);
            int outside = outsideVertex(*graph_, inTree_, edgeId);
            frontier_.push(edge.weight, outside, edgeId);
        }
    }
}

MstResult runKruskal(const Graph& g, TraceLog* trace) {
    KruskalMachine machine;
    machine.init(g);
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        appendTrace(trace, machine.lastAction(), machine.stateString());
    }
    MstResult result;
    result.edges = machine.acceptedEdges();
    result.totalWeight = machine.totalWeight();
    result.spanning = machine.isSpanningTree();
    result.components = machine.componentCount();
    return result;
}

MstResult runPrim(const Graph& g, int start, TraceLog* trace) {
    PrimMachine machine;
    machine.init(g, start);
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        appendTrace(trace, machine.lastAction(), machine.stateString());
    }
    MstResult result;
    result.edges = machine.treeEdges();
    result.totalWeight = machine.totalWeight();
    result.spanning = machine.spansAll();
    result.components = connectedComponents(g).count;
    return result;
}
