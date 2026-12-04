#include "testkit.h"

#include "../src/core/algorithms.h"
#include "../src/core/validator.h"

class RandomSource {
public:
    explicit RandomSource(unsigned int seed) : state_(seed) {}

    unsigned int next() {
        state_ = state_ * 1664525u + 1013904223u;
        return state_;
    }

    int choose(int limit) {
        return static_cast<int>(next() % static_cast<unsigned int>(limit));
    }

private:
    unsigned int state_;
};

static int rootOf(const IntList& parent, int vertex) {
    while (parent[vertex] != vertex) {
        vertex = parent[vertex];
    }
    return vertex;
}

static bool bruteMinimumTree(const Graph& graph, int& bestWeight) {
    int edgeCount = graph.edgeCount();
    int required = graph.vertexCount() - 1;
    bool found = false;
    unsigned int subsetCount = 1u << edgeCount;
    for (unsigned int mask = 0; mask < subsetCount; ++mask) {
        int selected = 0;
        for (int e = 0; e < edgeCount; ++e) {
            if ((mask & (1u << e)) != 0) {
                ++selected;
            }
        }
        if (selected != required) {
            continue;
        }
        IntList parent;
        parent.assign(graph.vertexCount(), 0);
        for (int v = 0; v < graph.vertexCount(); ++v) {
            parent[v] = v;
        }
        int weight = 0;
        bool acyclic = true;
        for (int e = 0; e < edgeCount; ++e) {
            if ((mask & (1u << e)) == 0) {
                continue;
            }
            const Edge& edge = graph.edge(e);
            int fromRoot = rootOf(parent, edge.from);
            int toRoot = rootOf(parent, edge.to);
            if (fromRoot == toRoot) {
                acyclic = false;
                break;
            }
            parent[fromRoot] = toRoot;
            weight += edge.weight;
        }
        if (acyclic && (!found || weight < bestWeight)) {
            found = true;
            bestWeight = weight;
        }
    }
    return found;
}

static int bruteMinimumCut(const Graph& graph, int source, int sink) {
    int best = INF_DIST;
    unsigned int subsetCount = 1u << graph.vertexCount();
    for (unsigned int mask = 0; mask < subsetCount; ++mask) {
        if ((mask & (1u << source)) == 0 || (mask & (1u << sink)) != 0) {
            continue;
        }
        int capacity = 0;
        for (int e = 0; e < graph.edgeCount(); ++e) {
            const Edge& edge = graph.edge(e);
            bool fromInside = (mask & (1u << edge.from)) != 0;
            bool toInside = (mask & (1u << edge.to)) != 0;
            if (fromInside && !toInside) {
                capacity += edge.capacity;
            }
        }
        if (capacity < best) {
            best = capacity;
        }
    }
    return best;
}

static void recordFailure(bool& passed, std::string& detail, int sample,
                          const char* reason) {
    if (passed) {
        passed = false;
        detail = fmt("sample %d: %s", sample, reason);
    }
}

static Graph randomNonnegativeDigraph(RandomSource& random) {
    Graph graph;
    int count = 2 + random.choose(6);
    for (int v = 0; v < count; ++v) {
        graph.addVertex(fmt("R%d", v), static_cast<float>(v), 0.0f);
    }
    for (int from = 0; from < count; ++from) {
        for (int to = 0; to < count; ++to) {
            if (from != to && random.choose(5) == 0) {
                graph.addEdge(from, to, random.choose(10), 0, true);
            }
        }
    }
    return graph;
}

static Graph randomConnectedUndirected(RandomSource& random) {
    Graph graph;
    int count = 2 + random.choose(5);
    for (int v = 0; v < count; ++v) {
        graph.addVertex(fmt("U%d", v), static_cast<float>(v), 0.0f);
    }
    for (int v = 1; v < count; ++v) {
        graph.addEdge(v, random.choose(v), random.choose(16) - 4);
    }
    int extraEdges = 0;
    for (int from = 0; from < count; ++from) {
        for (int to = from + 1; to < count; ++to) {
            if (extraEdges < 2 && !graph.hasEdge(from, to) &&
                random.choose(7) == 0) {
                graph.addEdge(from, to, random.choose(16) - 4);
                ++extraEdges;
            }
        }
    }
    return graph;
}

static Graph randomFlowNetwork(RandomSource& random) {
    Graph graph;
    int count = 2 + random.choose(5);
    for (int v = 0; v < count; ++v) {
        graph.addVertex(fmt("F%d", v), static_cast<float>(v), 0.0f);
    }
    for (int from = 0; from < count; ++from) {
        for (int to = from + 1; to < count; ++to) {
            if (random.choose(3) != 0) {
                graph.addEdge(from, to, 1, 1 + random.choose(9), true);
            }
        }
    }
    return graph;
}

static Graph randomDirectedGraph(RandomSource& random, int sample) {
    Graph graph;
    int count = 2 + random.choose(6);
    for (int v = 0; v < count; ++v) {
        graph.addVertex(fmt("D%d", v), static_cast<float>(v), 0.0f);
    }
    for (int from = 0; from < count; ++from) {
        for (int to = from + 1; to < count; ++to) {
            if (random.choose(4) == 0) {
                graph.addEdge(from, to, 1, 0, true);
            }
        }
    }
    if (sample % 2 == 0) {
        if (!graph.hasEdge(0, count - 1)) {
            graph.addEdge(0, count - 1, 1, 0, true);
        }
        graph.addEdge(count - 1, 0, 1, 0, true);
    }
    return graph;
}

static Graph randomUndirectedGraph(RandomSource& random) {
    Graph graph;
    int count = 2 + random.choose(7);
    for (int v = 0; v < count; ++v) {
        graph.addVertex(fmt("B%d", v), static_cast<float>(v), 0.0f);
    }
    for (int from = 0; from < count; ++from) {
        for (int to = from + 1; to < count; ++to) {
            if (random.choose(3) == 0) {
                graph.addEdge(from, to);
            }
        }
    }
    return graph;
}

static void testShortestPaths(TestKit& tests, RandomSource& random) {
    bool passed = true;
    std::string detail;
    int cases = 1000;
    for (int sample = 0; sample < cases; ++sample) {
        Graph graph = randomNonnegativeDigraph(random);
        DijkstraResult dijkstra = runDijkstra(graph, 0);
        BellmanFordResult bellman = runBellmanFord(graph, 0);
        if (!dijkstra.ok || bellman.negativeCycle) {
            recordFailure(passed, detail, sample, "unexpected shortest-path setup failure");
            continue;
        }
        for (int v = 0; v < graph.vertexCount(); ++v) {
            if (dijkstra.dist[v] != bellman.dist[v]) {
                recordFailure(passed, detail, sample, "Dijkstra differs from Bellman-Ford");
                break;
            }
        }
    }
    tests.check("1000 random nonnegative graphs: Dijkstra equals Bellman-Ford", passed);
    if (!passed) {
        std::printf("  %s\n", detail.c_str());
    }
}

static void testMinimumTrees(TestKit& tests, RandomSource& random) {
    bool passed = true;
    std::string detail;
    int cases = 1000;
    for (int sample = 0; sample < cases; ++sample) {
        Graph graph = randomConnectedUndirected(random);
        MstResult kruskal = runKruskal(graph);
        MstResult prim = runPrim(graph, 0);
        int bruteWeight = 0;
        bool bruteFound = bruteMinimumTree(graph, bruteWeight);
        if (!kruskal.spanning || !prim.spanning || !bruteFound ||
            kruskal.totalWeight != prim.totalWeight ||
            kruskal.totalWeight != bruteWeight) {
            recordFailure(passed, detail, sample, "MST algorithms differ from brute force");
        }
    }
    tests.check("1000 random connected graphs: Kruskal equals Prim and brute force", passed);
    if (!passed) {
        std::printf("  %s\n", detail.c_str());
    }
}

static void testMaximumFlow(TestKit& tests, RandomSource& random) {
    bool passed = true;
    std::string detail;
    int cases = 1000;
    for (int sample = 0; sample < cases; ++sample) {
        Graph graph = randomFlowNetwork(random);
        int sink = graph.vertexCount() - 1;
        FlowResult flow = runEdmondsKarp(graph, 0, sink);
        int cut = bruteMinimumCut(graph, 0, sink);
        ValidationReport report = validateFlow(graph, 0, sink, flow.flow,
                                               flow.value, flow.sourceSide);
        if (flow.value != cut || flow.cutCapacity != cut || !report.allPassed()) {
            recordFailure(passed, detail, sample, "flow differs from brute-force minimum cut");
        }
    }
    tests.check("1000 random flow networks: Edmonds-Karp equals brute-force min cut", passed);
    if (!passed) {
        std::printf("  %s\n", detail.c_str());
    }
}

static void testBridges(TestKit& tests, RandomSource& random) {
    bool passed = true;
    std::string detail;
    int cases = 1000;
    for (int sample = 0; sample < cases; ++sample) {
        Graph graph = randomUndirectedGraph(random);
        CutResult cuts = findBridgesAndArticulation(graph);
        int baseline = countComponentsExcluding(graph, NONE, NONE);
        bool matches = true;
        for (int e = 0; e < graph.edgeCount(); ++e) {
            bool expected = countComponentsExcluding(graph, NONE, e) > baseline;
            if (cuts.bridges.contains(e) != expected) {
                matches = false;
            }
        }
        if (!matches || !validateBridgesArticulation(
                graph, cuts.bridges, cuts.articulation).allPassed()) {
            recordFailure(passed, detail, sample, "low-link cuts differ from removal checks");
        }
    }
    tests.check("1000 random undirected graphs: bridges match edge removal", passed);
    if (!passed) {
        std::printf("  %s\n", detail.c_str());
    }
}

static void testTopologicalCertificates(TestKit& tests, RandomSource& random) {
    bool passed = true;
    std::string detail;
    int cases = 1000;
    for (int sample = 0; sample < cases; ++sample) {
        Graph graph = randomDirectedGraph(random, sample);
        TopoResult result = runKahn(graph);
        ValidationReport report = result.ok
            ? validateTopoOrder(graph, result.order)
            : validateTopoImpossible(graph, result.cycle);
        if (!report.allPassed()) {
            recordFailure(passed, detail, sample, "Kahn returned an invalid order/cycle proof");
        }
    }
    tests.check("1000 random directed graphs: Kahn certificates validate", passed);
    if (!passed) {
        std::printf("  %s\n", detail.c_str());
    }
}

static void testBipartiteCertificates(TestKit& tests, RandomSource& random) {
    bool passed = true;
    std::string detail;
    int cases = 1000;
    for (int sample = 0; sample < cases; ++sample) {
        Graph graph = randomUndirectedGraph(random);
        BipartiteResult result = checkBipartite(graph);
        ValidationReport report = result.bipartite
            ? validateBipartite(graph, result.colour)
            : validateOddCycle(graph, result.oddCycle);
        if (!report.allPassed()) {
            recordFailure(passed, detail, sample, "two-colouring/odd-cycle certificate invalid");
        }
    }
    tests.check("1000 random undirected graphs: bipartite certificates validate", passed);
    if (!passed) {
        std::printf("  %s\n", detail.c_str());
    }
}

int main(int argc, char** argv) {
    TestKit tests("random", argc, argv);
    RandomSource random(0xC0FFEEu);
    testShortestPaths(tests, random);
    testMinimumTrees(tests, random);
    testMaximumFlow(tests, random);
    testBridges(tests, random);
    testTopologicalCertificates(tests, random);
    testBipartiteCertificates(tests, random);
    return tests.finish();
}
