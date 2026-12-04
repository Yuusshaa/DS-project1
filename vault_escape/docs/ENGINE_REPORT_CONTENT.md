# Engine Report Content

## Algorithms and Complexity

The graph engine stores stable vertex and edge IDs, an edge list, and adjacency
lists sorted by destination and edge ID. This gives predictable traversal
orders and lets an edge retain its identity when it appears in both undirected
adjacency lists. The engine is independent of Raylib; level controllers expose
graph state through a `Scene`.

Breadth-first search and depth-first search, connected components, and
undirected cycle detection run in O(V + E). Dijkstra uses a lazy binary
min-heap and runs in O((V + E) log V); it rejects graphs with negative edge
weights. Bellman-Ford processes directed arcs in edge-ID order, runs in
O(VE), and reports only negative cycles reachable from its source.

Kruskal sorts edges in O(E log E) and uses Union-Find with union by rank and
path compression. Prim uses a lazy heap of crossing edges and runs in
O(E log V). Kahn topological sorting and BFS two-colouring are O(V + E).
The iterative low-link search computes bridges and articulation points in
O(V + E), using parent edge IDs so parallel streets are handled correctly.
Edmonds-Karp uses residual forward and reverse arcs and runs in O(VE^2).

## Correctness and Testing

Each algorithm returns structured results and can record action/state traces.
Independent validators check traversal parent links, shortest-path
optimality, MST minimality, topological and cycle certificates, bipartite
colourings, low-link cuts by vertex/edge removal, and maximum flow against a
minimum cut. Small test graphs include unreachable vertices, negative edges,
equal-weight streets, disconnected components, cycles, and residual rerouting.

The deterministic randomized suite cross-checks 1,000 cases each for
non-negative shortest paths (Dijkstra against Bellman-Ford), connected MSTs
(Kruskal and Prim against exhaustive edge subsets), flow networks (against
exhaustive cuts), bridges (against edge removal), and topological and
bipartite certificates. TestKit logs record each test's expected and actual
values; `tools/make_test_report.py` turns those logs into `docs/TEST_REPORT.md`.
`tools/trace_runner.cpp` executes representative cases and prints graph input,
machine transitions, final outputs, and validator reports for
`docs/EXECUTION_EVIDENCE.md`.

## Limitations

The campaign graphs are intentionally small and fixed for instruction and
visualization. Exhaustive MST validation is suitable only for these small
graphs and is not used as the production MST algorithm. GUI behavior and
cross-person integration are outside the engine test boundary and require the
separate integration pass. Expected values for Person B's bridge and flow
campaign graphs must be added after those graph fixtures are defined;
`expectedInt` and `expectedList` return `false` for unknown keys rather than
supplying guessed answers.
