#include "testkit.h"

#include "../src/core/algorithms.h"

static Graph makeReverseResidualGraph() {
    Graph graph;
    const char* labels[] = {"Vault", "A", "B", "C", "D", "Air"};
    for (int i = 0; i < 6; ++i) {
        graph.addVertex(labels[i], static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 1, 1, true);
    graph.addEdge(0, 2, 1, 1, true);
    graph.addEdge(1, 3, 1, 1, true);
    graph.addEdge(1, 4, 1, 1, true);
    graph.addEdge(2, 3, 1, 1, true);
    graph.addEdge(3, 5, 1, 1, true);
    graph.addEdge(4, 5, 1, 1, true);
    return graph;
}

static bool flowIsFeasible(const Graph& graph, const IntList& flow, int source,
                           int sink, int value) {
    if (flow.size() != graph.edgeCount()) {
        return false;
    }
    IntList net;
    net.assign(graph.vertexCount(), 0);
    for (int e = 0; e < graph.edgeCount(); ++e) {
        if (flow[e] < 0 || flow[e] > graph.edge(e).capacity) {
            return false;
        }
        net[graph.edge(e).from] += flow[e];
        net[graph.edge(e).to] -= flow[e];
    }
    for (int v = 0; v < graph.vertexCount(); ++v) {
        int expected = v == source ? value : (v == sink ? -value : 0);
        if (net[v] != expected) {
            return false;
        }
    }
    return true;
}

static void testResidualAugmentation(TestKit& tests) {
    Graph graph = makeReverseResidualGraph();
    EdmondsKarpMachine machine;
    machine.init(graph, 0, 5);
    IntList first = machine.shortestAugmentingPath();
    tests.checkEqInt("Edmonds-Karp finds first shortest path length", 4, first.size());
    tests.checkEqInt("Edmonds-Karp first path tie-break begins at A", 1, first[1]);
    tests.checkEqInt("Edmonds-Karp first bottleneck", 1, machine.bottleneck(first));
    tests.check("Edmonds-Karp accepts first augmenting path", machine.augment(first));
    tests.checkEqInt("Edmonds-Karp first augmentation value", 1, machine.flowValue());
    tests.checkEqInt("Edmonds-Karp forward residual is exhausted", 0,
                     machine.residualForward(2));
    tests.checkEqInt("Edmonds-Karp reverse residual is available", 1,
                     machine.residualBackward(2));

    IntList second = machine.shortestAugmentingPath();
    tests.checkEqInt("Edmonds-Karp finds longer rerouting path", 6, second.size());
    tests.checkEqInt("Edmonds-Karp reroutes through reverse residual", 1, second[3]);
    tests.check("Edmonds-Karp reverse-edge path is valid",
                machine.isAugmentingPath(second));
    tests.check("Edmonds-Karp applies reverse residual edge", machine.augment(second));
    tests.checkEqInt("Reverse augmentation cancels prior edge flow", 0, machine.flow(2));
    tests.checkEqInt("Edmonds-Karp maximum flow value", 2, machine.flowValue());
    tests.checkEqInt("Edmonds-Karp counts augmentations", 2, machine.augmentationCount());
    tests.check("Edmonds-Karp has no remaining augmenting path", machine.finished());

    IntList finalFlow;
    for (int e = 0; e < graph.edgeCount(); ++e) {
        finalFlow.push(machine.flow(e));
    }
    tests.check("Final flow is feasible", flowIsFeasible(graph, finalFlow, 0, 5, 2));
    IntList sourceSide = machine.sourceSide();
    tests.checkEqInt("Minimum cut capacity equals maximum flow", machine.flowValue(),
                     machine.cutCapacity(sourceSide));
}

static void testWrapperAndInvalidPaths(TestKit& tests) {
    Graph graph = makeReverseResidualGraph();
    EdmondsKarpMachine machine;
    machine.init(graph, 0, 5);
    IntList invalid;
    invalid.push(0);
    invalid.push(2);
    invalid.push(4);
    invalid.push(5);
    tests.check("Edmonds-Karp rejects non-residual path", !machine.isAugmentingPath(invalid));
    tests.check("Edmonds-Karp rejects invalid path without changing flow",
                !machine.augment(invalid));
    tests.checkEqInt("Invalid path leaves flow zero", 0, machine.flowValue());

    FlowResult result = runEdmondsKarp(graph, 0, 5);
    tests.checkEqInt("Flow wrapper returns max-flow value", 2, result.value);
    tests.checkEqInt("Flow wrapper returns min-cut capacity", result.value, result.cutCapacity);
    tests.checkEqInt("Flow wrapper returns two augmentations", 2, result.augmentations);
    tests.check("Flow wrapper result satisfies capacity/conservation",
                flowIsFeasible(graph, result.flow, 0, 5, result.value));

    Graph noPath;
    noPath.addVertex("S", 0.0f, 0.0f);
    noPath.addVertex("T", 1.0f, 0.0f);
    FlowResult zero = runEdmondsKarp(noPath, 0, 1);
    tests.checkEqInt("No-path network has zero flow", 0, zero.value);
    tests.checkEqInt("No-path network cut is zero", 0, zero.cutCapacity);
}

static void testResidualTieBreak(TestKit& tests) {
    Graph graph;
    graph.addVertex("S", 0.0f, 0.0f);
    graph.addVertex("V", 1.0f, 0.0f);
    graph.addVertex("U", 2.0f, 0.0f);
    graph.addVertex("T", 3.0f, 0.0f);
    graph.addEdge(2, 1, 1, 1, true);
    graph.addEdge(1, 2, 1, 1, true);
    graph.addEdge(0, 2, 1, 1, true);
    graph.addEdge(1, 3, 1, 1, true);
    graph.addEdge(0, 1, 1, 1, true);
    graph.addEdge(2, 3, 1, 1, true);

    EdmondsKarpMachine machine;
    machine.init(graph, 0, 3);
    IntList firstPath;
    firstPath.push(0);
    firstPath.push(2);
    firstPath.push(1);
    firstPath.push(3);
    tests.check("Residual tie-break setup path augments", machine.augment(firstPath));

    IntList secondPath;
    secondPath.push(0);
    secondPath.push(1);
    secondPath.push(2);
    secondPath.push(3);
    tests.check("Residual tie-break path augments", machine.augment(secondPath));
    tests.checkEqInt("Residual tie-break prefers lower edge id before direction",
                     0, machine.flow(0));
    tests.checkEqInt("Residual tie-break leaves higher edge id unused",
                     0, machine.flow(1));
    tests.checkEqInt("Residual tie-break preserves maximum flow", 2, machine.flowValue());
}

int main(int argc, char** argv) {
    TestKit tests("flow", argc, argv);
    testResidualAugmentation(tests);
    testWrapperAndInvalidPaths(tests);
    testResidualTieBreak(tests);
    return tests.finish();
}
