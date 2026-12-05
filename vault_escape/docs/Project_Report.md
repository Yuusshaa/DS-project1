# Vault Heist: The Escape Network - Project Report

## 1. Overview and gameplay

Vault Heist is a C++17 teaching game in which a player solves graph problems
through direct interaction with an algorithm's state. Five acts contain ten
fixed missions: graph representations; traversal and connectivity; shortest
paths; spanning trees; dependency ordering and two-colouring; and network
reliability and flow. The player selects a campaign card, reads its briefing,
then makes choices through the graph and contextual buttons.

Each controller owns the mission state and emits a renderer-neutral `Scene`.
The interface shows both the city graph and a state panel (tables, queues,
heaps, counters, traces, and messages). Step performs one assisted action;
Run animates assisted actions until completion. Mistakes add heat, assists
affect the star score, and an independent validator must accept the completed
result. The campaign stores each level's best star result.

The PDF places one live game screenshot here: `screenshots/level_1_2_mid.png`.
It shows the traversal mission after several deterministic bot actions, with
the graph styling and algorithm panel visible.

## 2. Architecture

Input handling and campaign screens are implemented in `GameApp`. It routes
clicks and contextual keys to a level controller. A controller updates its
graph and algorithm machine, then builds a `Scene`. `Renderer` draws the graph
and `StatePanel` draws the machine state; `ScoreManager` and `Validator`
produce the feedback shown to the player. The PDF architecture diagram names
these modules and traces the input-to-feedback flow.

The core modules do not include Raylib. The GUI depends on `Scene` and
`LevelController`, keeping algorithm behavior testable without opening a
window. `LevelManager` creates each controller and its fixed graph. Machine
methods reject invalid choices without changing machine state; level
controllers turn wrong choices into mistakes.

## 3. Graph representation

`Vertex` contains a stable integer ID, a display label, and canvas coordinates.
`Edge` contains its own stable ID, endpoint IDs, weight, capacity, and directed
flag. `Graph` stores vertices and edges in ID order and an adjacency list for
each vertex. Every adjacency entry carries both the neighboring vertex ID and
the edge ID. An undirected edge contributes an entry to both endpoint lists;
a directed edge contributes only to its source list.

Adjacency lists are kept sorted by `(destination ID, edge ID)`. This makes
traversal order deterministic, supports parallel edges without losing identity,
and lets validators reason about the exact edge selected by an algorithm.
Vertex and edge IDs remain stable as the graph is built, which allows the UI
to keep marks and actions tied to the correct objects.

The representation supports weighted and unweighted, directed and undirected
graphs in one model. Capacities are stored with edges for the flow mission;
weights support shortest paths and minimum spanning trees. The trade-off is
deliberate: adjacency lists use O(V + E) space and iterate a vertex's
neighbours in O(deg(v)), while the matrix representation shown in level 1.1
uses O(V^2) space and offers direct edge lookup. The edge list is convenient
for algorithms that scan all edges.

## 4. Algorithm approach and complexity

Each interactive algorithm is a state machine that exposes valid choices,
intermediate state, a last action, and a final result. Batch wrappers support
independent tests and evidence traces. Complexity below uses adjacency lists;
heap bounds assume binary heaps, and Kruskal includes comparison sorting.

| Algorithm | Approach and assumptions | Time |
| --- | --- | --- |
| BFS | FIFO queue; each vertex/edge scanned a bounded number of times. | O(V + E) |
| DFS | Explicit traversal stack; each vertex/edge scanned a bounded number of times. | O(V + E) |
| Dijkstra | Lazy binary min-heap; non-negative edge weights. | O((V + E) log V) |
| Bellman-Ford | Relax directed arcs for at most V passes; detects source-reachable negative cycles. | O(VE) |
| Kruskal + Union-Find | Sort edges, then use union by rank and path compression. | O(E log E) |
| Prim | Lazy binary heap of crossing edges. | O(E log V) |
| Kahn topological sort | Queue of zero-in-degree vertices; directed graph. | O(V + E) |
| Bipartite check | BFS two-colouring, across every component. | O(V + E) |
| Bridges and articulation points | Iterative low-link DFS; parent edge IDs handle parallel edges. | O(V + E) |
| Edmonds-Karp | BFS shortest augmenting paths in the residual network. | O(VE^2) |

Connected components, undirected-cycle detection, and the graph
representations lesson are also implemented as mission support routines.

## 5. Testing and validation

`docs/TEST_REPORT.md` records 13 suites: **982 checks passed and 0 failed**.
The suite totals are bots 250, campaign-a 42, containers 173, cuts 19, flow
31, levels 127, MST 45, order 54, paths 47, random 6, score 49, traversal 59,
and validator 80. These totals come from the available compiled test binaries
run for this delivery; regenerate the report with `make report` after running
the current test binaries.

The validator independently checks traversal visitation and parent links,
shortest-path feasibility and parent tightness, route cost, MST structure and
minimum weight, topological order/cycle certificates, bipartite colourings or
odd-cycle certificates, bridges and articulation points by removal, and flow
capacity/conservation/min-cut equality. Controller bot tests check all
missions for a perfect clear, score behavior, valid scene dimensions, and
randomized calls that should not crash.

The deterministic random suite cross-checks shortest paths against
Bellman-Ford, MST results against brute-force subsets, flow against exhaustive
cuts, bridges against edge removal, and topological/bipartite certificates.
The report's random suite has six logged aggregate checks; the engine notes
describe 1,000 randomized cases per property.

## 6. Execution evidence

The PDF includes two further CLI-rendered screenshots from distinct levels:
`screenshots/level_2_1_mid.png` captures Dijkstra after three automated
settlements, and `screenshots/level_5_2_end.png` captures the maximum-flow
mission after bot completion. Their captions describe the visible algorithm
state. The screenshot tool creates both a mid-action and an end-of-run image
for every level.

## 7. Limitations

The campaign graphs are small and fixed for instruction. Some validator
checks intentionally use brute-force enumeration and are unsuitable for
large graphs. The game requires a desktop graphics context and Raylib; Linux
GUI behavior and other display configurations need verification on their
target systems. The screenshot CLI advances bot actions rather than capturing
arbitrary interactive input; the low-link bot can finish its submission during
its first action, so its nominal mid image can be complete.
