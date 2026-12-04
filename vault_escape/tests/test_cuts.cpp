#include "testkit.h"

#include "../src/core/algorithms.h"

static Graph makePathGraph() {
    Graph graph;
    for (int i = 0; i < 4; ++i) {
        graph.addVertex(fmt("P%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    return graph;
}

static Graph makeCycleGraph() {
    Graph graph;
    for (int i = 0; i < 4; ++i) {
        graph.addVertex(fmt("C%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 0);
    return graph;
}

static Graph makeParallelEdgeGraph() {
    Graph graph;
    for (int i = 0; i < 3; ++i) {
        graph.addVertex(fmt("M%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    return graph;
}

static int countComponentsSkipping(const Graph& graph, int skipVertex, int skipEdge) {
    IntList visited;
    visited.assign(graph.vertexCount(), 0);
    Queue<int> queue;
    int count = 0;
    for (int source = 0; source < graph.vertexCount(); ++source) {
        if (source == skipVertex || visited[source] != 0) {
            continue;
        }
        ++count;
        visited[source] = 1;
        queue.push(source);
        while (!queue.empty()) {
            int current = queue.pop();
            const Vec<AdjEntry>& entries = graph.adj(current);
            for (int i = 0; i < entries.size(); ++i) {
                if (entries[i].edgeId == skipEdge || entries[i].to == skipVertex ||
                    visited[entries[i].to] != 0) {
                    continue;
                }
                visited[entries[i].to] = 1;
                queue.push(entries[i].to);
            }
        }
    }
    return count;
}

static bool matchesRemovalOracle(const Graph& graph, const CutResult& result) {
    int baseline = countComponentsSkipping(graph, NONE, NONE);
    for (int e = 0; e < graph.edgeCount(); ++e) {
        bool expected = countComponentsSkipping(graph, NONE, e) > baseline;
        if (result.bridges.contains(e) != expected) {
            return false;
        }
    }
    for (int v = 0; v < graph.vertexCount(); ++v) {
        bool expected = countComponentsSkipping(graph, v, NONE) > baseline;
        if (result.articulation.contains(v) != expected) {
            return false;
        }
    }
    return true;
}

static void testPathAndCycle(TestKit& tests) {
    Graph path = makePathGraph();
    LowLinkMachine machine;
    machine.init(path);
    tests.check("Low-link search begins with empty stack", machine.stack().empty());
    tests.check("Low-link first micro-step discovers a root", machine.autoStep());
    tests.checkEqInt("Low-link root discovery number", 1, machine.disc(0));
    while (machine.autoStep()) {
    }
    tests.check("Low-link machine finishes", machine.finished());
    tests.checkEqInt("Path has three bridges", 3, machine.bridges().size());
    tests.check("Path vertices one and two are articulation points",
                machine.isArticulation(1) && machine.isArticulation(2));
    CutResult pathResult = findBridgesAndArticulation(path);
    tests.check("Path cuts match removal-and-recount oracle",
                matchesRemovalOracle(path, pathResult));
    tests.checkEqInt("Path bridge IDs are sorted", 0, pathResult.bridges[0]);
    tests.checkEqInt("Path articulation IDs are sorted", 1, pathResult.articulation[0]);

    Graph cycle = makeCycleGraph();
    CutResult cycleResult = findBridgesAndArticulation(cycle);
    tests.checkEqInt("Cycle has no bridges", 0, cycleResult.bridges.size());
    tests.checkEqInt("Cycle has no articulation points", 0,
                     cycleResult.articulation.size());
    tests.check("Cycle cuts match removal-and-recount oracle",
                matchesRemovalOracle(cycle, cycleResult));
}

static void testParallelAndDisconnected(TestKit& tests) {
    Graph parallel = makeParallelEdgeGraph();
    CutResult result = findBridgesAndArticulation(parallel);
    tests.checkEqInt("Parallel parent edges are not bridges", 1, result.bridges.size());
    tests.checkEqInt("Only edge to final vertex is bridge", 2, result.bridges[0]);
    tests.checkEqInt("Parallel-edge articulation point", 1, result.articulation[0]);
    tests.check("Parallel-edge result matches removal oracle",
                matchesRemovalOracle(parallel, result));

    Graph disconnected;
    for (int i = 0; i < 5; ++i) {
        disconnected.addVertex(fmt("D%d", i), static_cast<float>(i), 0.0f);
    }
    disconnected.addEdge(0, 1);
    disconnected.addEdge(1, 2);
    disconnected.addEdge(3, 4);
    CutResult disconnectedResult = findBridgesAndArticulation(disconnected);
    tests.checkEqInt("Disconnected paths return all bridges", 3,
                     disconnectedResult.bridges.size());
    tests.checkEqInt("Disconnected roots have discovery numbers",
                     disconnectedResult.disc[3] + 1, disconnectedResult.disc[4]);
    tests.check("Disconnected result matches removal oracle",
                matchesRemovalOracle(disconnected, disconnectedResult));
}

int main(int argc, char** argv) {
    TestKit tests("cuts", argc, argv);
    testPathAndCycle(tests);
    testParallelAndDisconnected(tests);
    return tests.finish();
}
