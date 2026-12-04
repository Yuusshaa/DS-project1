#include "testkit.h"

#include "../src/core/algorithms.h"
#include "../src/core/validator.h"

static Graph makeTraversalGraph() {
    Graph graph;
    for (int i = 0; i < 5; ++i) {
        graph.addVertex(fmt("T%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    return graph;
}

static Graph makeShortestPathGraph() {
    Graph graph;
    for (int i = 0; i < 4; ++i) {
        graph.addVertex(fmt("S%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 2, 0, true);
    graph.addEdge(0, 2, 5, 0, true);
    graph.addEdge(1, 2, 1, 0, true);
    graph.addEdge(2, 3, 3, 0, true);
    return graph;
}

static Graph makeMstGraph() {
    Graph graph;
    for (int i = 0; i < 4; ++i) {
        graph.addVertex(fmt("M%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 1);
    graph.addEdge(1, 2, 2);
    graph.addEdge(2, 3, 3);
    graph.addEdge(0, 3, 8);
    graph.addEdge(0, 2, 4);
    return graph;
}

static Graph makeFlowGraph() {
    Graph graph;
    for (int i = 0; i < 4; ++i) {
        graph.addVertex(fmt("F%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1, 1, 3, true);
    graph.addEdge(0, 2, 1, 2, true);
    graph.addEdge(1, 2, 1, 1, true);
    graph.addEdge(1, 3, 1, 2, true);
    graph.addEdge(2, 3, 1, 3, true);
    return graph;
}

static bool allPass(const ValidationReport& report) {
    return report.total() > 0 && report.allPassed();
}

static void testTraversalAndComponents(TestKit& tests) {
    Graph graph = makeTraversalGraph();
    BfsResult bfs = runBfs(graph, 0);
    ValidationReport bfsReport = validateTraversal(
        graph, 0, bfs.order, bfs.parent, bfs.parentEdge, true);
    tests.check("Validator accepts correct BFS result", allPass(bfsReport));
    IntList badParent = bfs.parent;
    badParent[3] = 4;
    tests.check("Validator rejects mutated BFS parent",
                !validateTraversal(graph, 0, bfs.order, badParent, bfs.parentEdge, true).allPassed());
    IntList badBfsOrder = bfs.order;
    badBfsOrder[1] = badBfsOrder[0];
    tests.check("Validator rejects duplicate BFS order entry",
                !validateTraversal(graph, 0, badBfsOrder, bfs.parent,
                                   bfs.parentEdge, true).allPassed());

    DfsResult dfs = runDfs(graph, 0);
    IntList dfsParentEdge;
    for (int v = 0; v < graph.vertexCount(); ++v) {
        dfsParentEdge.push(dfs.parent[v] == NONE ? NONE :
                           graph.findEdge(dfs.parent[v], v));
    }
    tests.check("Validator accepts correct DFS result",
                allPass(validateTraversal(graph, 0, dfs.order, dfs.parent,
                                          dfsParentEdge, false)));
    IntList badDfsParentEdge = dfsParentEdge;
    badDfsParentEdge[3] = NONE;
    tests.check("Validator rejects a DFS parent without its tree edge",
                !validateTraversal(graph, 0, dfs.order, dfs.parent,
                                   badDfsParentEdge, false).allPassed());
    BfsResult componentsInput = runBfs(graph, 0);
    tests.check("Validator rejects wrong component partition",
                !validateComponents(graph, IntList(), 0).allPassed());
    ComponentsResult components = connectedComponents(graph);
    tests.check("Validator accepts connected component labels",
                allPass(validateComponents(graph, components.comp, components.count)));
    IntList wrongComponents = components.comp;
    wrongComponents[0] = 1;
    tests.check("Validator rejects corrupted component labels",
                !validateComponents(graph, wrongComponents, components.count).allPassed());
    tests.checkEqInt("Traversal helper output is reachable", 4, componentsInput.order.size());

    Graph cycleGraph;
    cycleGraph.addVertex("A", 0.0f, 0.0f);
    cycleGraph.addVertex("B", 1.0f, 0.0f);
    cycleGraph.addVertex("C", 0.0f, 1.0f);
    cycleGraph.addEdge(0, 1);
    cycleGraph.addEdge(1, 2);
    cycleGraph.addEdge(2, 0);
    CycleResult cycle = findCycleUndirected(cycleGraph);
    tests.check("Validator accepts valid undirected cycle",
                allPass(validateCycle(cycleGraph, cycle.vertices)));
    IntList malformedCycle;
    malformedCycle.push(0);
    malformedCycle.push(1);
    malformedCycle.push(0);
    tests.check("Validator rejects one edge traversed twice",
                !validateCycle(cycleGraph, malformedCycle).allPassed());
    IntList invalidVertexCycle;
    invalidVertexCycle.push(0);
    invalidVertexCycle.push(3);
    invalidVertexCycle.push(0);
    tests.check("Validator rejects cycle with out-of-range vertex",
                !validateCycle(cycleGraph, invalidVertexCycle).allPassed());
}

static void testPathsAndMst(TestKit& tests) {
    Graph paths = makeShortestPathGraph();
    DijkstraResult shortest = runDijkstra(paths, 0);
    tests.check("Validator accepts shortest-path result",
                allPass(validateShortestPaths(paths, 0, shortest.dist, shortest.parent)));
    IntList wrongDist = shortest.dist;
    wrongDist[3] = 5;
    tests.check("Validator rejects incorrect shortest distance",
                !validateShortestPaths(paths, 0, wrongDist, shortest.parent).allPassed());
    IntList route;
    route.push(0);
    route.push(1);
    route.push(2);
    route.push(3);
    tests.check("Validator accepts route and edge-weight sum",
                allPass(validateRoute(paths, route, 6)));
    tests.check("Validator rejects incorrect route cost",
                !validateRoute(paths, route, 5).allPassed());

    Graph negative;
    for (int i = 0; i < 4; ++i) {
        negative.addVertex(fmt("N%d", i), static_cast<float>(i), 0.0f);
    }
    negative.addEdge(0, 1, 1, 0, true);
    negative.addEdge(1, 2, -3, 0, true);
    negative.addEdge(2, 1, 1, 0, true);
    BellmanFordResult bellman = runBellmanFord(negative, 0);
    tests.check("Validator accepts reachable negative-cycle certificate",
                allPass(validateNegativeCycle(negative, 0, bellman.cycle)));
    tests.check("Validator rejects unreachable negative-cycle source",
                !validateNegativeCycle(negative, 3, bellman.cycle).allPassed());

    Graph mstGraph = makeMstGraph();
    MstResult mst = runKruskal(mstGraph);
    tests.check("Validator accepts minimum spanning tree",
                allPass(validateMst(mstGraph, mst.edges, mst.totalWeight)));
    IntList missingEdge = mst.edges;
    missingEdge.pop();
    tests.check("Validator rejects MST with missing edge",
                !validateMst(mstGraph, missingEdge, mst.totalWeight).allPassed());
    tests.check("Validator rejects incorrect MST weight",
                !validateMst(mstGraph, mst.edges, mst.totalWeight + 1).allPassed());
    tests.check("Validator compares Kruskal and Prim",
                allPass(compareKruskalPrim(mstGraph)));
}

static void testOrderCutsAndFlow(TestKit& tests) {
    Graph dag;
    for (int i = 0; i < 4; ++i) {
        dag.addVertex(fmt("D%d", i), static_cast<float>(i), 0.0f);
    }
    dag.addEdge(0, 1, 1, 0, true);
    dag.addEdge(0, 2, 1, 0, true);
    dag.addEdge(1, 3, 1, 0, true);
    dag.addEdge(2, 3, 1, 0, true);
    TopoResult topo = runKahn(dag);
    tests.check("Validator accepts topological order",
                allPass(validateTopoOrder(dag, topo.order)));
    IntList wrongOrder = topo.order;
    int temp = wrongOrder[0];
    wrongOrder[0] = wrongOrder[1];
    wrongOrder[1] = temp;
    tests.check("Validator rejects violated edge order",
                !validateTopoOrder(dag, wrongOrder).allPassed());
    IntList incompleteOrder = topo.order;
    incompleteOrder.pop();
    tests.check("Validator rejects incomplete topological order",
                !validateTopoOrder(dag, incompleteOrder).allPassed());

    Graph cyclic;
    cyclic.addVertex("A", 0.0f, 0.0f);
    cyclic.addVertex("B", 1.0f, 0.0f);
    cyclic.addEdge(0, 1, 1, 0, true);
    cyclic.addEdge(1, 0, 1, 0, true);
    TopoResult impossible = runKahn(cyclic);
    tests.check("Validator accepts directed-cycle impossibility proof",
                allPass(validateTopoImpossible(cyclic, impossible.cycle)));

    Graph bipartite;
    for (int i = 0; i < 4; ++i) {
        bipartite.addVertex(fmt("B%d", i), static_cast<float>(i), 0.0f);
    }
    bipartite.addEdge(0, 1);
    bipartite.addEdge(1, 2);
    bipartite.addEdge(2, 3);
    bipartite.addEdge(3, 0);
    BipartiteResult colouring = checkBipartite(bipartite);
    tests.check("Validator accepts bipartite colouring",
                allPass(validateBipartite(bipartite, colouring.colour)));
    IntList badColour = colouring.colour;
    badColour[1] = badColour[0];
    tests.check("Validator rejects same-colour adjacent vertices",
                !validateBipartite(bipartite, badColour).allPassed());

    Graph odd;
    odd.addVertex("O0", 0.0f, 0.0f);
    odd.addVertex("O1", 1.0f, 0.0f);
    odd.addVertex("O2", 0.0f, 1.0f);
    odd.addEdge(0, 1);
    odd.addEdge(1, 2);
    odd.addEdge(2, 0);
    BipartiteResult oddResult = checkBipartite(odd);
    tests.check("Validator accepts odd-cycle certificate",
                allPass(validateOddCycle(odd, oddResult.oddCycle)));

    Graph cutGraph;
    cutGraph.addVertex("A", 0.0f, 0.0f);
    cutGraph.addVertex("B", 1.0f, 0.0f);
    cutGraph.addVertex("C", 2.0f, 0.0f);
    cutGraph.addEdge(0, 1);
    cutGraph.addEdge(1, 2);
    CutResult cuts = findBridgesAndArticulation(cutGraph);
    tests.check("Validator accepts bridge and articulation sets",
                allPass(validateBridgesArticulation(cutGraph, cuts.bridges,
                                                    cuts.articulation)));
    IntList badBridges = cuts.bridges;
    badBridges.pop();
    tests.check("Validator rejects incomplete bridge set",
                !validateBridgesArticulation(cutGraph, badBridges,
                                             cuts.articulation).allPassed());

    Graph flowGraph = makeFlowGraph();
    FlowResult flow = runEdmondsKarp(flowGraph, 0, 3);
    tests.checkEqInt("Flow test fixture max-flow", 5, flow.value);
    tests.check("Validator accepts feasible maximum flow and min cut",
                allPass(validateFlow(flowGraph, 0, 3, flow.flow,
                                     flow.value, flow.sourceSide)));
    IntList badFlow = flow.flow;
    badFlow[0] = flowGraph.edge(0).capacity + 1;
    tests.check("Validator rejects capacity-violating flow",
                !validateFlow(flowGraph, 0, 3, badFlow,
                              flow.value, flow.sourceSide).allPassed());
    IntList badConservation = flow.flow;
    badConservation[2] = 0;
    tests.check("Validator rejects flow violating conservation",
                !validateFlow(flowGraph, 0, 3, badConservation,
                              flow.value, flow.sourceSide).allPassed());
    IntList badSourceSide = flow.sourceSide;
    for (int v = 0; v < badSourceSide.size(); ++v) {
        badSourceSide[v] = 1;
    }
    tests.check("Validator rejects incorrect min-cut partition",
                !validateFlow(flowGraph, 0, 3, flow.flow,
                              flow.value, badSourceSide).allPassed());
}

static void testReport(TestKit& tests) {
    ValidationReport first;
    first.add("first", true, "ok");
    ValidationReport second;
    second.add("second", false, "bad");
    first.merge(second);
    tests.checkEqInt("ValidationReport total", 2, first.total());
    tests.checkEqInt("ValidationReport passed count", 1, first.passedCount());
    tests.check("ValidationReport reports failure", !first.allPassed());
    tests.check("ValidationReport text includes both statuses",
                first.toText().find("[PASS] first") != std::string::npos &&
                first.toText().find("[FAIL] second") != std::string::npos);
}

int main(int argc, char** argv) {
    TestKit tests("validator", argc, argv);
    testTraversalAndComponents(tests);
    testPathsAndMst(tests);
    testOrderCutsAndFlow(tests);
    testReport(tests);
    return tests.finish();
}
