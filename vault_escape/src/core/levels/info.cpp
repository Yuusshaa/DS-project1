#include "../levelinfo.h"

namespace {

LevelInfo makeInfo(int index, int act, int number, const char* id,
                   const char* title, const char* actTitle,
                   const char* algorithm, const char* concepts,
                   const char* mission, const char* objective,
                   const char* complexity, const char* explanation,
                   bool isRoute) {
    LevelInfo info = {index, act, number, id, title, actTitle, algorithm,
                      concepts, mission, objective, complexity, explanation,
                      isRoute};
    return info;
}

}

LevelInfo makeInfo11() {
    return makeInfo(0, 1, 1, "1.1", "Map the City", "Act 1 - Recon",
        "Graph representations", "Adjacency lists, matrices, edge lists",
        "The crew is mapping the city before the alarm is raised. Inspect the streets and compare how each graph representation records them.",
        "Answer seven questions about the city map and its representations.",
        "O(V + E)",
        "Adjacency lists store only existing neighbours and use O(V + E) space.\n"
        "Matrices use O(V^2) space and give constant-time edge lookup.\n"
        "Edge lists store each street once and are convenient for scanning all edges.",
        false);
}

LevelInfo makeInfo12() {
    return makeInfo(1, 1, 2, "1.2", "Scout the Districts", "Act 1 - Recon",
        "BFS, DFS, components, cycles", "Queue traversal, stack traversal, connectivity",
        "Scouts must map the connected districts and report a safe loop. Traverse the map from the assigned starting points, identify its components, and locate a street on a cycle.",
        "Complete BFS and DFS, count the components, and identify a cyclic street.",
        "O(V + E)",
        "BFS expands vertices in queue order and discovers shortest unweighted layers.\n"
        "DFS follows one branch until it must backtrack.\n"
        "A connected component is a maximal reachable set, and non-bridge edges lie on cycles.",
        false);
}

LevelInfo makeInfo21() {
    return makeInfo(2, 2, 1, "2.1", "Fastest Escape", "Act 2 - Escape Routes",
        "Dijkstra (binary heap)", "Shortest paths, greedy choice, relaxation",
        "The alarm has sealed the main roads, but several routes still lead to Air. Settle districts by tentative distance, then walk a cheapest route from Vault.",
        "Reach Air from Vault with total travel cost 15.",
        "O((V + E) log V)",
        "Dijkstra settles the unsettled vertex with the least tentative distance.\n"
        "Each outgoing street may improve a neighbour's distance.\n"
        "Predecessor links reconstruct the shortest route to Air.",
        true);
}

LevelInfo makeInfo22() {
    return makeInfo(3, 2, 2, "2.2", "Toll Trap", "Act 2 - Escape Routes",
        "Bellman-Ford", "Edge relaxation, negative weights, negative cycles",
        "One-way streets include rebates that make travel costs negative. Relax reachable arcs, then inspect a detection pass without treating an unreachable pocket as a threat.",
        "Verify round-one distances and identify the reachable negative cycle in round two.",
        "O(VE)",
        "Bellman-Ford scans arcs repeatedly and can handle negative weights.\n"
        "A pass with no changes allows an early stop.\n"
        "A further relaxation after V-1 passes proves a reachable negative cycle.",
        false);
}

LevelInfo makeInfo31() {
    return makeInfo(4, 3, 1, "3.1", "Build the Tunnel", "Act 3 - Infrastructure",
        "Kruskal + Union-Find", "Minimum spanning trees, greedy choice, disjoint sets",
        "The crew needs a low-cost tunnel network linking every district. Process streets by weight and avoid choices that close a cycle.",
        "Connect all districts with a minimum-cost tunnel network of total weight 42.",
        "O(E log E)",
        "Kruskal sorts edges by nondecreasing weight.\n"
        "Union-Find detects whether an edge joins two separate components.\n"
        "Accepting exactly the connecting edges produces a minimum spanning tree.",
        false);
}

LevelInfo makeInfo32() {
    return makeInfo(5, 3, 2, "3.2", "Power the District", "Act 3 - Infrastructure",
        "Prim (binary heap)", "Minimum spanning trees, cut property, frontier",
        "A single power station must connect every district to the grid. Grow the network from Vault by selecting a cheapest street crossing its boundary.",
        "Connect every district with total cable cost 37.",
        "O(E log V)",
        "Prim grows one tree from its start vertex.\n"
        "At each step it adds a minimum-weight edge crossing the tree boundary.\n"
        "A lazy heap stores candidate edges while stale entries are discarded.",
        false);
}

LevelInfo makeInfo41() {
    return makeInfo(6, 4, 1, "4.1", "Schedule the Heist", "Act 4 - Planning",
        "Kahn's topological sort", "Directed acyclic graphs, in-degrees, dependency order",
        "Every operation depends on earlier preparation. Remove tasks with no remaining prerequisites, then determine whether the revised plan contains a cycle.",
        "Complete the DAG schedule and report the blocked cycle in round two.",
        "O(V + E)",
        "Kahn's algorithm starts with all zero-in-degree vertices.\n"
        "Removing one task decreases the in-degree of its outgoing neighbours.\n"
        "If vertices remain but none are ready, the graph contains a directed cycle.",
        false);
}

LevelInfo makeInfo42() {
    return makeInfo(7, 4, 2, "4.2", "Crew Assignment", "Act 4 - Planning",
        "Bipartite BFS", "Two-colouring, conflict edges, odd cycles",
        "Assign the crew to two teams so every connected pair has different colours. A new constraint in the second round may make such an assignment impossible.",
        "Colour the first-round graph and identify the odd-cycle conflict in round two.",
        "O(V + E)",
        "BFS assigns alternating colours along every component.\n"
        "An edge joining equal colours is a conflict.\n"
        "The two parent chains and the conflict edge form an odd-cycle certificate.",
        false);
}

LevelInfo makeInfo51() {
    return makeInfo(8, 5, 1, "5.1", "Find the Weak Point", "Act 5 - Final Escape",
        "Low-link analysis", "Bridges, articulation points, DFS discovery and low values",
        "The escape network may depend on a few vulnerable streets and districts. Trace the low-link values, then report every bridge and articulation point.",
        "Identify all bridges and articulation points in the network.",
        "O(V + E)",
        "Discovery times record the DFS order.\n"
        "Low values summarize the earliest ancestor reachable from a subtree.\n"
        "The bridge and articulation tests compare child low values with the parent's discovery time.",
        false);
}

LevelInfo makeInfo52() {
    return makeInfo(9, 5, 2, "5.2", "Escape Capacity", "Act 5 - Final Escape",
        "Edmonds-Karp", "Maximum flow, residual paths, minimum cuts",
        "The crew must move through a directed network with limited street capacity. Repeatedly augment a shortest residual path, then identify a cut that proves the maximum.",
        "Route a maximum flow of 14 units from Vault to Air.",
        "O(VE^2)",
        "BFS finds a shortest augmenting path in the residual network.\n"
        "Forward and backward residual arcs allow rerouting previous flow.\n"
        "When no augmenting path remains, a matching minimum cut certifies optimality.",
        false);
}
