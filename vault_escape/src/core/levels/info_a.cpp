#include "../levelinfo.h"

LevelInfo makeInfo21() {
    return LevelInfo{
        2, 2, 1, "2.1", "Fastest Escape", "Act 2 - Escape Routes",
        "Dijkstra (binary heap)", "Shortest paths, greedy choice, relaxation",
        "The alarm has sealed the main roads, but the city map still has several routes to the airfield. "
        "Settle districts in increasing distance order, then guide the getaway along a cheapest route.",
        "Reach Airfield from Vault with total travel cost 15.",
        "O((V + E) log V)",
        "Dijkstra repeatedly settles the unsettled district with the least tentative cost. "
        "Each outgoing street can improve a neighbour's distance; the predecessor links reconstruct an optimal route.",
        true
    };
}

LevelInfo makeInfo22() {
    return LevelInfo{
        3, 2, 2, "2.2", "Toll Trap", "Act 2 - Escape Routes",
        "Bellman-Ford", "Edge relaxation, negative weights, reachable negative cycles",
        "A set of one-way streets includes a rebate that makes some travel costs negative. "
        "Relax every reachable arc, then inspect the detection pass without treating an unreachable pocket as a threat.",
        "Finish the safe-distance round, then identify the source-reachable negative cycle.",
        "O(VE)",
        "Bellman-Ford makes up to V-1 passes over the directed arcs and only relaxes from reachable vertices. "
        "A further possible relaxation proves that a reachable negative cycle exists.",
        false
    };
}

LevelInfo makeInfo31() {
    return LevelInfo{
        4, 3, 1, "3.1", "Build the Tunnel", "Act 3 - Infrastructure",
        "Kruskal + Union-Find", "Minimum spanning trees, greedy choice, disjoint sets",
        "The crew needs a low-cost tunnel network linking every district. "
        "Process streets in nondecreasing weight order and use Union-Find to avoid creating a cycle.",
        "Accept a minimum set of streets that connects all districts; the total tunnel cost is 13.",
        "O(E log E)",
        "Kruskal sorts the streets by weight and accepts an edge only when its endpoints belong to different components. "
        "Union by rank and path compression keep component operations efficient.",
        false
    };
}

LevelInfo makeInfo32() {
    return LevelInfo{
        5, 3, 2, "3.2", "Power the District", "Act 3 - Infrastructure",
        "Prim (binary heap)", "Minimum spanning trees, cut property, frontier",
        "A single power station must connect every district to the grid. "
        "Grow the connected network from Vault by repeatedly selecting its cheapest crossing street.",
        "Connect every district with total cable cost 13.",
        "O(E log V)",
        "Prim grows one tree from the starting district and always adds a minimum-weight edge crossing its cut. "
        "A lazy binary heap stores candidate streets while stale entries are discarded.",
        false
    };
}
