#include "algorithms.h"

#include "sorting.h"

#include <stdexcept>

namespace {

struct ResidualArc {
    int from;
    int to;
    int edgeId;
    int direction;
    int capacity;
};

struct ResidualPath {
    IntList vertices;
    IntList edges;
    IntList directions;
};

struct IncomingLess {
    bool operator()(const AdjEntry& left, const AdjEntry& right) const {
        return left.to < right.to ||
               (left.to == right.to && left.edgeId < right.edgeId);
    }
};

int directionOrder(int direction) {
    return direction == 1 ? 0 : 1;
}

bool residualLess(const ResidualArc& left, const ResidualArc& right) {
    if (left.to != right.to) {
        return left.to < right.to;
    }
    if (left.edgeId != right.edgeId) {
        return left.edgeId < right.edgeId;
    }
    if (directionOrder(left.direction) != directionOrder(right.direction)) {
        return directionOrder(left.direction) < directionOrder(right.direction);
    }
    return false;
}

Vec<ResidualArc> residualArcsFrom(const Graph& graph, const IntList& flow,
                                  const Vec<Vec<AdjEntry> >& incoming, int from) {
    Vec<ResidualArc> arcs;
    const Vec<AdjEntry>& forward = graph.adj(from);
    const Vec<AdjEntry>& backward = incoming[from];
    int fi = 0;
    int bi = 0;
    while (fi < forward.size() || bi < backward.size()) {
        ResidualArc forwardArc;
        ResidualArc backwardArc;
        bool haveForward = false;
        bool haveBackward = false;
        while (fi < forward.size() && !haveForward) {
            const AdjEntry& entry = forward[fi];
            const Edge& edge = graph.edge(entry.edgeId);
            int capacity = edge.capacity - flow[entry.edgeId];
            if (capacity > 0) {
                forwardArc = ResidualArc{from, entry.to, entry.edgeId, 1, capacity};
                haveForward = true;
            } else {
                ++fi;
            }
        }
        while (bi < backward.size() && !haveBackward) {
            const AdjEntry& entry = backward[bi];
            int capacity = flow[entry.edgeId];
            if (capacity > 0) {
                backwardArc = ResidualArc{from, entry.to, entry.edgeId, -1, capacity};
                haveBackward = true;
            } else {
                ++bi;
            }
        }

        if (haveForward && (!haveBackward || residualLess(forwardArc, backwardArc))) {
            arcs.push(forwardArc);
            ++fi;
        } else if (haveBackward) {
            arcs.push(backwardArc);
            ++bi;
        }
    }
    return arcs;
}

bool findResidualArc(const Graph& graph, const IntList& flow,
                     const Vec<Vec<AdjEntry> >& incoming, int from, int to,
                     ResidualArc& result) {
    Vec<ResidualArc> arcs = residualArcsFrom(graph, flow, incoming, from);
    for (int i = 0; i < arcs.size(); ++i) {
        if (arcs[i].to == to) {
            result = arcs[i];
            return true;
        }
        if (arcs[i].to > to) {
            break;
        }
    }
    return false;
}

ResidualPath findShortestResidualPath(const Graph& graph, const IntList& flow,
                                     const Vec<Vec<AdjEntry> >& incoming,
                                     int source, int sink) {
    ResidualPath result;
    IntList visited;
    IntList parent;
    IntList parentEdge;
    IntList parentDirection;
    visited.assign(graph.vertexCount(), 0);
    parent.assign(graph.vertexCount(), NONE);
    parentEdge.assign(graph.vertexCount(), NONE);
    parentDirection.assign(graph.vertexCount(), 0);
    Queue<int> queue;
    visited[source] = 1;
    queue.push(source);

    while (!queue.empty() && visited[sink] == 0) {
        int current = queue.pop();
        Vec<ResidualArc> arcs = residualArcsFrom(graph, flow, incoming, current);
        for (int i = 0; i < arcs.size(); ++i) {
            int next = arcs[i].to;
            if (visited[next] == 0) {
                visited[next] = 1;
                parent[next] = current;
                parentEdge[next] = arcs[i].edgeId;
                parentDirection[next] = arcs[i].direction;
                queue.push(next);
            }
        }
    }
    if (visited[sink] == 0) {
        return result;
    }

    IntList reverseVertices;
    IntList reverseEdges;
    IntList reverseDirections;
    int current = sink;
    while (current != source) {
        if (current == NONE || parent[current] == NONE || parentEdge[current] == NONE) {
            return ResidualPath();
        }
        reverseVertices.push(current);
        reverseEdges.push(parentEdge[current]);
        reverseDirections.push(parentDirection[current]);
        current = parent[current];
    }
    reverseVertices.push(source);
    for (int i = reverseVertices.size() - 1; i >= 0; --i) {
        result.vertices.push(reverseVertices[i]);
    }
    for (int i = reverseEdges.size() - 1; i >= 0; --i) {
        result.edges.push(reverseEdges[i]);
        result.directions.push(reverseDirections[i]);
    }
    return result;
}

std::string flowState(const Graph& graph, const IntList& flow) {
    std::string result("[");
    for (int e = 0; e < graph.edgeCount(); ++e) {
        if (e > 0) {
            result += ", ";
        }
        result += fmt("%d/%d", flow[e], graph.edge(e).capacity);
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

void EdmondsKarpMachine::init(const Graph& g, int source, int sink) {
    if (!g.isFullyDirected()) {
        throw std::invalid_argument("Edmonds-Karp requires a directed graph");
    }
    g.vertex(source);
    g.vertex(sink);
    if (source == sink) {
        throw std::invalid_argument("Edmonds-Karp source and sink must differ");
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (g.edge(e).capacity < 0) {
            throw std::invalid_argument("Edmonds-Karp capacities cannot be negative");
        }
    }
    graph_ = &g;
    source_ = source;
    sink_ = sink;
    flow_.assign(g.edgeCount(), 0);
    incoming_.clear();
    for (int v = 0; v < g.vertexCount(); ++v) {
        incoming_.push(Vec<AdjEntry>());
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        AdjEntry entry = {g.edge(e).from, e};
        incoming_[g.edge(e).to].push(entry);
    }
    for (int v = 0; v < incoming_.size(); ++v) {
        mergeSort(incoming_[v], IncomingLess());
    }
    lastPath_.clear();
    flowValue_ = 0;
    augmentationCount_ = 0;
    stepCount_ = 0;
    lastAction_ = fmt("Initialize Edmonds-Karp from %s to %s",
                      g.vertex(source).label.c_str(), g.vertex(sink).label.c_str());
}

bool EdmondsKarpMachine::finished() const {
    return shortestAugmentingPath().empty();
}

int EdmondsKarpMachine::flow(int e) const {
    graph_->edge(e);
    return flow_[e];
}

int EdmondsKarpMachine::residualForward(int e) const {
    const Edge& edge = graph_->edge(e);
    return edge.capacity - flow_[e];
}

int EdmondsKarpMachine::residualBackward(int e) const {
    graph_->edge(e);
    return flow_[e];
}

IntList EdmondsKarpMachine::shortestAugmentingPath() const {
    return findShortestResidualPath(*graph_, flow_, incoming_, source_, sink_).vertices;
}

bool EdmondsKarpMachine::isAugmentingPath(const IntList& vpath) const {
    if (vpath.size() < 2 || vpath[0] != source_ || vpath.back() != sink_) {
        return false;
    }
    IntList visited;
    visited.assign(graph_->vertexCount(), 0);
    for (int i = 0; i < vpath.size(); ++i) {
        int vertex = vpath[i];
        if (vertex < 0 || vertex >= graph_->vertexCount() || visited[vertex] != 0) {
            return false;
        }
        visited[vertex] = 1;
        if (i + 1 < vpath.size()) {
            ResidualArc arc;
            if (!findResidualArc(*graph_, flow_, incoming_, vertex, vpath[i + 1], arc)) {
                return false;
            }
        }
    }
    return true;
}

int EdmondsKarpMachine::bottleneck(const IntList& vpath) const {
    if (!isAugmentingPath(vpath)) {
        return 0;
    }
    int minimum = INF_DIST;
    for (int i = 0; i + 1 < vpath.size(); ++i) {
        ResidualArc arc;
        if (!findResidualArc(*graph_, flow_, incoming_, vpath[i], vpath[i + 1], arc)) {
            return 0;
        }
        if (arc.capacity < minimum) {
            minimum = arc.capacity;
        }
    }
    return minimum == INF_DIST ? 0 : minimum;
}

bool EdmondsKarpMachine::augment(const IntList& vpath) {
    if (!isAugmentingPath(vpath)) {
        return false;
    }
    IntList edgeIds;
    IntList directions;
    for (int i = 0; i + 1 < vpath.size(); ++i) {
        ResidualArc arc;
        if (!findResidualArc(*graph_, flow_, incoming_, vpath[i], vpath[i + 1], arc)) {
            return false;
        }
        edgeIds.push(arc.edgeId);
        directions.push(arc.direction);
    }
    return applyPath(vpath, edgeIds, directions);
}

bool EdmondsKarpMachine::autoStep() {
    ResidualPath path = findShortestResidualPath(*graph_, flow_, incoming_, source_, sink_);
    return path.vertices.size() >= 2 &&
           applyPath(path.vertices, path.edges, path.directions);
}

int EdmondsKarpMachine::flowValue() const {
    return flowValue_;
}

int EdmondsKarpMachine::augmentationCount() const {
    return augmentationCount_;
}

const IntList& EdmondsKarpMachine::lastPath() const {
    return lastPath_;
}

IntList EdmondsKarpMachine::sourceSide() const {
    IntList inSourceSide;
    inSourceSide.assign(graph_->vertexCount(), 0);
    Queue<int> queue;
    inSourceSide[source_] = 1;
    queue.push(source_);
    while (!queue.empty()) {
        int current = queue.pop();
        Vec<ResidualArc> arcs = residualArcsFrom(*graph_, flow_, incoming_, current);
        for (int i = 0; i < arcs.size(); ++i) {
            int next = arcs[i].to;
            if (inSourceSide[next] == 0) {
                inSourceSide[next] = 1;
                queue.push(next);
            }
        }
    }
    return inSourceSide;
}

int EdmondsKarpMachine::cutCapacity(const IntList& inS) const {
    if (inS.size() != graph_->vertexCount()) {
        throw std::invalid_argument("cut membership must contain one flag per vertex");
    }
    int capacity = 0;
    for (int v = 0; v < inS.size(); ++v) {
        if (inS[v] != 0 && inS[v] != 1) {
            throw std::invalid_argument("cut membership flags must be zero or one");
        }
    }
    for (int e = 0; e < graph_->edgeCount(); ++e) {
        const Edge& edge = graph_->edge(e);
        if (inS[edge.from] == 1 && inS[edge.to] == 0) {
            capacity += edge.capacity;
        }
    }
    return capacity;
}

int EdmondsKarpMachine::stepCount() const {
    return stepCount_;
}

std::string EdmondsKarpMachine::lastAction() const {
    return lastAction_;
}

std::string EdmondsKarpMachine::stateString() const {
    return fmt("flow=%d augmentations=%d edges=%s lastPath=%s",
               flowValue_, augmentationCount_, flowState(*graph_, flow_).c_str(),
               intListToString(lastPath_).c_str());
}

bool EdmondsKarpMachine::applyPath(const IntList& vertices, const IntList& edges,
                                   const IntList& directions) {
    if (vertices.size() < 2 || edges.size() != vertices.size() - 1 ||
        directions.size() != edges.size()) {
        return false;
    }
    int amount = -1;
    for (int i = 0; i < edges.size(); ++i) {
        int edgeId = edges[i];
        if (edgeId < 0 || edgeId >= graph_->edgeCount()) {
            return false;
        }
        int capacity = directions[i] == 1 ? residualForward(edgeId) :
                       (directions[i] == -1 ? residualBackward(edgeId) : 0);
        if (capacity <= 0) {
            return false;
        }
        if (amount == -1 || capacity < amount) {
            amount = capacity;
        }
    }
    if (amount <= 0) {
        return false;
    }
    for (int i = 0; i < edges.size(); ++i) {
        flow_[edges[i]] += directions[i] == 1 ? amount : -amount;
    }
    lastPath_ = vertices;
    flowValue_ += amount;
    ++augmentationCount_;
    ++stepCount_;
    lastAction_ = fmt("Augment by %d along %s; flow=%d",
                      amount, labelListToString(*graph_, vertices).c_str(), flowValue_);
    return true;
}

FlowResult runEdmondsKarp(const Graph& g, int source, int sink, TraceLog* trace) {
    EdmondsKarpMachine machine;
    machine.init(g, source, sink);
    if (trace != 0) {
        trace->add(machine.lastAction());
        trace->add(machine.stateString());
    }
    while (machine.autoStep()) {
        appendTrace(trace, machine.lastAction(), machine.stateString());
    }
    FlowResult result;
    result.value = machine.flowValue();
    for (int e = 0; e < g.edgeCount(); ++e) {
        result.flow.push(machine.flow(e));
    }
    result.sourceSide = machine.sourceSide();
    result.cutCapacity = machine.cutCapacity(result.sourceSide);
    result.augmentations = machine.augmentationCount();
    return result;
}
