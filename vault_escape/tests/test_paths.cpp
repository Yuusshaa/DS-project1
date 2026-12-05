#include "testkit.h"

#include "../src/core/algorithms.h"

class PathTestRandom {
public:
    explicit PathTestRandom(unsigned int seed) : state_(seed) {}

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

static Graph makeDijkstraGraph() {
    Graph graph;
    for (int i = 0; i < 6; ++i) {
        graph.addVertex(fmt("V%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 0);
    graph.addEdge(2, 1, 1);
    graph.addEdge(1, 3, 2);
    graph.addEdge(2, 3, 8);
    graph.addEdge(3, 4, 3);
    return graph;
}

static Graph makeBellmanFordGraph() {
    Graph graph;
    for (int i = 0; i < 5; ++i) {
        graph.addVertex(fmt("V%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 4, 0, true);
    graph.addEdge(0, 2, 5, 0, true);
    graph.addEdge(1, 2, -2, 0, true);
    graph.addEdge(2, 3, 3, 0, true);
    graph.addEdge(1, 3, 4, 0, true);
    return graph;
}

static Graph makeReachableNegativeCycle() {
    Graph graph;
    for (int i = 0; i < 4; ++i) {
        graph.addVertex(fmt("V%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 1, 0, true);
    graph.addEdge(1, 2, -3, 0, true);
    graph.addEdge(2, 1, 1, 0, true);
    graph.addEdge(2, 3, 2, 0, true);
    return graph;
}

static bool isDirectedClosedCycle(const Graph& graph, const IntList& cycle) {
    if (cycle.size() < 2 || cycle[0] != cycle.back()) {
        return false;
    }
    int totalWeight = 0;
    for (int i = 0; i + 1 < cycle.size(); ++i) {
        int edgeId = graph.findEdge(cycle[i], cycle[i + 1]);
        if (edgeId == NONE || !graph.edge(edgeId).directed ||
            graph.edge(edgeId).from != cycle[i] || graph.edge(edgeId).to != cycle[i + 1]) {
            return false;
        }
        totalWeight += graph.edge(edgeId).weight;
    }
    return totalWeight < 0;
}

static Graph makeRandomNonnegativeDigraph(PathTestRandom& random) {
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

static void testDijkstra(TestKit& tests) {
    Graph graph = makeDijkstraGraph();
    DijkstraMachine machine;
    tests.check("Dijkstra accepts non-negative graph", machine.init(graph, 0));
    tests.checkEqInt("Dijkstra initial minimum", 0, machine.minTentative());
    tests.check("Dijkstra source is valid choice", machine.isValidChoice(0));
    tests.check("Dijkstra rejects non-minimum choice", !machine.isValidChoice(1));
    std::string before = machine.stateString();
    tests.check("Dijkstra rejects invalid settle", !machine.settle(1));
    tests.checkEqStr("Dijkstra invalid settle leaves state unchanged", before, machine.stateString());

    while (machine.autoStep()) {
    }
    tests.check("Dijkstra finishes with unreachable vertex", machine.finished());
    tests.checkEqInt("Dijkstra source distance", 0, machine.dist(0));
    tests.checkEqInt("Dijkstra handles zero-weight edge", 0, machine.dist(2));
    tests.checkEqInt("Dijkstra improves indirect route", 1, machine.dist(1));
    tests.checkEqInt("Dijkstra shortest distance", 3, machine.dist(3));
    tests.checkEqInt("Dijkstra final reachable distance", 6, machine.dist(4));
    tests.checkEqInt("Dijkstra unreachable distance", INF_DIST, machine.dist(5));
    tests.checkEqInt("Dijkstra parent edge for improved path", 2, machine.parentEdge(1));
    IntList path = machine.pathTo(4);
    tests.checkEqInt("Dijkstra path length", 5, path.size());
    tests.checkEqInt("Dijkstra path begins at source", 0, path[0]);
    tests.checkEqInt("Dijkstra path uses zero-cost intermediate", 2, path[1]);
    tests.checkEqInt("Dijkstra path ends at target", 4, path.back());
    tests.check("Dijkstra unreachable path is empty", machine.pathTo(5).empty());

    DijkstraResult result = runDijkstra(graph, 0);
    tests.check("Dijkstra wrapper succeeds", result.ok);
    tests.checkEqInt("Dijkstra wrapper distance matches machine", 6, result.dist[4]);

    Graph negative;
    negative.addVertex("A", 0.0f, 0.0f);
    negative.addVertex("B", 1.0f, 0.0f);
    negative.addEdge(0, 1, -1, 0, true);
    DijkstraMachine rejected;
    tests.check("Dijkstra rejects negative weights", !rejected.init(negative, 0));
    tests.check("Dijkstra exposes rejection reason", !rejected.error().empty());
    DijkstraResult rejectedResult = runDijkstra(negative, 0);
    tests.check("Dijkstra wrapper propagates negative-weight error", !rejectedResult.ok);
}

static void testBellmanFord(TestKit& tests) {
    Graph graph = makeBellmanFordGraph();
    BellmanFordMachine machine;
    machine.init(graph, 0);
    tests.checkEqInt("Bellman-Ford arc count", 5, machine.arcCount());
    tests.checkEqInt("Bellman-Ford starts at pass one", 1, machine.passNumber());
    tests.checkEqInt("Bellman-Ford preserves edge-id arc order", 0, machine.arc(0).edgeId);
    tests.checkEqInt("Bellman-Ford arc fields", 1, machine.arc(0).to);
    tests.check("Bellman-Ford first arc relaxes", machine.nextArcWouldRelax());
    std::string before = machine.stateString();
    tests.check("Bellman-Ford rejects wrong decision", !machine.decide(false));
    tests.checkEqStr("Bellman-Ford wrong decision leaves state unchanged",
                     before, machine.stateString());

    while (machine.autoStep()) {
    }
    tests.check("Bellman-Ford finishes without negative cycle", machine.finished());
    tests.check("Bellman-Ford reports no negative cycle", !machine.negativeCycleDetected());
    tests.checkEqInt("Bellman-Ford negative-edge distance", 2, machine.dist(2));
    tests.checkEqInt("Bellman-Ford target distance", 5, machine.dist(3));
    tests.checkEqInt("Bellman-Ford disconnected vertex", INF_DIST, machine.dist(4));
    tests.checkEqInt("Bellman-Ford early-stop pass", 2, machine.passNumber());

    BellmanFordResult result = runBellmanFord(graph, 0);
    tests.check("Bellman-Ford wrapper reports no cycle", !result.negativeCycle);
    tests.checkEqInt("Bellman-Ford wrapper distance", 5, result.dist[3]);

    Graph unreachableCycle;
    for (int i = 0; i < 4; ++i) {
        unreachableCycle.addVertex(fmt("U%d", i), static_cast<float>(i), 0.0f);
    }
    unreachableCycle.addEdge(0, 1, 2, 0, true);
    unreachableCycle.addEdge(2, 3, -2, 0, true);
    unreachableCycle.addEdge(3, 2, 1, 0, true);
    BellmanFordResult unreachableResult = runBellmanFord(unreachableCycle, 0);
    tests.check("Bellman-Ford ignores unreachable negative cycle",
                !unreachableResult.negativeCycle);
    tests.checkEqInt("Bellman-Ford unreachable cycle pocket remains infinite",
                     INF_DIST, unreachableResult.dist[2]);

    Graph cycleGraph = makeReachableNegativeCycle();
    BellmanFordMachine cycleMachine;
    cycleMachine.init(cycleGraph, 0);
    tests.checkEqInt("Bellman-Ford cycle test starts at pass one", 1,
                     cycleMachine.passNumber());
    cycleMachine.fastForwardPasses(cycleGraph.vertexCount() - 1);
    tests.check("Bellman-Ford fast-forward reaches detection pass",
                cycleMachine.inDetectionPass());
    while (cycleMachine.autoStep()) {
    }
    tests.check("Bellman-Ford detects source-reachable negative cycle",
                cycleMachine.negativeCycleDetected());
    tests.check("Bellman-Ford returns a valid negative cycle",
                isDirectedClosedCycle(cycleGraph, cycleMachine.negativeCycle()));
    BellmanFordResult cycleResult = runBellmanFord(cycleGraph, 0);
    tests.check("Bellman-Ford wrapper retains negative-cycle result",
                cycleResult.negativeCycle &&
                isDirectedClosedCycle(cycleGraph, cycleResult.cycle));
}

static void testRandomShortestPaths(TestKit& tests) {
    PathTestRandom random(0xC0FFEEu);
    std::string result = "all 300 graphs matched";
    for (int sample = 0; sample < 300; ++sample) {
        Graph graph = makeRandomNonnegativeDigraph(random);
        DijkstraResult dijkstra = runDijkstra(graph, 0);
        BellmanFordResult bellman = runBellmanFord(graph, 0);
        if (!dijkstra.ok || bellman.negativeCycle) {
            result = fmt("sample %d: unexpected setup failure", sample);
            break;
        }
        for (int v = 0; v < graph.vertexCount(); ++v) {
            if (dijkstra.dist[v] != bellman.dist[v]) {
                result = fmt("sample %d, vertex %d: Dijkstra=%d Bellman-Ford=%d",
                             sample, v, dijkstra.dist[v], bellman.dist[v]);
                break;
            }
        }
        if (result != "all 300 graphs matched") {
            break;
        }
    }
    tests.checkEqStr("300 random nonnegative graphs: Dijkstra equals Bellman-Ford",
                     "all 300 graphs matched", result);
}

int main(int argc, char** argv) {
    TestKit tests("paths", argc, argv);
    testDijkstra(tests);
    testBellmanFord(tests);
    testRandomShortestPaths(tests);
    return tests.finish();
}
