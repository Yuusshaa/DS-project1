#include "testkit.h"

#include "../src/core/algorithms.h"

static Graph makeConnectedGraph() {
    Graph graph;
    for (int i = 0; i < 5; ++i) {
        graph.addVertex(fmt("V%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    return graph;
}

static Graph makeDisconnectedGraph() {
    Graph graph;
    for (int i = 0; i < 5; ++i) {
        graph.addVertex(fmt("V%d", i), static_cast<float>(i), 0.0f);
    }
    graph.addEdge(0, 1);
    graph.addEdge(2, 3);
    return graph;
}

static bool cycleEdgesMatch(const Graph& graph, const CycleResult& cycle) {
    if (!cycle.found || cycle.edges.size() + 1 != cycle.vertices.size() ||
        cycle.vertices.size() < 2 || cycle.vertices[0] != cycle.vertices.back()) {
        return false;
    }
    for (int i = 0; i < cycle.edges.size(); ++i) {
        int edgeId = cycle.edges[i];
        int from = cycle.vertices[i];
        int to = cycle.vertices[i + 1];
        const Edge& edge = graph.edge(edgeId);
        if (!((edge.from == from && edge.to == to) ||
              (edge.from == to && edge.to == from))) {
            return false;
        }
    }
    return true;
}

static void testBfs(TestKit& tests) {
    Graph graph = makeConnectedGraph();
    BfsMachine machine;
    machine.init(graph, 0);
    tests.checkEqInt("BFS starts at source", 0, machine.queueFront());
    tests.check("BFS source is discovered", machine.discovered(0));
    tests.checkEqInt("BFS source distance", 0, machine.dist(0));
    std::string before = machine.stateString();
    tests.check("BFS rejects non-front choice", !machine.dequeueAndExpand(1));
    tests.checkEqStr("BFS invalid choice leaves state unchanged", before, machine.stateString());

    tests.check("BFS expands front", machine.dequeueAndExpand(0));
    tests.checkEqInt("BFS queue front after expansion", 1, machine.queueFront());
    tests.checkEqInt("BFS discovers two sorted neighbours", 2, machine.lastDiscovered().size());
    tests.checkEqInt("BFS neighbour order first", 1, machine.lastDiscovered()[0]);
    tests.checkEqInt("BFS neighbour order second", 2, machine.lastDiscovered()[1]);
    while (machine.autoStep()) {
    }
    tests.check("BFS finishes after queue drains", machine.finished());
    tests.checkEqInt("BFS visit order length", 5, machine.order().size());
    tests.checkEqInt("BFS deterministic order", 0, machine.order()[0]);
    tests.checkEqInt("BFS deterministic order", 1, machine.order()[1]);
    tests.checkEqInt("BFS deterministic order", 2, machine.order()[2]);
    tests.checkEqInt("BFS deterministic order", 3, machine.order()[3]);
    tests.checkEqInt("BFS deterministic order", 4, machine.order()[4]);
    tests.checkEqInt("BFS shortest hop distance", 2, machine.dist(3));
    tests.checkEqInt("BFS parent follows first adjacency", 1, machine.parent(3));
    tests.checkEqInt("BFS parent edge exists", 2, machine.parentEdge(3));

    Graph disconnected = makeDisconnectedGraph();
    BfsResult result = runBfs(disconnected, 0);
    tests.checkEqInt("BFS disconnected reachable count", 2, result.order.size());
    tests.checkEqInt("BFS unreachable distance", INF_DIST, result.dist[2]);
    tests.checkEqInt("BFS unreachable parent", NONE, result.parent[2]);

    Graph singleton;
    singleton.addVertex("Only", 0.0f, 0.0f);
    BfsResult one = runBfs(singleton, 0);
    tests.checkEqInt("BFS singleton order", 1, one.order.size());
    tests.checkEqInt("BFS singleton distance", 0, one.dist[0]);
}

static void testDfs(TestKit& tests) {
    Graph graph = makeConnectedGraph();
    DfsMachine machine;
    machine.init(graph, 0);
    tests.checkEqInt("DFS stack starts at source", 0, machine.top());
    tests.check("DFS allows adjacent unvisited vertex", machine.canEnter(1));
    tests.check("DFS rejects non-neighbour", !machine.canEnter(4));
    tests.check("DFS rejects non-neighbour entry", !machine.enter(4));
    tests.checkEqInt("DFS failed entry leaves stack unchanged", 1, machine.stack().size());

    while (machine.autoStep()) {
    }
    tests.check("DFS finishes after backtracking", machine.finished());
    tests.checkEqInt("DFS discovery order length", 5, machine.order().size());
    tests.checkEqInt("DFS deterministic root", 0, machine.order()[0]);
    tests.checkEqInt("DFS chooses smallest neighbour", 1, machine.order()[1]);
    tests.checkEqInt("DFS depth-first child", 3, machine.order()[2]);
    tests.checkEqInt("DFS reaches a vertex through the next frontier", 2, machine.order()[3]);
    tests.checkEqInt("DFS continues after backtracking", 4, machine.order()[4]);
    tests.checkEqInt("DFS parent link", 1, machine.parent(3));
    tests.check("DFS root has finish time", machine.fin(0) > machine.disc(0));
    tests.checkEqInt("DFS visits all source-reachable vertices", 5, machine.order().size());

    Graph disconnected = makeDisconnectedGraph();
    DfsResult result = runDfs(disconnected, 0);
    tests.checkEqInt("DFS does not cross components", 2, result.order.size());
    tests.checkEqInt("DFS unreachable discovery time", NONE, result.disc[3]);

    Graph singleton;
    singleton.addVertex("Only", 0.0f, 0.0f);
    DfsResult one = runDfs(singleton, 0);
    tests.checkEqInt("DFS singleton order", 1, one.order.size());
    tests.check("DFS singleton is discovered and finished",
                one.disc[0] != NONE && one.fin[0] > one.disc[0]);
}

static void testComponentsAndCycles(TestKit& tests) {
    Graph disconnected = makeDisconnectedGraph();
    ComponentsResult components = connectedComponents(disconnected);
    tests.checkEqInt("Components counts isolated vertex", 3, components.count);
    tests.checkEqInt("Components labels first component", 0, components.comp[0]);
    tests.checkEqInt("Components labels first component member", 0, components.comp[1]);
    tests.checkEqInt("Components labels second component", 1, components.comp[2]);
    tests.checkEqInt("Components labels second component member", 1, components.comp[3]);
    tests.checkEqInt("Components labels singleton", 2, components.comp[4]);

    Graph tree;
    for (int i = 0; i < 4; ++i) {
        tree.addVertex(fmt("T%d", i), static_cast<float>(i), 0.0f);
    }
    tree.addEdge(0, 1);
    tree.addEdge(1, 2);
    tree.addEdge(1, 3);
    CycleResult noCycle = findCycleUndirected(tree);
    tests.check("Tree has no cycle", !noCycle.found);
    tests.checkEqInt("No-cycle result has no edges", 0, noCycle.edges.size());

    Graph triangle;
    for (int i = 0; i < 3; ++i) {
        triangle.addVertex(fmt("C%d", i), static_cast<float>(i), 0.0f);
    }
    triangle.addEdge(0, 1);
    triangle.addEdge(1, 2);
    triangle.addEdge(2, 0);
    CycleResult cycle = findCycleUndirected(triangle);
    tests.check("Triangle cycle found", cycle.found);
    tests.check("Triangle certificate is a closed simple cycle",
                cycleEdgesMatch(triangle, cycle));
    tests.checkEqInt("Triangle contains three distinct cycle edges", 3, cycle.edges.size());

    Graph parallel;
    parallel.addVertex("A", 0.0f, 0.0f);
    parallel.addVertex("B", 1.0f, 0.0f);
    parallel.addEdge(0, 1);
    parallel.addEdge(0, 1);
    CycleResult parallelCycle = findCycleUndirected(parallel);
    tests.check("Parallel edges form an undirected length-two cycle", parallelCycle.found);
    tests.check("Parallel-edge certificate matches both edges",
                cycleEdgesMatch(parallel, parallelCycle));

    Graph selfLoop;
    selfLoop.addVertex("Loop", 0.0f, 0.0f);
    selfLoop.addEdge(0, 0);
    CycleResult loopCycle = findCycleUndirected(selfLoop);
    tests.check("Undirected self-loop is a cycle", loopCycle.found);
    tests.check("Self-loop certificate matches edge", cycleEdgesMatch(selfLoop, loopCycle));
}

int main(int argc, char** argv) {
    TestKit tests("traversal", argc, argv);
    testBfs(tests);
    testDfs(tests);
    testComponentsAndCycles(tests);
    return tests.finish();
}
