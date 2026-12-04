#include "validator.h"

#include "algorithms.h"
#include "queue.h"

#include <stdexcept>

namespace {

bool validVertexId(const Graph& graph, int vertex) {
    return vertex >= 0 && vertex < graph.vertexCount();
}

bool findMinimumArcWeight(const Graph& graph, int from, int to, int& weight) {
    bool found = false;
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        bool matches = edge.directed ? (edge.from == from && edge.to == to) :
                       ((edge.from == from && edge.to == to) ||
                        (edge.from == to && edge.to == from));
        if (matches && (!found || edge.weight < weight)) {
            weight = edge.weight;
            found = true;
        }
    }
    return found;
}

bool hasArcWeight(const Graph& graph, int from, int to, long long weight) {
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        bool matches = edge.directed ? (edge.from == from && edge.to == to) :
                       ((edge.from == from && edge.to == to) ||
                        (edge.from == to && edge.to == from));
        if (matches && edge.weight == weight) {
            return true;
        }
    }
    return false;
}

IntList reachableVertices(const Graph& graph, int source) {
    IntList reachable;
    reachable.assign(graph.vertexCount(), 0);
    Queue<int> queue;
    reachable[source] = 1;
    queue.push(source);
    while (!queue.empty()) {
        int current = queue.pop();
        const Vec<AdjEntry>& entries = graph.adj(current);
        for (int i = 0; i < entries.size(); ++i) {
            int next = entries[i].to;
            if (reachable[next] == 0) {
                reachable[next] = 1;
                queue.push(next);
            }
        }
    }
    return reachable;
}

bool pathCycleShape(const IntList& cycle, bool requireOdd) {
    if (cycle.size() < 2 || cycle[0] != cycle.back()) {
        return false;
    }
    int edgeCount = cycle.size() - 1;
    if (requireOdd && edgeCount % 2 == 0) {
        return false;
    }
    for (int i = 0; i < edgeCount; ++i) {
        for (int j = i + 1; j < edgeCount; ++j) {
            if (cycle[i] == cycle[j]) {
                return false;
            }
        }
    }
    return true;
}

int findRoot(const IntList& parent, int vertex) {
    while (parent[vertex] != vertex) {
        vertex = parent[vertex];
    }
    return vertex;
}

bool selectedEdgesFormTree(const Graph& graph, const IntList& edges) {
    int n = graph.vertexCount();
    if (n <= 0 || edges.size() != n - 1) {
        return false;
    }
    IntList parent;
    parent.assign(n, 0);
    for (int v = 0; v < n; ++v) {
        parent[v] = v;
    }
    for (int i = 0; i < edges.size(); ++i) {
        if (edges[i] < 0 || edges[i] >= graph.edgeCount()) {
            return false;
        }
        const Edge& edge = graph.edge(edges[i]);
        int fromRoot = findRoot(parent, edge.from);
        int toRoot = findRoot(parent, edge.to);
        if (fromRoot == toRoot) {
            return false;
        }
        parent[toRoot] = fromRoot;
    }
    int root = findRoot(parent, 0);
    for (int v = 1; v < n; ++v) {
        if (findRoot(parent, v) != root) {
            return false;
        }
    }
    return true;
}

void searchMinimumTree(const Graph& graph, int nextEdge, int needed, IntList& chosen,
                       int weight, bool& found, int& bestWeight) {
    if (needed == 0) {
        if (selectedEdgesFormTree(graph, chosen) && (!found || weight < bestWeight)) {
            bestWeight = weight;
            found = true;
        }
        return;
    }
    int lastStart = graph.edgeCount() - needed;
    for (int e = nextEdge; e <= lastStart; ++e) {
        chosen.push(e);
        searchMinimumTree(graph, e + 1, needed - 1, chosen,
                          weight + graph.edge(e).weight, found, bestWeight);
        chosen.pop();
    }
}

bool hasCycleCertificate(const Graph& graph, const IntList& cycle, bool directed) {
    if (!pathCycleShape(cycle, false)) {
        return false;
    }
    for (int i = 0; i + 1 < cycle.size(); ++i) {
        int weight = 0;
        if (!findMinimumArcWeight(graph, cycle[i], cycle[i + 1], weight)) {
            return false;
        }
        if (directed) {
            int edgeId = graph.findEdge(cycle[i], cycle[i + 1]);
            if (edgeId == NONE || !graph.edge(edgeId).directed ||
                graph.edge(edgeId).from != cycle[i] || graph.edge(edgeId).to != cycle[i + 1]) {
                return false;
            }
        }
    }
    if (cycle.size() == 3 && cycle[0] != cycle[1]) {
        int parallel = 0;
        for (int e = 0; e < graph.edgeCount(); ++e) {
            const Edge& edge = graph.edge(e);
            if (!edge.directed &&
                ((edge.from == cycle[0] && edge.to == cycle[1]) ||
                 (edge.from == cycle[1] && edge.to == cycle[0]))) {
                ++parallel;
            }
        }
        return directed || parallel >= 2;
    }
    return true;
}

}

void ValidationReport::add(const std::string& name, bool passed, const std::string& detail) {
    CheckResult result;
    result.name = name;
    result.passed = passed;
    result.detail = detail;
    checks_.push(result);
}

void ValidationReport::merge(const ValidationReport& other) {
    for (int i = 0; i < other.total(); ++i) {
        checks_.push(other.check(i));
    }
}

bool ValidationReport::allPassed() const {
    for (int i = 0; i < checks_.size(); ++i) {
        if (!checks_[i].passed) {
            return false;
        }
    }
    return true;
}

int ValidationReport::total() const {
    return checks_.size();
}

int ValidationReport::passedCount() const {
    int count = 0;
    for (int i = 0; i < checks_.size(); ++i) {
        if (checks_[i].passed) {
            ++count;
        }
    }
    return count;
}

const CheckResult& ValidationReport::check(int i) const {
    return checks_[i];
}

std::string ValidationReport::toText() const {
    std::string text;
    for (int i = 0; i < checks_.size(); ++i) {
        if (i > 0) {
            text += "\n";
        }
        text += checks_[i].passed ? "[PASS] " : "[FAIL] ";
        text += checks_[i].name;
        if (!checks_[i].detail.empty()) {
            text += " - ";
            text += checks_[i].detail;
        }
    }
    return text;
}

ValidationReport validateTraversal(const Graph& g, int source, const IntList& order,
                                   const IntList& parent, const IntList& parentEdge, bool isBfs) {
    ValidationReport report;
    int n = g.vertexCount();
    bool sourceValid = validVertexId(g, source);
    report.add("source vertex is valid", sourceValid);
    if (!sourceValid) {
        return report;
    }
    bool sizesValid = parent.size() == n && parentEdge.size() == n;
    report.add("parent arrays match vertex count", sizesValid);
    if (!sizesValid) {
        return report;
    }
    IntList reachable = reachableVertices(g, source);
    IntList position;
    position.assign(n, NONE);
    bool orderValid = true;
    for (int i = 0; i < order.size(); ++i) {
        int vertex = order[i];
        if (!validVertexId(g, vertex) || position[vertex] != NONE) {
            orderValid = false;
            continue;
        }
        position[vertex] = i;
        if (reachable[vertex] == 0) {
            orderValid = false;
        }
    }
    bool allReachableVisited = true;
    for (int v = 0; v < n; ++v) {
        if ((reachable[v] != 0) != (position[v] != NONE)) {
            allReachableVisited = false;
        }
    }
    report.add("traversal visits each reachable vertex once", orderValid && allReachableVisited);
    report.add("traversal begins at source",
               !order.empty() && order[0] == source);

    IntList bfsDistance;
    bfsDistance.assign(n, INF_DIST);
    Queue<int> queue;
    bfsDistance[source] = 0;
    queue.push(source);
    while (!queue.empty()) {
        int current = queue.pop();
        const Vec<AdjEntry>& entries = g.adj(current);
        for (int i = 0; i < entries.size(); ++i) {
            int next = entries[i].to;
            if (bfsDistance[next] == INF_DIST) {
                bfsDistance[next] = bfsDistance[current] + 1;
                queue.push(next);
            }
        }
    }

    bool parentsValid = parent[source] == NONE && parentEdge[source] == NONE;
    bool orderRespectsParents = true;
    bool bfsLayersValid = true;
    for (int v = 0; v < n; ++v) {
        if (reachable[v] == 0 || v == source) {
            continue;
        }
        int p = parent[v];
        int edgeId = parentEdge[v];
        bool valid = validVertexId(g, p) && edgeId >= 0 && edgeId < g.edgeCount();
        if (valid) {
            const Edge& edge = g.edge(edgeId);
            valid = edge.directed ? (edge.from == p && edge.to == v) :
                    ((edge.from == p && edge.to == v) || (edge.from == v && edge.to == p));
        }
        if (!valid) {
            parentsValid = false;
            continue;
        }
        if (position[p] == NONE || position[v] == NONE || position[p] >= position[v]) {
            orderRespectsParents = false;
        }
        if (isBfs && bfsDistance[v] != bfsDistance[p] + 1) {
            parentsValid = false;
        }
        if (isBfs && bfsDistance[v] < bfsDistance[p]) {
            bfsLayersValid = false;
        }
    }
    report.add("parent links are real traversal edges", parentsValid);
    report.add("parents appear before children", orderRespectsParents);
    if (isBfs) {
        int previousDistance = -1;
        for (int i = 0; i < order.size(); ++i) {
            int v = order[i];
            if (validVertexId(g, v) && bfsDistance[v] < previousDistance) {
                bfsLayersValid = false;
            } else if (validVertexId(g, v)) {
                previousDistance = bfsDistance[v];
            }
        }
        report.add("BFS order follows nondecreasing shortest layers", bfsLayersValid);
    }
    return report;
}

ValidationReport validateComponents(const Graph& g, const IntList& comp, int count) {
    ValidationReport report;
    if (!g.isFullyUndirected()) {
        report.add("graph is undirected", false);
        return report;
    }
    report.add("component array matches vertex count", comp.size() == g.vertexCount());
    if (comp.size() != g.vertexCount()) {
        return report;
    }
    bool idsValid = count >= 0;
    for (int v = 0; v < comp.size(); ++v) {
        if (comp[v] < 0 || comp[v] >= count) {
            idsValid = false;
        }
    }
    report.add("component ids are in range", idsValid);
    if (!idsValid) {
        return report;
    }

    IntList expected;
    expected.assign(g.vertexCount(), NONE);
    Queue<int> queue;
    int actualCount = 0;
    for (int root = 0; root < g.vertexCount(); ++root) {
        if (expected[root] != NONE) {
            continue;
        }
        expected[root] = actualCount;
        queue.push(root);
        while (!queue.empty()) {
            int current = queue.pop();
            const Vec<AdjEntry>& entries = g.adj(current);
            for (int i = 0; i < entries.size(); ++i) {
                int next = entries[i].to;
                if (expected[next] == NONE) {
                    expected[next] = actualCount;
                    queue.push(next);
                }
            }
        }
        ++actualCount;
    }
    bool partitionValid = count == actualCount;
    for (int a = 0; a < g.vertexCount(); ++a) {
        for (int b = a + 1; b < g.vertexCount(); ++b) {
            if ((expected[a] == expected[b]) != (comp[a] == comp[b])) {
                partitionValid = false;
            }
        }
    }
    report.add("component labels match graph connectivity", partitionValid);
    return report;
}

ValidationReport validateCycle(const Graph& g, const IntList& cycleVertices) {
    ValidationReport report;
    bool undirected = g.isFullyUndirected();
    report.add("cycle graph is undirected", undirected);
    bool valid = undirected && hasCycleCertificate(g, cycleVertices, false);
    if (valid) {
        for (int i = 0; i < cycleVertices.size(); ++i) {
            if (!validVertexId(g, cycleVertices[i])) {
                valid = false;
            }
        }
    }
    report.add("cycle certificate is closed and uses graph edges", valid);
    return report;
}

ValidationReport validateShortestPaths(const Graph& g, int source, const IntList& dist,
                                       const IntList& parent) {
    ValidationReport report;
    bool sourceValid = validVertexId(g, source);
    report.add("source vertex is valid", sourceValid);
    bool sizesValid = dist.size() == g.vertexCount() && parent.size() == g.vertexCount();
    report.add("distance and parent arrays match vertex count", sizesValid);
    if (!sourceValid || !sizesValid) {
        return report;
    }
    IntList reachable = reachableVertices(g, source);
    bool sourceValidState = dist[source] == 0 && parent[source] == NONE;
    report.add("source distance and parent are correct", sourceValidState);
    bool reachabilityValid = true;
    for (int v = 0; v < g.vertexCount(); ++v) {
        if ((reachable[v] == 0 && (dist[v] != INF_DIST || parent[v] != NONE)) ||
            (reachable[v] != 0 && dist[v] == INF_DIST)) {
            reachabilityValid = false;
        }
    }
    report.add("finite distances match source reachability", reachabilityValid);

    bool parentPathsValid = true;
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (v == source || dist[v] == INF_DIST) {
            continue;
        }
        int current = v;
        int steps = 0;
        while (current != source && steps < g.vertexCount()) {
            int p = parent[current];
            if (!validVertexId(g, p) ||
                !hasArcWeight(g, p, current,
                              static_cast<long long>(dist[current]) - dist[p])) {
                parentPathsValid = false;
                break;
            }
            current = p;
            ++steps;
        }
        if (current != source) {
            parentPathsValid = false;
        }
    }
    report.add("parent paths are valid and equal reported distances", parentPathsValid);

    bool inequalitiesValid = true;
    for (int u = 0; u < g.vertexCount(); ++u) {
        if (dist[u] == INF_DIST) {
            continue;
        }
        const Vec<AdjEntry>& entries = g.adj(u);
        for (int i = 0; i < entries.size(); ++i) {
            int weight = g.edge(entries[i].edgeId).weight;
            long long candidate = static_cast<long long>(dist[u]) + weight;
            if (dist[entries[i].to] == INF_DIST || dist[entries[i].to] > candidate) {
                inequalitiesValid = false;
            }
        }
    }
    report.add("all edge relaxation inequalities hold", inequalitiesValid);
    return report;
}

ValidationReport validateRoute(const Graph& g, const IntList& vertexPath, int claimedCost) {
    ValidationReport report;
    bool routeValid = !vertexPath.empty();
    long long total = 0;
    for (int i = 0; i + 1 < vertexPath.size(); ++i) {
        int from = vertexPath[i];
        int to = vertexPath[i + 1];
        if (!validVertexId(g, from) || !validVertexId(g, to)) {
            routeValid = false;
            continue;
        }
        int weight = 0;
        if (!findMinimumArcWeight(g, from, to, weight)) {
            routeValid = false;
        } else {
            total += weight;
        }
    }
    report.add("route uses existing directed arcs or undirected edges", routeValid);
    report.add("route cost matches edge weights",
               routeValid && total == claimedCost,
               fmt("claimed %d, computed %lld", claimedCost, total));
    return report;
}

ValidationReport validateNegativeCycle(const Graph& g, int source,
                                       const IntList& cycleVertices) {
    ValidationReport report;
    bool directed = g.isFullyDirected();
    report.add("negative-cycle graph is directed", directed);
    bool shapeValid = directed && pathCycleShape(cycleVertices, false);
    if (shapeValid) {
        for (int i = 0; i < cycleVertices.size(); ++i) {
            if (!validVertexId(g, cycleVertices[i])) {
                shapeValid = false;
            }
        }
    }
    long long total = 0;
    bool edgesValid = shapeValid;
    for (int i = 0; edgesValid && i + 1 < cycleVertices.size(); ++i) {
        int weight = 0;
        if (!findMinimumArcWeight(g, cycleVertices[i], cycleVertices[i + 1], weight)) {
            edgesValid = false;
        } else {
            total += weight;
        }
    }
    report.add("cycle is a valid directed closed walk", edgesValid);
    report.add("cycle has negative total weight", edgesValid && total < 0,
               fmt("cycle weight %lld", total));

    bool sourceValid = validVertexId(g, source);
    bool reachable = false;
    if (sourceValid && shapeValid) {
        IntList fromSource = reachableVertices(g, source);
        for (int i = 0; i + 1 < cycleVertices.size(); ++i) {
            if (fromSource[cycleVertices[i]] != 0) {
                reachable = true;
            }
        }
    }
    report.add("negative cycle is reachable from source", sourceValid && reachable);
    return report;
}

ValidationReport validateMst(const Graph& g, const IntList& edges, int totalWeight) {
    ValidationReport report;
    bool undirected = g.isFullyUndirected();
    report.add("MST graph is undirected", undirected);
    if (!undirected) {
        return report;
    }
    int n = g.vertexCount();
    report.add("graph is non-empty", n > 0);
    if (n <= 0) {
        return report;
    }
    bool idsValid = true;
    IntList seen;
    seen.assign(g.edgeCount(), 0);
    long long computedWeight = 0;
    for (int i = 0; i < edges.size(); ++i) {
        int edgeId = edges[i];
        if (edgeId < 0 || edgeId >= g.edgeCount() || seen[edgeId] != 0) {
            idsValid = false;
            continue;
        }
        seen[edgeId] = 1;
        computedWeight += g.edge(edgeId).weight;
    }
    report.add("MST edges are valid and unique", idsValid);
    report.add("MST has V-1 edges", edges.size() == n - 1);
    report.add("reported MST weight matches selected edges",
               idsValid && computedWeight == totalWeight);

    bool tree = idsValid && selectedEdgesFormTree(g, edges);
    report.add("MST edges form a connected acyclic tree", tree);
    int components = countComponentsExcluding(g, NONE, NONE);
    report.add("input graph is connected", components == 1);
    if (components != 1) {
        return report;
    }

    bool found = false;
    int bestWeight = 0;
    IntList chosen;
    searchMinimumTree(g, 0, n - 1, chosen, 0, found, bestWeight);
    report.add("MST weight is minimum by exhaustive edge subsets",
               found && computedWeight == bestWeight,
               fmt("minimum %d, candidate %lld", bestWeight, computedWeight));
    return report;
}

ValidationReport compareKruskalPrim(const Graph& g) {
    ValidationReport report;
    if (!g.isFullyUndirected() || g.vertexCount() == 0 ||
        countComponentsExcluding(g, NONE, NONE) != 1) {
        report.add("Kruskal and Prim are defined for a connected undirected graph", false);
        return report;
    }
    MstResult kruskal = runKruskal(g);
    MstResult prim = runPrim(g, 0);
    report.add("Kruskal returns a spanning tree", kruskal.spanning);
    report.add("Prim returns a spanning tree", prim.spanning);
    report.add("Kruskal and Prim totals match",
               kruskal.totalWeight == prim.totalWeight,
               fmt("Kruskal %d, Prim %d", kruskal.totalWeight, prim.totalWeight));
    return report;
}

ValidationReport validateTopoOrder(const Graph& g, const IntList& order) {
    ValidationReport report;
    bool directed = g.isFullyDirected();
    report.add("topological-sort graph is directed", directed);
    if (!directed) {
        return report;
    }
    int n = g.vertexCount();
    IntList position;
    position.assign(n, NONE);
    bool permutation = order.size() == n;
    for (int i = 0; i < order.size(); ++i) {
        int v = order[i];
        if (!validVertexId(g, v) || position[v] != NONE) {
            permutation = false;
        } else {
            position[v] = i;
        }
    }
    report.add("topological order contains every vertex once", permutation);
    bool edgesOrdered = permutation;
    if (permutation) {
        for (int e = 0; e < g.edgeCount(); ++e) {
            const Edge& edge = g.edge(e);
            if (position[edge.from] >= position[edge.to]) {
                edgesOrdered = false;
            }
        }
    }
    report.add("every directed edge points forward in order", edgesOrdered);
    return report;
}

ValidationReport validateTopoImpossible(const Graph& g, const IntList& cycle) {
    ValidationReport report;
    bool directed = g.isFullyDirected();
    report.add("topological-sort graph is directed", directed);
    report.add("cycle certificate proves no topological order",
               directed && hasCycleCertificate(g, cycle, true));
    return report;
}

ValidationReport validateBipartite(const Graph& g, const IntList& colour) {
    ValidationReport report;
    bool undirected = g.isFullyUndirected();
    report.add("bipartite graph is undirected", undirected);
    if (!undirected) {
        return report;
    }
    bool coloursValid = colour.size() == g.vertexCount();
    for (int v = 0; v < colour.size(); ++v) {
        if (colour[v] != 0 && colour[v] != 1) {
            coloursValid = false;
        }
    }
    report.add("every vertex has one of two colours", coloursValid);
    bool edgesValid = coloursValid;
    if (coloursValid) {
        for (int e = 0; e < g.edgeCount(); ++e) {
            const Edge& edge = g.edge(e);
            if (colour[edge.from] == colour[edge.to]) {
                edgesValid = false;
            }
        }
    }
    report.add("no edge joins equal colours", edgesValid);
    return report;
}

ValidationReport validateOddCycle(const Graph& g, const IntList& cycleVertices) {
    ValidationReport report;
    bool undirected = g.isFullyUndirected();
    report.add("odd-cycle graph is undirected", undirected);
    bool valid = undirected && pathCycleShape(cycleVertices, true);
    for (int i = 0; valid && i < cycleVertices.size(); ++i) {
        if (!validVertexId(g, cycleVertices[i])) {
            valid = false;
        }
    }
    for (int i = 0; valid && i + 1 < cycleVertices.size(); ++i) {
        if (!g.hasEdge(cycleVertices[i], cycleVertices[i + 1])) {
            valid = false;
        }
    }
    if (valid && cycleVertices.size() == 3 && cycleVertices[0] != cycleVertices[1]) {
        int parallels = 0;
        for (int e = 0; e < g.edgeCount(); ++e) {
            const Edge& edge = g.edge(e);
            if (!edge.directed &&
                ((edge.from == cycleVertices[0] && edge.to == cycleVertices[1]) ||
                 (edge.from == cycleVertices[1] && edge.to == cycleVertices[0]))) {
                ++parallels;
            }
        }
        valid = parallels >= 2;
    }
    report.add("certificate is a valid odd cycle", valid);
    return report;
}

ValidationReport validateBridgesArticulation(const Graph& g, const IntList& bridges,
                                             const IntList& artVerts) {
    ValidationReport report;
    bool undirected = g.isFullyUndirected();
    report.add("cut-analysis graph is undirected", undirected);
    if (!undirected) {
        return report;
    }
    int baseline = countComponentsExcluding(g, NONE, NONE);
    bool bridgesValid = true;
    IntList seenEdges;
    seenEdges.assign(g.edgeCount(), 0);
    for (int i = 0; i < bridges.size(); ++i) {
        int edge = bridges[i];
        if (edge < 0 || edge >= g.edgeCount() || seenEdges[edge] != 0) {
            bridgesValid = false;
        } else {
            seenEdges[edge] = 1;
        }
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        bool isBridge = countComponentsExcluding(g, NONE, e) > baseline;
        if ((seenEdges[e] != 0) != isBridge) {
            bridgesValid = false;
        }
    }
    report.add("bridge set matches edge-removal component counts", bridgesValid);

    bool articulationValid = true;
    IntList seenVertices;
    seenVertices.assign(g.vertexCount(), 0);
    for (int i = 0; i < artVerts.size(); ++i) {
        int vertex = artVerts[i];
        if (!validVertexId(g, vertex) || seenVertices[vertex] != 0) {
            articulationValid = false;
        } else {
            seenVertices[vertex] = 1;
        }
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        bool isArticulation = countComponentsExcluding(g, v, NONE) > baseline;
        if ((seenVertices[v] != 0) != isArticulation) {
            articulationValid = false;
        }
    }
    report.add("articulation set matches vertex-removal component counts",
               articulationValid);
    return report;
}

ValidationReport validateFlow(const Graph& g, int s, int t, const IntList& flow, int value,
                              const IntList& sourceSide) {
    ValidationReport report;
    bool directed = g.isFullyDirected();
    report.add("flow network is directed", directed);
    bool terminalsValid = validVertexId(g, s) && validVertexId(g, t) && s != t;
    report.add("source and sink are valid and distinct", terminalsValid);
    bool sizesValid = flow.size() == g.edgeCount() && sourceSide.size() == g.vertexCount();
    report.add("flow and cut arrays have correct sizes", sizesValid);
    if (!directed || !terminalsValid || !sizesValid) {
        return report;
    }

    bool capacityValid = true;
    IntList net;
    net.assign(g.vertexCount(), 0);
    for (int e = 0; e < g.edgeCount(); ++e) {
        int capacity = g.edge(e).capacity;
        if (capacity < 0 || flow[e] < 0 || flow[e] > capacity) {
            capacityValid = false;
        } else {
            net[g.edge(e).from] += flow[e];
            net[g.edge(e).to] -= flow[e];
        }
    }
    report.add("every edge flow respects capacity", capacityValid);
    bool conservationValid = value >= 0 && net[s] == value && net[t] == -value;
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (v != s && v != t && net[v] != 0) {
            conservationValid = false;
        }
    }
    report.add("flow conservation and value hold", conservationValid);

    bool cutFlagsValid = true;
    for (int v = 0; v < sourceSide.size(); ++v) {
        if (sourceSide[v] != 0 && sourceSide[v] != 1) {
            cutFlagsValid = false;
        }
    }
    bool cutSeparatesTerminals = cutFlagsValid && sourceSide[s] == 1 && sourceSide[t] == 0;
    report.add("reported cut separates source and sink", cutSeparatesTerminals);
    int cutCapacity = 0;
    if (cutFlagsValid) {
        for (int e = 0; e < g.edgeCount(); ++e) {
            const Edge& edge = g.edge(e);
            if (sourceSide[edge.from] == 1 && sourceSide[edge.to] == 0) {
                cutCapacity += edge.capacity;
            }
        }
    }
    report.add("maximum-flow value equals reported cut capacity",
               cutFlagsValid && cutSeparatesTerminals && cutCapacity == value,
               fmt("flow %d, cut %d", value, cutCapacity));
    return report;
}

int countComponentsExcluding(const Graph& g, int skipVertex, int skipEdge) {
    if (!g.isFullyUndirected()) {
        throw std::invalid_argument("component counting requires an undirected graph");
    }
    if (skipVertex != NONE && !validVertexId(g, skipVertex)) {
        throw std::out_of_range("excluded vertex id out of range");
    }
    if (skipEdge != NONE && (skipEdge < 0 || skipEdge >= g.edgeCount())) {
        throw std::out_of_range("excluded edge id out of range");
    }
    IntList visited;
    visited.assign(g.vertexCount(), 0);
    Queue<int> queue;
    int count = 0;
    for (int root = 0; root < g.vertexCount(); ++root) {
        if (root == skipVertex || visited[root] != 0) {
            continue;
        }
        ++count;
        visited[root] = 1;
        queue.push(root);
        while (!queue.empty()) {
            int current = queue.pop();
            const Vec<AdjEntry>& entries = g.adj(current);
            for (int i = 0; i < entries.size(); ++i) {
                const AdjEntry& entry = entries[i];
                if (entry.edgeId == skipEdge || entry.to == skipVertex ||
                    visited[entry.to] != 0) {
                    continue;
                }
                visited[entry.to] = 1;
                queue.push(entry.to);
            }
        }
    }
    return count;
}
