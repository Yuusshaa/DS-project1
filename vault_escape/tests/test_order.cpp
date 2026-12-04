#include "testkit.h"

#include "../src/core/algorithms.h"

static Graph makeDag() {
    Graph graph;
    for (int i = 0; i < 6; ++i) {
        graph.addVertex(fmt("T%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 2, 1, 0, true);
    graph.addEdge(0, 3, 1, 0, true);
    graph.addEdge(1, 3, 1, 0, true);
    graph.addEdge(1, 4, 1, 0, true);
    graph.addEdge(2, 5, 1, 0, true);
    graph.addEdge(3, 5, 1, 0, true);
    graph.addEdge(4, 5, 1, 0, true);
    return graph;
}

static Graph makeCyclicDigraph() {
    Graph graph;
    for (int i = 0; i < 5; ++i) {
        graph.addVertex(fmt("C%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 1, 0, true);
    graph.addEdge(1, 2, 1, 0, true);
    graph.addEdge(2, 1, 1, 0, true);
    graph.addEdge(2, 3, 1, 0, true);
    graph.addEdge(3, 4, 1, 0, true);
    return graph;
}

static Graph makeBipartiteGraph() {
    Graph graph;
    for (int i = 0; i < 6; ++i) {
        graph.addVertex(fmt("B%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 0);
    graph.addEdge(3, 4);
    return graph;
}

static Graph makeOddCycle() {
    Graph graph;
    for (int i = 0; i < 4; ++i) {
        graph.addVertex(fmt("O%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 0);
    graph.addEdge(2, 3);
    return graph;
}

static bool directedCycleIsValid(const Graph& graph, const IntList& cycle) {
    if (cycle.size() < 2 || cycle[0] != cycle.back()) {
        return false;
    }
    for (int i = 0; i + 1 < cycle.size(); ++i) {
        int edgeId = graph.findEdge(cycle[i], cycle[i + 1]);
        if (edgeId == NONE || !graph.edge(edgeId).directed ||
            graph.edge(edgeId).from != cycle[i] || graph.edge(edgeId).to != cycle[i + 1]) {
            return false;
        }
    }
    return true;
}

static bool oddCycleIsValid(const Graph& graph, const IntList& cycle) {
    if (cycle.size() < 2 || cycle[0] != cycle.back() ||
        (cycle.size() - 1) % 2 == 0) {
        return false;
    }
    for (int i = 0; i + 1 < cycle.size(); ++i) {
        if (!graph.hasEdge(cycle[i], cycle[i + 1])) {
            return false;
        }
    }
    return true;
}

static void testKahn(TestKit& tests) {
    Graph dag = makeDag();
    KahnMachine machine;
    machine.init(dag);
    tests.checkEqInt("Kahn starts with two zero-indegree vertices", 2, machine.ready().size());
    tests.checkEqInt("Kahn initial ready list is ascending", 0, machine.ready()[0]);
    tests.check("Kahn identifies available vertex", machine.isAvailable(1));
    tests.check("Kahn rejects unavailable vertex", !machine.isAvailable(5));
    std::string before = machine.stateString();
    tests.check("Kahn rejects unavailable take", !machine.take(5));
    tests.checkEqStr("Kahn invalid take leaves state unchanged", before, machine.stateString());
    tests.check("Kahn accepts any currently ready vertex", machine.take(1));
    tests.checkEqInt("Kahn preserves FIFO order after chosen vertex", 0, machine.ready()[0]);
    while (machine.autoStep()) {
    }
    tests.check("Kahn completes DAG", machine.completed());
    tests.check("Kahn finished DAG is not stuck", !machine.stuck());
    tests.checkEqInt("Kahn outputs every vertex", dag.vertexCount(), machine.order().size());
    for (int e = 0; e < dag.edgeCount(); ++e) {
        const Edge& edge = dag.edge(e);
        tests.check("Kahn output respects every directed edge",
                    machine.order().indexOf(edge.from) < machine.order().indexOf(edge.to));
    }

    TopoResult result = runKahn(dag);
    tests.check("Kahn wrapper reports DAG", result.ok);
    tests.checkEqInt("Kahn wrapper has no remaining vertices", 0, result.remaining.size());

    Graph cyclic = makeCyclicDigraph();
    KahnMachine cyclicMachine;
    cyclicMachine.init(cyclic);
    tests.check("Kahn removes available prefix before cycle", cyclicMachine.autoStep());
    tests.check("Kahn cyclic graph becomes stuck", cyclicMachine.stuck());
    tests.check("Kahn stuck graph is finished", cyclicMachine.finished());
    tests.checkEqInt("Kahn processes only zero-indegree prefix", 1,
                     cyclicMachine.order().size());
    IntList certificate = cyclicMachine.cycleCertificate();
    tests.check("Kahn produces a directed cycle certificate",
                directedCycleIsValid(cyclic, certificate));
    TopoResult impossible = runKahn(cyclic);
    tests.check("Kahn wrapper reports cycle", !impossible.ok);
    tests.checkEqInt("Kahn wrapper reports remaining vertices", 4,
                     impossible.remaining.size());
    tests.check("Kahn wrapper carries cycle certificate",
                directedCycleIsValid(cyclic, impossible.cycle));
}

static void testBipartite(TestKit& tests) {
    Graph graph = makeBipartiteGraph();
    BipartiteMachine machine;
    machine.init(graph, 0);
    tests.checkEqInt("Bipartite root starts colour zero", 0, machine.colour(0));
    tests.check("Bipartite machine starts without conflict", machine.bipartiteSoFar());
    tests.check("Bipartite advance exposes first neighbour", machine.advance());
    tests.checkEqInt("Bipartite pending kind is uncoloured", PN_UNCOLORED,
                     machine.pendingKind());
    tests.checkEqInt("Bipartite pending vertex", 1, machine.pendingNeighbor());
    std::string before = machine.stateString();
    tests.check("Bipartite rejects wrong colour", !machine.assign(0));
    tests.checkEqStr("Bipartite wrong colour leaves state unchanged",
                     before, machine.stateString());
    tests.check("Bipartite accepts opposite colour", machine.assign(1));
    tests.checkEqInt("Bipartite assigns requested vertex", 1, machine.colour(1));
    while (machine.autoStep()) {
    }
    tests.check("Bipartite machine finishes component", machine.finished());
    tests.check("Bipartite machine finds no conflict", machine.bipartiteSoFar());

    BipartiteResult result = checkBipartite(graph);
    tests.check("Bipartite wrapper handles all components", result.bipartite);
    tests.checkEqInt("Bipartite wrapper colours isolated component", 0, result.colour[5]);
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        tests.check("Bipartite colouring separates every edge",
                    result.colour[edge.from] != result.colour[edge.to]);
    }

    Graph odd = makeOddCycle();
    BipartiteMachine oddMachine;
    oddMachine.init(odd, 0);
    while (oddMachine.pendingKind() != PN_CONFLICT && oddMachine.autoStep()) {
    }
    tests.checkEqInt("Odd-cycle machine identifies pending conflict",
                     PN_CONFLICT, oddMachine.pendingKind());
    tests.check("Odd-cycle machine reports conflict edge",
                oddMachine.conflictEdge() != NONE);
    tests.check("Odd-cycle conflict must be declared explicitly",
                !oddMachine.finished());
    tests.check("Odd-cycle declaration succeeds", oddMachine.declareConflict());
    tests.check("Odd-cycle machine finishes after declaration", oddMachine.finished());
    tests.check("Odd-cycle certificate is an odd closed walk",
                oddCycleIsValid(odd, oddMachine.oddCycle()));

    BipartiteResult oddResult = checkBipartite(odd);
    tests.check("Bipartite wrapper rejects odd cycle", !oddResult.bipartite);
    tests.check("Bipartite wrapper returns odd-cycle certificate",
                oddCycleIsValid(odd, oddResult.oddCycle));
}

int main(int argc, char** argv) {
    TestKit tests("order", argc, argv);
    testKahn(tests);
    testBipartite(tests);
    return tests.finish();
}
