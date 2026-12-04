#include "../src/core/algorithms.h"
#include "../src/core/levels/campaign_graphs.h"
#include "../src/core/validator.h"

#include <cstdio>

static void printGraph(const Graph& graph, const char* input) {
    std::printf("### INITIAL GRAPH + INPUT\n\n```text\n");
    std::printf("Input: %s\nVertices (%d):\n", input, graph.vertexCount());
    for (int v = 0; v < graph.vertexCount(); ++v) {
        std::printf("  %d: %s\n", v, graph.vertex(v).label.c_str());
    }
    std::printf("Edges (%d):\n", graph.edgeCount());
    for (int e = 0; e < graph.edgeCount(); ++e) {
        const Edge& edge = graph.edge(e);
        std::printf("  %d: %s %s %s, weight=%d, capacity=%d\n",
                    edge.id, graph.vertex(edge.from).label.c_str(),
                    edge.directed ? "->" : "--",
                    graph.vertex(edge.to).label.c_str(),
                    edge.weight, edge.capacity);
    }
    std::printf("```\n\n");
}

static void printMachineTrace(const TraceLog& trace) {
    int step = 0;
    for (int i = 0; i < trace.size(); i += 2) {
        std::printf("STEP %d: %s\n", step, trace.line(i).c_str());
        if (i + 1 < trace.size()) {
            std::printf("STATE %d: %s\n", step, trace.line(i + 1).c_str());
        }
        ++step;
    }
    if (trace.size() == 0) {
        std::printf("No state transitions were recorded.\n");
    }
    std::printf("\n");
}

static void printEventTrace(const TraceLog& trace) {
    for (int i = 0; i < trace.size(); ++i) {
        std::printf("STEP %d: %s\n", i, trace.line(i).c_str());
    }
    if (trace.size() == 0) {
        std::printf("No search events were recorded.\n");
    }
    std::printf("\n");
}

static void printVerification(const ValidationReport& report) {
    std::printf("### VERIFICATION\n\n```text\n%s\n```\n\n",
                report.toText().c_str());
}

static void printBfsAndDfs() {
    Graph graph;
    graph.addVertex("Vault", 80.0f, 290.0f);
    graph.addVertex("Bank", 230.0f, 160.0f);
    graph.addVertex("Market", 230.0f, 410.0f);
    graph.addVertex("Docks", 410.0f, 280.0f);
    graph.addVertex("Airfield", 560.0f, 280.0f);
    graph.addVertex("Island", 550.0f, 480.0f);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);

    TraceLog trace;
    BfsResult bfs = runBfs(graph, 0, &trace);
    std::printf("## BFS\n\n");
    printGraph(graph, "BFS from vertex 0");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\norder=%s\ndist=%s\n\n```\n",
                intListToString(bfs.order).c_str(),
                intListToString(bfs.dist).c_str());
    printVerification(validateTraversal(graph, 0, bfs.order, bfs.parent,
                                         bfs.parentEdge, true));

    trace.clear();
    DfsResult dfs = runDfs(graph, 0, &trace);
    IntList parentEdge;
    for (int v = 0; v < graph.vertexCount(); ++v) {
        parentEdge.push(dfs.parent[v] == NONE ? NONE :
                        graph.findEdge(dfs.parent[v], v));
    }
    std::printf("## DFS\n\n");
    printGraph(graph, "DFS from vertex 0");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\norder=%s\nparent=%s\n\n```\n",
                intListToString(dfs.order).c_str(),
                intListToString(dfs.parent).c_str());
    printVerification(validateTraversal(graph, 0, dfs.order, dfs.parent,
                                         parentEdge, false));
}

static void printComponentsAndCycle() {
    Graph graph;
    graph.addVertex("Vault", 80.0f, 290.0f);
    graph.addVertex("Bank", 210.0f, 160.0f);
    graph.addVertex("Market", 210.0f, 420.0f);
    graph.addVertex("Docks", 420.0f, 160.0f);
    graph.addVertex("Airfield", 550.0f, 300.0f);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 0);
    graph.addEdge(3, 4);

    TraceLog trace;
    ComponentsResult components = connectedComponents(graph, &trace);
    std::printf("## Connected components\n\n");
    printGraph(graph, "Undirected graph; classify every vertex");
    printEventTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\ncount=%d\nlabels=%s\n\n```\n",
                components.count, intListToString(components.comp).c_str());
    printVerification(validateComponents(graph, components.comp, components.count));

    trace.clear();
    CycleResult cycle = findCycleUndirected(graph, &trace);
    std::printf("## Undirected cycle detection\n\n");
    printGraph(graph, "Search for a cycle in every component");
    printEventTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nfound=%s\nvertices=%s\n\n```\n",
                cycle.found ? "true" : "false",
                intListToString(cycle.vertices).c_str());
    printVerification(validateCycle(graph, cycle.vertices));
}

static void printShortestPaths() {
    Graph graph = buildGraph21();
    TraceLog trace;
    DijkstraResult result = runDijkstra(graph, 0, &trace);
    std::printf("## Dijkstra\n\n");
    printGraph(graph, "source=Vault (vertex 0)");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nok=%s\ndist=%s\nparent=%s\n\n```\n",
                result.ok ? "true" : "false",
                intListToString(result.dist).c_str(),
                intListToString(result.parent).c_str());
    printVerification(validateShortestPaths(graph, 0, result.dist, result.parent));

    graph = buildGraph22(1);
    trace.clear();
    BellmanFordResult bellman = runBellmanFord(graph, 0, &trace);
    std::printf("## Bellman-Ford - no reachable negative cycle\n\n");
    printGraph(graph, "source=Vault (vertex 0); includes an unreachable negative cycle");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\ndist=%s\nnegativeCycle=%s\n\n```\n",
                intListToString(bellman.dist).c_str(),
                bellman.negativeCycle ? "true" : "false");
    printVerification(validateShortestPaths(graph, 0, bellman.dist, bellman.parent));

    graph = buildGraph22(2);
    trace.clear();
    bellman = runBellmanFord(graph, 0, &trace);
    std::printf("## Bellman-Ford - reachable negative cycle\n\n");
    printGraph(graph, "source=Vault (vertex 0); Docks->Bank rebate added");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nnegativeCycle=%s\ncycle=%s\n\n```\n",
                bellman.negativeCycle ? "true" : "false",
                intListToString(bellman.cycle).c_str());
    printVerification(validateNegativeCycle(graph, 0, bellman.cycle));
}

static void printMinimumSpanningTrees() {
    Graph graph = buildGraph31();
    TraceLog trace;
    MstResult result = runKruskal(graph, &trace);
    std::printf("## Kruskal\n\n");
    printGraph(graph, "Minimum spanning tree for all districts");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nedges=%s\nweight=%d\nspanning=%s\n\n```\n",
                intListToString(result.edges).c_str(), result.totalWeight,
                result.spanning ? "true" : "false");
    printVerification(validateMst(graph, result.edges, result.totalWeight));

    graph = buildGraph32();
    trace.clear();
    result = runPrim(graph, 0, &trace);
    std::printf("## Prim\n\n");
    printGraph(graph, "Start at Vault (vertex 0)");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nedges=%s\nweight=%d\nspanning=%s\n\n```\n",
                intListToString(result.edges).c_str(), result.totalWeight,
                result.spanning ? "true" : "false");
    printVerification(validateMst(graph, result.edges, result.totalWeight));
}

static Graph makeDag() {
    Graph graph;
    graph.addVertex("Plan", 80.0f, 290.0f);
    graph.addVertex("Scout", 220.0f, 160.0f);
    graph.addVertex("Crew", 220.0f, 420.0f);
    graph.addVertex("Escape", 440.0f, 290.0f);
    graph.addEdge(0, 1, 1, 0, true);
    graph.addEdge(0, 2, 1, 0, true);
    graph.addEdge(1, 3, 1, 0, true);
    graph.addEdge(2, 3, 1, 0, true);
    return graph;
}

static void printTopologicalSort() {
    Graph graph = makeDag();
    TraceLog trace;
    TopoResult result = runKahn(graph, &trace);
    std::printf("## Kahn topological sort - DAG\n\n");
    printGraph(graph, "Remove every zero-indegree vertex");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nok=%s\norder=%s\n\n```\n",
                result.ok ? "true" : "false", intListToString(result.order).c_str());
    printVerification(validateTopoOrder(graph, result.order));

    graph.addEdge(3, 0, 1, 0, true);
    trace.clear();
    result = runKahn(graph, &trace);
    std::printf("## Kahn topological sort - directed cycle\n\n");
    printGraph(graph, "DAG with an added Escape->Plan arc");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nok=%s\nremaining=%s\ncycle=%s\n\n```\n",
                result.ok ? "true" : "false",
                intListToString(result.remaining).c_str(),
                intListToString(result.cycle).c_str());
    printVerification(validateTopoImpossible(graph, result.cycle));
}

static void printBipartiteChecks() {
    Graph even;
    for (int v = 0; v < 4; ++v) {
        even.addVertex(fmt("Crew%d", v), static_cast<float>(v), 0.0f);
    }
    even.addEdge(0, 1);
    even.addEdge(1, 2);
    even.addEdge(2, 3);
    even.addEdge(3, 0);
    TraceLog trace;
    BipartiteResult result = checkBipartite(even, &trace);
    std::printf("## Bipartite check - even cycle\n\n");
    printGraph(even, "Two-colour the crew network");
    printEventTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nbipartite=%s\ncolours=%s\n\n```\n",
                result.bipartite ? "true" : "false",
                intListToString(result.colour).c_str());
    printVerification(validateBipartite(even, result.colour));

    Graph odd;
    for (int v = 0; v < 3; ++v) {
        odd.addVertex(fmt("Crew%d", v), static_cast<float>(v), 0.0f);
    }
    odd.addEdge(0, 1);
    odd.addEdge(1, 2);
    odd.addEdge(2, 0);
    trace.clear();
    result = checkBipartite(odd, &trace);
    std::printf("## Bipartite check - odd cycle\n\n");
    printGraph(odd, "Detect the conflict proving the crew graph is not bipartite");
    printEventTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nbipartite=%s\noddCycle=%s\n\n```\n",
                result.bipartite ? "true" : "false",
                intListToString(result.oddCycle).c_str());
    printVerification(validateOddCycle(odd, result.oddCycle));
}

static void printCuts() {
    Graph graph;
    graph.addVertex("Vault", 80.0f, 290.0f);
    graph.addVertex("Bank", 200.0f, 160.0f);
    graph.addVertex("Market", 220.0f, 420.0f);
    graph.addVertex("Docks", 390.0f, 290.0f);
    graph.addVertex("Airfield", 550.0f, 290.0f);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 0);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    TraceLog trace;
    CutResult cuts = findBridgesAndArticulation(graph, &trace);
    std::printf("## Bridges and articulation points\n\n");
    printGraph(graph, "Find streets and districts whose removal disconnects the network");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nbridges=%s\narticulation=%s\n\n```\n",
                intListToString(cuts.bridges).c_str(),
                intListToString(cuts.articulation).c_str());
    printVerification(validateBridgesArticulation(graph, cuts.bridges,
                                                   cuts.articulation));
}

static void printMaximumFlow() {
    Graph graph;
    for (int v = 0; v < 4; ++v) {
        graph.addVertex(fmt("Gate%d", v), static_cast<float>(v), 0.0f);
    }
    graph.addEdge(0, 1, 1, 3, true);
    graph.addEdge(0, 2, 1, 2, true);
    graph.addEdge(1, 2, 1, 1, true);
    graph.addEdge(1, 3, 1, 2, true);
    graph.addEdge(2, 3, 1, 3, true);
    TraceLog trace;
    FlowResult flow = runEdmondsKarp(graph, 0, 3, &trace);
    std::printf("## Edmonds-Karp maximum flow\n\n");
    printGraph(graph, "source=Gate0, sink=Gate3");
    printMachineTrace(trace);
    std::printf("### FINAL OUTPUT\n\n```text\nvalue=%d\nflow=%s\nsourceSide=%s\ncutCapacity=%d\n\n```\n",
                flow.value, intListToString(flow.flow).c_str(),
                intListToString(flow.sourceSide).c_str(), flow.cutCapacity);
    printVerification(validateFlow(graph, 0, 3, flow.flow, flow.value,
                                   flow.sourceSide));
}

int main() {
    std::printf("# Vault Heist - Execution Evidence\n\n");
    std::printf("All traces below are produced by executing the C++17 algorithm "
                "wrappers. Machine-based algorithms emit an action and state "
                "snapshot for each transition. Batch helpers emit their actual "
                "search events; their API does not expose per-event snapshots, "
                "so the full result is shown at completion.\n\n");
    printBfsAndDfs();
    printComponentsAndCycle();
    printShortestPaths();
    printMinimumSpanningTrees();
    printTopologicalSort();
    printBipartiteChecks();
    printCuts();
    printMaximumFlow();
    return 0;
}
