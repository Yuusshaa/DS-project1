#include "testkit.h"

#include "../src/core/algorithms.h"

static Graph makeWeightedGraph() {
    Graph graph;
    for (int i = 0; i < 5; ++i) {
        graph.addVertex(fmt("V%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 1);
    graph.addEdge(0, 2, 2);
    graph.addEdge(1, 2, 3);
    graph.addEdge(1, 3, 4);
    graph.addEdge(2, 3, 5);
    graph.addEdge(2, 4, 6);
    graph.addEdge(3, 4, 7);
    return graph;
}

static Graph makeEqualWeightGraph() {
    Graph graph;
    for (int i = 0; i < 3; ++i) {
        graph.addVertex(fmt("E%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 2, 1);
    graph.addEdge(0, 1, 1);
    graph.addEdge(1, 2, 1);
    return graph;
}

static Graph makeForestGraph() {
    Graph graph;
    for (int i = 0; i < 4; ++i) {
        graph.addVertex(fmt("F%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 2);
    graph.addEdge(2, 3, 1);
    graph.addEdge(3, 3, -5);
    return graph;
}

static int selectedWeight(const Graph& graph, const IntList& edgeIds) {
    int total = 0;
    for (int i = 0; i < edgeIds.size(); ++i) {
        total += graph.edge(edgeIds[i]).weight;
    }
    return total;
}

static void testKruskal(TestKit& tests) {
    Graph graph = makeWeightedGraph();
    KruskalMachine machine;
    machine.init(graph);
    tests.checkEqInt("Kruskal edge count", 7, machine.sortedEdges().size());
    tests.checkEqInt("Kruskal sorts lightest first", 0, machine.sortedEdges()[0]);
    tests.checkEqInt("Kruskal tie-breaks by edge id", 1, machine.sortedEdges()[1]);
    tests.checkEqInt("Kruskal starts with one component per vertex", 5,
                     machine.componentCount());
    tests.check("Kruskal picks current minimum", machine.isValidPick(0));
    tests.check("Kruskal rejects a heavier pick", !machine.isValidPick(2));
    std::string before = machine.stateString();
    tests.check("Kruskal rejects a heavy edge processing attempt",
                !machine.process(2, true));
    tests.checkEqStr("Kruskal invalid pick leaves state unchanged",
                     before, machine.stateString());

    while (machine.autoStep()) {
    }
    tests.check("Kruskal finishes", machine.finished());
    tests.check("Kruskal returns a spanning tree", machine.isSpanningTree());
    tests.checkEqInt("Kruskal tree edge count", 4, machine.acceptedEdges().size());
    tests.checkEqInt("Kruskal total weight", 13, machine.totalWeight());
    tests.checkEqInt("Kruskal edge weights sum to reported total", machine.totalWeight(),
                     selectedWeight(graph, machine.acceptedEdges()));
    tests.checkEqInt("Kruskal accepted edges connect all components", 1,
                     machine.componentCount());
    tests.checkEqInt("Kruskal correctly rejects cycle edge", 2, machine.edgeStatus(2));
    tests.checkEqInt("Kruskal union-find joins accepted endpoints",
                     machine.findRoot(0), machine.findRoot(4));

    MstResult result = runKruskal(graph);
    tests.check("Kruskal wrapper reports spanning tree", result.spanning);
    tests.checkEqInt("Kruskal wrapper total", 13, result.totalWeight);
}

static void testPrim(TestKit& tests) {
    Graph graph = makeWeightedGraph();
    PrimMachine machine;
    machine.init(graph, 0);
    tests.check("Prim starts with selected vertex in tree", machine.inTree(0));
    tests.check("Prim marks incident edge as crossing", machine.isCrossing(0));
    tests.check("Prim recognizes cheapest crossing edge", machine.isValidPick(0));
    tests.check("Prim rejects a non-minimum crossing edge", !machine.isValidPick(1));
    tests.check("Prim rejects invalid edge addition", !machine.addEdge(1));
    tests.checkEqInt("Prim invalid choice preserves empty tree", 0, machine.treeEdges().size());
    tests.check("Prim adds the lightest crossing edge", machine.addEdge(0));
    tests.check("Prim grows to vertex one", machine.inTree(1));

    while (machine.autoStep()) {
    }
    tests.check("Prim spans connected graph", machine.spansAll());
    tests.check("Prim finishes connected graph", machine.finished());
    tests.checkEqInt("Prim tree edge count", 4, machine.treeEdges().size());
    tests.checkEqInt("Prim total weight", 13, machine.totalWeight());
    tests.checkEqInt("Prim edge weights sum to reported total", machine.totalWeight(),
                     selectedWeight(graph, machine.treeEdges()));

    MstResult result = runPrim(graph, 0);
    tests.check("Prim wrapper reports spanning tree", result.spanning);
    tests.checkEqInt("Prim wrapper reports component count", 1, result.components);
    tests.checkEqInt("Kruskal and Prim weights agree", runKruskal(graph).totalWeight,
                     result.totalWeight);
}

static void testTiesAndForest(TestKit& tests) {
    Graph equalWeights = makeEqualWeightGraph();
    MstResult kruskal = runKruskal(equalWeights);
    MstResult prim = runPrim(equalWeights, 0);
    tests.checkEqInt("Equal-weight Kruskal still creates tree", 2, kruskal.edges.size());
    tests.checkEqInt("Equal-weight Prim still creates tree", 2, prim.edges.size());
    tests.checkEqInt("Equal-weight MST totals agree", kruskal.totalWeight, prim.totalWeight);

    Graph forest = makeForestGraph();
    MstResult forestKruskal = runKruskal(forest);
    tests.check("Disconnected Kruskal reports no spanning tree", !forestKruskal.spanning);
    tests.checkEqInt("Disconnected Kruskal returns a forest", 2, forestKruskal.edges.size());
    tests.checkEqInt("Disconnected Kruskal component count", 2, forestKruskal.components);
    tests.checkEqInt("Disconnected Kruskal ignores self-loop", 3,
                     forestKruskal.totalWeight);

    MstResult forestPrim = runPrim(forest, 0);
    tests.check("Disconnected Prim reports not spanning", !forestPrim.spanning);
    tests.checkEqInt("Prim returns only start component tree", 1, forestPrim.edges.size());
    tests.checkEqInt("Prim start component weight", 2, forestPrim.totalWeight);
    tests.checkEqInt("Prim reports graph component count", 2, forestPrim.components);
}

int main(int argc, char** argv) {
    TestKit tests("mst", argc, argv);
    testKruskal(tests);
    testPrim(tests);
    testTiesAndForest(tests);
    return tests.finish();
}
