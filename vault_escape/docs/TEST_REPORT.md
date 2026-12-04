# Test Report

Generated from 10 TestKit log file(s).

## Summary

| Suite | Passed | Failed |
| --- | ---: | ---: |
| campaign-a | 42 | 0 |
| containers | 173 | 0 |
| cuts | 19 | 0 |
| flow | 26 | 0 |
| mst | 45 | 0 |
| order | 54 | 0 |
| paths | 46 | 0 |
| random | 6 | 0 |
| traversal | 59 | 0 |
| validator | 40 | 0 |

**Total:** 510 passed, 0 failed.

## Test Cases

| Suite | Status | Test | Expected | Actual |
| --- | --- | --- | --- | --- |
| campaign-a | PASS | Expected lookup contains level 2.1 cost | true | true |
| campaign-a | PASS | Level 2.1 shortest route cost | 15 | 15 |
| campaign-a | PASS | Expected lookup contains level 2.1 path | true | true |
| campaign-a | PASS | Level 2.1 route matches expected path | true | true |
| campaign-a | PASS | Expected lookup contains level 2.2 round 1 distances | true | true |
| campaign-a | PASS | Level 2.2 distances match expected outputs | true | true |
| campaign-a | PASS | Expected lookup contains level 2.2 cycle flag | true | true |
| campaign-a | PASS | Level 2.2 reachable negative cycle | 1 | 1 |
| campaign-a | PASS | Expected lookup contains level 3.1 MST weight | true | true |
| campaign-a | PASS | Level 3.1 Kruskal weight | 13 | 13 |
| campaign-a | PASS | Expected lookup contains level 3.1 MST edges | true | true |
| campaign-a | PASS | Level 3.1 MST edge set matches expected output | true | true |
| campaign-a | PASS | Expected lookup contains level 3.2 MST weight | true | true |
| campaign-a | PASS | Level 3.2 Prim weight | 13 | 13 |
| campaign-a | PASS | Expected lookup contains level 3.2 MST edges | true | true |
| campaign-a | PASS | Level 3.2 MST edge set matches expected output | true | true |
| campaign-a | PASS | Expected lookup contains level 4.1 stuck count | true | true |
| campaign-a | PASS | Level 4.1 round 2 remaining count | 5 | 5 |
| campaign-a | PASS | Expected lookup contains level 4.2 round 1 status | true | true |
| campaign-a | PASS | Level 4.2 round 1 is bipartite | 1 | 1 |
| campaign-a | PASS | Expected lookup contains level 4.2 round 2 status | true | true |
| campaign-a | PASS | Level 4.2 round 2 is not bipartite | 0 | 0 |
| campaign-a | PASS | Level 2.1 wrong settlement counts as mistake | 1 | 1 |
| campaign-a | PASS | Level 2.1 bot completes optimal route | true | true |
| campaign-a | PASS | Level 2.1 heat includes the mistake penalty | 17 | 17 |
| campaign-a | PASS | Level 2.1 route cost equals reference | 15 | 15 |
| campaign-a | PASS | Level 2.1 final validation passes | true | true |
| campaign-a | PASS | Level 2.1 scene includes every graph vertex | 6 | 6 |
| campaign-a | PASS | Level 2.1 scene includes state panels | true | true |
| campaign-a | PASS | Level 2.2 wrong relaxation decision counts as mistake | 1 | 1 |
| campaign-a | PASS | Level 2.2 bot detects reachable negative cycle | true | true |
| campaign-a | PASS | Level 2.2 final validation passes | true | true |
| campaign-a | PASS | Level 2.2 scene matches current graph | 9 | 9 |
| campaign-a | PASS | Level 2.2 exposes explicit round transition | true | true |
| campaign-a | PASS | Level 2.2 explicit transition reaches result | true | true |
| campaign-a | PASS | Level 3.1 invalid edge pick counts as mistake | 1 | 1 |
| campaign-a | PASS | Level 3.1 Kruskal controller clears | true | true |
| campaign-a | PASS | Level 3.1 final validation passes | true | true |
| campaign-a | PASS | Level 3.1 scene includes all streets | 11 | 11 |
| campaign-a | PASS | Level 3.2 Prim controller clears | true | true |
| campaign-a | PASS | Level 3.2 final validation passes | true | true |
| campaign-a | PASS | Level 3.2 crossing-edge panel exists | true | true |
| containers | PASS | Vec starts empty | true | true |
| containers | PASS | Vec grows and preserves aliased push value | 0 | 0 |
| containers | PASS | Vec size after growth | 9 | 9 |
| containers | PASS | Vec back | 0 | 0 |
| containers | PASS | Vec pop | 0 | 0 |
| containers | PASS | Vec size after pop | 8 | 8 |
| containers | PASS | Vec copy is deep | 0 | 0 |
| containers | PASS | Vec copy assignment | 0 | 0 |
| containers | PASS | Vec assignment is deep | 0 | 0 |
| containers | PASS | Vec assignment copies contents | 3 | 3 |
| containers | PASS | Vec self assignment | 3 | 3 |
| containers | PASS | Vec insertAt shifts right | 42 | 42 |
| containers | PASS | Vec insertAt retains following item | 2 | 2 |
| containers | PASS | Vec removeAt shifts left | 2 | 2 |
| containers | PASS | Vec indexOf | 5 | 5 |
| containers | PASS | Vec contains | true | true |
| containers | PASS | Vec absent indexOf | -1 | -1 |
| containers | PASS | Vec resize grows | 10 | 10 |
| containers | PASS | Vec resize fill | -1 | -1 |
| containers | PASS | Vec resize truncates | 3 | 3 |
| containers | PASS | Vec assign size | 4 | 4 |
| containers | PASS | Vec assign fill | 6 | 6 |
| containers | PASS | Vec clear | true | true |
| containers | PASS | Vec empty pop returns default | 0 | 0 |
| containers | PASS | Queue starts empty | true | true |
| containers | PASS | Queue empty pop returns default | 0 | 0 |
| containers | PASS | Queue size | 100 | 100 |
| containers | PASS | Queue front | 0 | 0 |
| containers | PASS | Queue at is relative to front | 50 | 50 |
| containers | PASS | Queue FIFO pop | 0 | 0 |
| containers | PASS | Queue FIFO pop | 1 | 1 |
| containers | PASS | Queue FIFO pop | 2 | 2 |
| containers | PASS | Queue FIFO pop | 3 | 3 |
| containers | PASS | Queue FIFO pop | 4 | 4 |
| containers | PASS | Queue FIFO pop | 5 | 5 |
| containers | PASS | Queue FIFO pop | 6 | 6 |
| containers | PASS | Queue FIFO pop | 7 | 7 |
| containers | PASS | Queue FIFO pop | 8 | 8 |
| containers | PASS | Queue FIFO pop | 9 | 9 |
| containers | PASS | Queue FIFO pop | 10 | 10 |
| containers | PASS | Queue FIFO pop | 11 | 11 |
| containers | PASS | Queue FIFO pop | 12 | 12 |
| containers | PASS | Queue FIFO pop | 13 | 13 |
| containers | PASS | Queue FIFO pop | 14 | 14 |
| containers | PASS | Queue FIFO pop | 15 | 15 |
| containers | PASS | Queue FIFO pop | 16 | 16 |
| containers | PASS | Queue FIFO pop | 17 | 17 |
| containers | PASS | Queue FIFO pop | 18 | 18 |
| containers | PASS | Queue FIFO pop | 19 | 19 |
| containers | PASS | Queue FIFO pop | 20 | 20 |
| containers | PASS | Queue FIFO pop | 21 | 21 |
| containers | PASS | Queue FIFO pop | 22 | 22 |
| containers | PASS | Queue FIFO pop | 23 | 23 |
| containers | PASS | Queue FIFO pop | 24 | 24 |
| containers | PASS | Queue FIFO pop | 25 | 25 |
| containers | PASS | Queue FIFO pop | 26 | 26 |
| containers | PASS | Queue FIFO pop | 27 | 27 |
| containers | PASS | Queue FIFO pop | 28 | 28 |
| containers | PASS | Queue FIFO pop | 29 | 29 |
| containers | PASS | Queue FIFO pop | 30 | 30 |
| containers | PASS | Queue FIFO pop | 31 | 31 |
| containers | PASS | Queue FIFO pop | 32 | 32 |
| containers | PASS | Queue FIFO pop | 33 | 33 |
| containers | PASS | Queue FIFO pop | 34 | 34 |
| containers | PASS | Queue FIFO pop | 35 | 35 |
| containers | PASS | Queue FIFO pop | 36 | 36 |
| containers | PASS | Queue size after pops | 63 | 63 |
| containers | PASS | Queue remains FIFO after append | 37 | 37 |
| containers | PASS | Queue drains in order | 37 | 37 |
| containers | PASS | Queue drains in order | 38 | 38 |
| containers | PASS | Queue drains in order | 39 | 39 |
| containers | PASS | Queue drains in order | 40 | 40 |
| containers | PASS | Queue drains in order | 41 | 41 |
| containers | PASS | Queue drains in order | 42 | 42 |
| containers | PASS | Queue drains in order | 43 | 43 |
| containers | PASS | Queue drains in order | 44 | 44 |
| containers | PASS | Queue drains in order | 45 | 45 |
| containers | PASS | Queue drains in order | 46 | 46 |
| containers | PASS | Queue drains in order | 47 | 47 |
| containers | PASS | Queue drains in order | 48 | 48 |
| containers | PASS | Queue drains in order | 49 | 49 |
| containers | PASS | Queue drains in order | 50 | 50 |
| containers | PASS | Queue drains in order | 51 | 51 |
| containers | PASS | Queue drains in order | 52 | 52 |
| containers | PASS | Queue drains in order | 53 | 53 |
| containers | PASS | Queue drains in order | 54 | 54 |
| containers | PASS | Queue drains in order | 55 | 55 |
| containers | PASS | Queue drains in order | 56 | 56 |
| containers | PASS | Queue drains in order | 57 | 57 |
| containers | PASS | Queue drains in order | 58 | 58 |
| containers | PASS | Queue drains in order | 59 | 59 |
| containers | PASS | Queue drains in order | 60 | 60 |
| containers | PASS | Queue drains in order | 61 | 61 |
| containers | PASS | Queue drains in order | 62 | 62 |
| containers | PASS | Queue drains in order | 63 | 63 |
| containers | PASS | Queue drains in order | 64 | 64 |
| containers | PASS | Queue drains in order | 65 | 65 |
| containers | PASS | Queue drains in order | 66 | 66 |
| containers | PASS | Queue drains in order | 67 | 67 |
| containers | PASS | Queue drains in order | 68 | 68 |
| containers | PASS | Queue drains in order | 69 | 69 |
| containers | PASS | Queue drains in order | 70 | 70 |
| containers | PASS | Queue drains in order | 71 | 71 |
| containers | PASS | Queue drains in order | 72 | 72 |
| containers | PASS | Queue drains in order | 73 | 73 |
| containers | PASS | Queue drains in order | 74 | 74 |
| containers | PASS | Queue drains in order | 75 | 75 |
| containers | PASS | Queue drains in order | 76 | 76 |
| containers | PASS | Queue drains in order | 77 | 77 |
| containers | PASS | Queue drains in order | 78 | 78 |
| containers | PASS | Queue drains in order | 79 | 79 |
| containers | PASS | Queue drains in order | 80 | 80 |
| containers | PASS | Queue drains in order | 81 | 81 |
| containers | PASS | Queue drains in order | 82 | 82 |
| containers | PASS | Queue drains in order | 83 | 83 |
| containers | PASS | Queue drains in order | 84 | 84 |
| containers | PASS | Queue drains in order | 85 | 85 |
| containers | PASS | Queue drains in order | 86 | 86 |
| containers | PASS | Queue drains in order | 87 | 87 |
| containers | PASS | Queue drains in order | 88 | 88 |
| containers | PASS | Queue drains in order | 89 | 89 |
| containers | PASS | Queue drains in order | 90 | 90 |
| containers | PASS | Queue drains in order | 91 | 91 |
| containers | PASS | Queue drains in order | 92 | 92 |
| containers | PASS | Queue drains in order | 93 | 93 |
| containers | PASS | Queue drains in order | 94 | 94 |
| containers | PASS | Queue drains in order | 95 | 95 |
| containers | PASS | Queue drains in order | 96 | 96 |
| containers | PASS | Queue drains in order | 97 | 97 |
| containers | PASS | Queue drains in order | 98 | 98 |
| containers | PASS | Queue drains in order | 99 | 99 |
| containers | PASS | Queue drains in order | 100 | 100 |
| containers | PASS | Queue empty after drain | true | true |
| containers | PASS | Queue clear | true | true |
| containers | PASS | MinHeap size | 4 | 4 |
| containers | PASS | MinHeap top key | 1 | 1 |
| containers | PASS | MinHeap top tie by a | 1 | 1 |
| containers | PASS | MinHeap top tie by b | 2 | 2 |
| containers | PASS | MinHeap pop order | true | true |
| containers | PASS | MinHeap pop order | true | true |
| containers | PASS | MinHeap pop order | true | true |
| containers | PASS | MinHeap empty pop defaults | true | true |
| containers | PASS | MinHeap clear | true | true |
| containers | PASS | mergeSort orders keys | 1 | 1 |
| containers | PASS | mergeSort preserves equal-key order one | 1 | 1 |
| containers | PASS | mergeSort preserves equal-key order two | 3 | 3 |
| containers | PASS | mergeSort preserves equal-key order three | 5 | 5 |
| containers | PASS | mergeSort handles final key | 3 | 3 |
| containers | PASS | first vertex gets stable id zero | 0 | 0 |
| containers | PASS | first edge gets stable id zero | 0 | 0 |
| containers | PASS | Graph vertex count | 4 | 4 |
| containers | PASS | Graph edge count | 4 | 4 |
| containers | PASS | Graph vertex label | C | C |
| containers | PASS | Undirected edge appears in both adjacency lists | true | true |
| containers | PASS | Directed edge preserves direction | true | true |
| containers | PASS | Parallel edges return first edge id | 1 | 1 |
| containers | PASS | Adjacency sorted by destination then edge id | 1 | 1 |
| containers | PASS | Second parallel edge follows first | 2 | 2 |
| containers | PASS | Degree counts adjacency entries | 3 | 3 |
| containers | PASS | Directed out degree | 2 | 2 |
| containers | PASS | In degree includes directed incoming arcs | 3 | 3 |
| containers | PASS | Matrix entry respects direction | 0 | 0 |
| containers | PASS | Matrix weight uses first matching edge | 3 | 3 |
| containers | PASS | Missing matrix weight is zero | 0 | 0 |
| containers | PASS | Mixed graph is neither fully directed nor undirected | true | true |
| containers | PASS | otherEnd returns opposite endpoint | 2 | 2 |
| containers | PASS | Graph detects negative edge weight | true | true |
| containers | PASS | TraceLog size | 2 | 2 |
| containers | PASS | TraceLog line | finish | finish |
| containers | PASS | TraceLog clear | 0 | 0 |
| containers | PASS | Integer list formatting | [0, 2, 5] | [0, 2, 5] |
| containers | PASS | Label list formatting | [A, C, D] | [A, C, D] |
| containers | PASS | Formatted trace line | edge 3: 7 | edge 3: 7 |
| cuts | PASS | Low-link search begins with empty stack | true | true |
| cuts | PASS | Low-link first micro-step discovers a root | true | true |
| cuts | PASS | Low-link root discovery number | 1 | 1 |
| cuts | PASS | Low-link machine finishes | true | true |
| cuts | PASS | Path has three bridges | 3 | 3 |
| cuts | PASS | Path vertices one and two are articulation points | true | true |
| cuts | PASS | Path cuts match removal-and-recount oracle | true | true |
| cuts | PASS | Path bridge IDs are sorted | 0 | 0 |
| cuts | PASS | Path articulation IDs are sorted | 1 | 1 |
| cuts | PASS | Cycle has no bridges | 0 | 0 |
| cuts | PASS | Cycle has no articulation points | 0 | 0 |
| cuts | PASS | Cycle cuts match removal-and-recount oracle | true | true |
| cuts | PASS | Parallel parent edges are not bridges | 1 | 1 |
| cuts | PASS | Only edge to final vertex is bridge | 2 | 2 |
| cuts | PASS | Parallel-edge articulation point | 1 | 1 |
| cuts | PASS | Parallel-edge result matches removal oracle | true | true |
| cuts | PASS | Disconnected paths return all bridges | 3 | 3 |
| cuts | PASS | Disconnected roots have discovery numbers | 5 | 5 |
| cuts | PASS | Disconnected result matches removal oracle | true | true |
| flow | PASS | Edmonds-Karp finds first shortest path length | 4 | 4 |
| flow | PASS | Edmonds-Karp first path tie-break begins at A | 1 | 1 |
| flow | PASS | Edmonds-Karp first bottleneck | 1 | 1 |
| flow | PASS | Edmonds-Karp accepts first augmenting path | true | true |
| flow | PASS | Edmonds-Karp first augmentation value | 1 | 1 |
| flow | PASS | Edmonds-Karp forward residual is exhausted | 0 | 0 |
| flow | PASS | Edmonds-Karp reverse residual is available | 1 | 1 |
| flow | PASS | Edmonds-Karp finds longer rerouting path | 6 | 6 |
| flow | PASS | Edmonds-Karp reroutes through reverse residual | 1 | 1 |
| flow | PASS | Edmonds-Karp reverse-edge path is valid | true | true |
| flow | PASS | Edmonds-Karp applies reverse residual edge | true | true |
| flow | PASS | Reverse augmentation cancels prior edge flow | 0 | 0 |
| flow | PASS | Edmonds-Karp maximum flow value | 2 | 2 |
| flow | PASS | Edmonds-Karp counts augmentations | 2 | 2 |
| flow | PASS | Edmonds-Karp has no remaining augmenting path | true | true |
| flow | PASS | Final flow is feasible | true | true |
| flow | PASS | Minimum cut capacity equals maximum flow | 2 | 2 |
| flow | PASS | Edmonds-Karp rejects non-residual path | true | true |
| flow | PASS | Edmonds-Karp rejects invalid path without changing flow | true | true |
| flow | PASS | Invalid path leaves flow zero | 0 | 0 |
| flow | PASS | Flow wrapper returns max-flow value | 2 | 2 |
| flow | PASS | Flow wrapper returns min-cut capacity | 2 | 2 |
| flow | PASS | Flow wrapper returns two augmentations | 2 | 2 |
| flow | PASS | Flow wrapper result satisfies capacity/conservation | true | true |
| flow | PASS | No-path network has zero flow | 0 | 0 |
| flow | PASS | No-path network cut is zero | 0 | 0 |
| mst | PASS | Kruskal edge count | 7 | 7 |
| mst | PASS | Kruskal sorts lightest first | 0 | 0 |
| mst | PASS | Kruskal tie-breaks by edge id | 1 | 1 |
| mst | PASS | Kruskal starts with one component per vertex | 5 | 5 |
| mst | PASS | Kruskal picks current minimum | true | true |
| mst | PASS | Kruskal rejects a heavier pick | true | true |
| mst | PASS | Kruskal rejects a heavy edge processing attempt | true | true |
| mst | PASS | Kruskal invalid pick leaves state unchanged | accepted=[] weight=0 components=5 status=[0, 0, 0, 0, 0, 0, 0] | accepted=[] weight=0 components=5 status=[0, 0, 0, 0, 0, 0, 0] |
| mst | PASS | Kruskal finishes | true | true |
| mst | PASS | Kruskal returns a spanning tree | true | true |
| mst | PASS | Kruskal tree edge count | 4 | 4 |
| mst | PASS | Kruskal total weight | 13 | 13 |
| mst | PASS | Kruskal edge weights sum to reported total | 13 | 13 |
| mst | PASS | Kruskal accepted edges connect all components | 1 | 1 |
| mst | PASS | Kruskal correctly rejects cycle edge | 2 | 2 |
| mst | PASS | Kruskal union-find joins accepted endpoints | 0 | 0 |
| mst | PASS | Kruskal wrapper reports spanning tree | true | true |
| mst | PASS | Kruskal wrapper total | 13 | 13 |
| mst | PASS | Prim starts with selected vertex in tree | true | true |
| mst | PASS | Prim marks incident edge as crossing | true | true |
| mst | PASS | Prim recognizes cheapest crossing edge | true | true |
| mst | PASS | Prim rejects a non-minimum crossing edge | true | true |
| mst | PASS | Prim rejects invalid edge addition | true | true |
| mst | PASS | Prim invalid choice preserves empty tree | 0 | 0 |
| mst | PASS | Prim adds the lightest crossing edge | true | true |
| mst | PASS | Prim grows to vertex one | true | true |
| mst | PASS | Prim spans connected graph | true | true |
| mst | PASS | Prim finishes connected graph | true | true |
| mst | PASS | Prim tree edge count | 4 | 4 |
| mst | PASS | Prim total weight | 13 | 13 |
| mst | PASS | Prim edge weights sum to reported total | 13 | 13 |
| mst | PASS | Prim wrapper reports spanning tree | true | true |
| mst | PASS | Prim wrapper reports component count | 1 | 1 |
| mst | PASS | Kruskal and Prim weights agree | 13 | 13 |
| mst | PASS | Equal-weight Kruskal still creates tree | 2 | 2 |
| mst | PASS | Equal-weight Prim still creates tree | 2 | 2 |
| mst | PASS | Equal-weight MST totals agree | 2 | 2 |
| mst | PASS | Disconnected Kruskal reports no spanning tree | true | true |
| mst | PASS | Disconnected Kruskal returns a forest | 2 | 2 |
| mst | PASS | Disconnected Kruskal component count | 2 | 2 |
| mst | PASS | Disconnected Kruskal ignores self-loop | 3 | 3 |
| mst | PASS | Disconnected Prim reports not spanning | true | true |
| mst | PASS | Prim returns only start component tree | 1 | 1 |
| mst | PASS | Prim start component weight | 2 | 2 |
| mst | PASS | Prim reports graph component count | 2 | 2 |
| order | PASS | Kahn starts with two zero-indegree vertices | 2 | 2 |
| order | PASS | Kahn initial ready list is ascending | 0 | 0 |
| order | PASS | Kahn identifies available vertex | true | true |
| order | PASS | Kahn rejects unavailable vertex | true | true |
| order | PASS | Kahn rejects unavailable take | true | true |
| order | PASS | Kahn invalid take leaves state unchanged | ready=[0, 1] order=[] indegree=[0, 0, 1, 2, 1, 3] removed=[0, 0, 0, 0, 0, 0] | ready=[0, 1] order=[] indegree=[0, 0, 1, 2, 1, 3] removed=[0, 0, 0, 0, 0, 0] |
| order | PASS | Kahn accepts any currently ready vertex | true | true |
| order | PASS | Kahn preserves FIFO order after chosen vertex | 0 | 0 |
| order | PASS | Kahn completes DAG | true | true |
| order | PASS | Kahn finished DAG is not stuck | true | true |
| order | PASS | Kahn outputs every vertex | 6 | 6 |
| order | PASS | Kahn output respects every directed edge | true | true |
| order | PASS | Kahn output respects every directed edge | true | true |
| order | PASS | Kahn output respects every directed edge | true | true |
| order | PASS | Kahn output respects every directed edge | true | true |
| order | PASS | Kahn output respects every directed edge | true | true |
| order | PASS | Kahn output respects every directed edge | true | true |
| order | PASS | Kahn output respects every directed edge | true | true |
| order | PASS | Kahn wrapper reports DAG | true | true |
| order | PASS | Kahn wrapper has no remaining vertices | 0 | 0 |
| order | PASS | Kahn removes available prefix before cycle | true | true |
| order | PASS | Kahn cyclic graph becomes stuck | true | true |
| order | PASS | Kahn stuck graph is finished | true | true |
| order | PASS | Kahn processes only zero-indegree prefix | 1 | 1 |
| order | PASS | Kahn produces a directed cycle certificate | true | true |
| order | PASS | Kahn wrapper reports cycle | true | true |
| order | PASS | Kahn wrapper reports remaining vertices | 4 | 4 |
| order | PASS | Kahn wrapper carries cycle certificate | true | true |
| order | PASS | Bipartite root starts colour zero | 0 | 0 |
| order | PASS | Bipartite machine starts without conflict | true | true |
| order | PASS | Bipartite advance exposes first neighbour | true | true |
| order | PASS | Bipartite pending kind is uncoloured | 1 | 1 |
| order | PASS | Bipartite pending vertex | 1 | 1 |
| order | PASS | Bipartite rejects wrong colour | true | true |
| order | PASS | Bipartite wrong colour leaves state unchanged | current=0 pending=1 kind=1 queue=[] colour=[0, -1, -1, -1, -1, -1] | current=0 pending=1 kind=1 queue=[] colour=[0, -1, -1, -1, -1, -1] |
| order | PASS | Bipartite accepts opposite colour | true | true |
| order | PASS | Bipartite assigns requested vertex | 1 | 1 |
| order | PASS | Bipartite machine finishes component | true | true |
| order | PASS | Bipartite machine finds no conflict | true | true |
| order | PASS | Bipartite wrapper handles all components | true | true |
| order | PASS | Bipartite wrapper colours isolated component | 0 | 0 |
| order | PASS | Bipartite colouring separates every edge | true | true |
| order | PASS | Bipartite colouring separates every edge | true | true |
| order | PASS | Bipartite colouring separates every edge | true | true |
| order | PASS | Bipartite colouring separates every edge | true | true |
| order | PASS | Bipartite colouring separates every edge | true | true |
| order | PASS | Odd-cycle machine identifies pending conflict | 3 | 3 |
| order | PASS | Odd-cycle machine reports conflict edge | true | true |
| order | PASS | Odd-cycle conflict must be declared explicitly | true | true |
| order | PASS | Odd-cycle declaration succeeds | true | true |
| order | PASS | Odd-cycle machine finishes after declaration | true | true |
| order | PASS | Odd-cycle certificate is an odd closed walk | true | true |
| order | PASS | Bipartite wrapper rejects odd cycle | true | true |
| order | PASS | Bipartite wrapper returns odd-cycle certificate | true | true |
| paths | PASS | Dijkstra accepts non-negative graph | true | true |
| paths | PASS | Dijkstra initial minimum | 0 | 0 |
| paths | PASS | Dijkstra source is valid choice | true | true |
| paths | PASS | Dijkstra rejects non-minimum choice | true | true |
| paths | PASS | Dijkstra rejects invalid settle | true | true |
| paths | PASS | Dijkstra invalid settle leaves state unchanged | dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] settled=[0, 0, 0, 0, 0, 0] order=[] heap=[(0,0,0)] | dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] settled=[0, 0, 0, 0, 0, 0] order=[] heap=[(0,0,0)] |
| paths | PASS | Dijkstra finishes with unreachable vertex | true | true |
| paths | PASS | Dijkstra source distance | 0 | 0 |
| paths | PASS | Dijkstra handles zero-weight edge | 0 | 0 |
| paths | PASS | Dijkstra improves indirect route | 1 | 1 |
| paths | PASS | Dijkstra shortest distance | 3 | 3 |
| paths | PASS | Dijkstra final reachable distance | 6 | 6 |
| paths | PASS | Dijkstra unreachable distance | 1000000000 | 1000000000 |
| paths | PASS | Dijkstra parent edge for improved path | 2 | 2 |
| paths | PASS | Dijkstra path length | 5 | 5 |
| paths | PASS | Dijkstra path begins at source | 0 | 0 |
| paths | PASS | Dijkstra path uses zero-cost intermediate | 2 | 2 |
| paths | PASS | Dijkstra path ends at target | 4 | 4 |
| paths | PASS | Dijkstra unreachable path is empty | true | true |
| paths | PASS | Dijkstra wrapper succeeds | true | true |
| paths | PASS | Dijkstra wrapper distance matches machine | 6 | 6 |
| paths | PASS | Dijkstra rejects negative weights | true | true |
| paths | PASS | Dijkstra exposes rejection reason | true | true |
| paths | PASS | Dijkstra wrapper propagates negative-weight error | true | true |
| paths | PASS | Bellman-Ford arc count | 5 | 5 |
| paths | PASS | Bellman-Ford starts at pass one | 1 | 1 |
| paths | PASS | Bellman-Ford preserves edge-id arc order | 0 | 0 |
| paths | PASS | Bellman-Ford arc fields | 1 | 1 |
| paths | PASS | Bellman-Ford first arc relaxes | true | true |
| paths | PASS | Bellman-Ford rejects wrong decision | true | true |
| paths | PASS | Bellman-Ford wrong decision leaves state unchanged | pass=1 next=0 arc=0:0->1(4) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0 | pass=1 next=0 arc=0:0->1(4) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0 |
| paths | PASS | Bellman-Ford finishes without negative cycle | true | true |
| paths | PASS | Bellman-Ford reports no negative cycle | true | true |
| paths | PASS | Bellman-Ford negative-edge distance | 2 | 2 |
| paths | PASS | Bellman-Ford target distance | 5 | 5 |
| paths | PASS | Bellman-Ford disconnected vertex | 1000000000 | 1000000000 |
| paths | PASS | Bellman-Ford early-stop pass | 2 | 2 |
| paths | PASS | Bellman-Ford wrapper reports no cycle | true | true |
| paths | PASS | Bellman-Ford wrapper distance | 5 | 5 |
| paths | PASS | Bellman-Ford ignores unreachable negative cycle | true | true |
| paths | PASS | Bellman-Ford unreachable cycle pocket remains infinite | 1000000000 | 1000000000 |
| paths | PASS | Bellman-Ford cycle test starts at pass one | 1 | 1 |
| paths | PASS | Bellman-Ford fast-forward reaches detection pass | true | true |
| paths | PASS | Bellman-Ford detects source-reachable negative cycle | true | true |
| paths | PASS | Bellman-Ford returns a valid negative cycle | true | true |
| paths | PASS | Bellman-Ford wrapper retains negative-cycle result | true | true |
| random | PASS | 1000 random nonnegative graphs: Dijkstra equals Bellman-Ford | true | true |
| random | PASS | 1000 random connected graphs: Kruskal equals Prim and brute force | true | true |
| random | PASS | 1000 random flow networks: Edmonds-Karp equals brute-force min cut | true | true |
| random | PASS | 1000 random undirected graphs: bridges match edge removal | true | true |
| random | PASS | 1000 random directed graphs: Kahn certificates validate | true | true |
| random | PASS | 1000 random undirected graphs: bipartite certificates validate | true | true |
| traversal | PASS | BFS starts at source | 0 | 0 |
| traversal | PASS | BFS source is discovered | true | true |
| traversal | PASS | BFS source distance | 0 | 0 |
| traversal | PASS | BFS rejects non-front choice | true | true |
| traversal | PASS | BFS invalid choice leaves state unchanged | queue=[0] order=[] dist=[0, 1000000000, 1000000000, 1000000000, 1000000000] | queue=[0] order=[] dist=[0, 1000000000, 1000000000, 1000000000, 1000000000] |
| traversal | PASS | BFS expands front | true | true |
| traversal | PASS | BFS queue front after expansion | 1 | 1 |
| traversal | PASS | BFS discovers two sorted neighbours | 2 | 2 |
| traversal | PASS | BFS neighbour order first | 1 | 1 |
| traversal | PASS | BFS neighbour order second | 2 | 2 |
| traversal | PASS | BFS finishes after queue drains | true | true |
| traversal | PASS | BFS visit order length | 5 | 5 |
| traversal | PASS | BFS deterministic order | 0 | 0 |
| traversal | PASS | BFS deterministic order | 1 | 1 |
| traversal | PASS | BFS deterministic order | 2 | 2 |
| traversal | PASS | BFS deterministic order | 3 | 3 |
| traversal | PASS | BFS deterministic order | 4 | 4 |
| traversal | PASS | BFS shortest hop distance | 2 | 2 |
| traversal | PASS | BFS parent follows first adjacency | 1 | 1 |
| traversal | PASS | BFS parent edge exists | 2 | 2 |
| traversal | PASS | BFS disconnected reachable count | 2 | 2 |
| traversal | PASS | BFS unreachable distance | 1000000000 | 1000000000 |
| traversal | PASS | BFS unreachable parent | -1 | -1 |
| traversal | PASS | BFS singleton order | 1 | 1 |
| traversal | PASS | BFS singleton distance | 0 | 0 |
| traversal | PASS | DFS stack starts at source | 0 | 0 |
| traversal | PASS | DFS allows adjacent unvisited vertex | true | true |
| traversal | PASS | DFS rejects non-neighbour | true | true |
| traversal | PASS | DFS rejects non-neighbour entry | true | true |
| traversal | PASS | DFS failed entry leaves stack unchanged | 1 | 1 |
| traversal | PASS | DFS finishes after backtracking | true | true |
| traversal | PASS | DFS discovery order length | 5 | 5 |
| traversal | PASS | DFS deterministic root | 0 | 0 |
| traversal | PASS | DFS chooses smallest neighbour | 1 | 1 |
| traversal | PASS | DFS depth-first child | 3 | 3 |
| traversal | PASS | DFS reaches a vertex through the next frontier | 2 | 2 |
| traversal | PASS | DFS continues after backtracking | 4 | 4 |
| traversal | PASS | DFS parent link | 1 | 1 |
| traversal | PASS | DFS root has finish time | true | true |
| traversal | PASS | DFS visits all source-reachable vertices | 5 | 5 |
| traversal | PASS | DFS does not cross components | 2 | 2 |
| traversal | PASS | DFS unreachable discovery time | -1 | -1 |
| traversal | PASS | DFS singleton order | 1 | 1 |
| traversal | PASS | DFS singleton is discovered and finished | true | true |
| traversal | PASS | Components counts isolated vertex | 3 | 3 |
| traversal | PASS | Components labels first component | 0 | 0 |
| traversal | PASS | Components labels first component member | 0 | 0 |
| traversal | PASS | Components labels second component | 1 | 1 |
| traversal | PASS | Components labels second component member | 1 | 1 |
| traversal | PASS | Components labels singleton | 2 | 2 |
| traversal | PASS | Tree has no cycle | true | true |
| traversal | PASS | No-cycle result has no edges | 0 | 0 |
| traversal | PASS | Triangle cycle found | true | true |
| traversal | PASS | Triangle certificate is a closed simple cycle | true | true |
| traversal | PASS | Triangle contains three distinct cycle edges | 3 | 3 |
| traversal | PASS | Parallel edges form an undirected length-two cycle | true | true |
| traversal | PASS | Parallel-edge certificate matches both edges | true | true |
| traversal | PASS | Undirected self-loop is a cycle | true | true |
| traversal | PASS | Self-loop certificate matches edge | true | true |
| validator | PASS | Validator accepts correct BFS result | true | true |
| validator | PASS | Validator rejects mutated BFS parent | true | true |
| validator | PASS | Validator rejects duplicate BFS order entry | true | true |
| validator | PASS | Validator accepts correct DFS result | true | true |
| validator | PASS | Validator rejects a DFS parent without its tree edge | true | true |
| validator | PASS | Validator rejects wrong component partition | true | true |
| validator | PASS | Validator accepts connected component labels | true | true |
| validator | PASS | Validator rejects corrupted component labels | true | true |
| validator | PASS | Traversal helper output is reachable | 4 | 4 |
| validator | PASS | Validator accepts valid undirected cycle | true | true |
| validator | PASS | Validator rejects one edge traversed twice | true | true |
| validator | PASS | Validator rejects cycle with out-of-range vertex | true | true |
| validator | PASS | Validator accepts shortest-path result | true | true |
| validator | PASS | Validator rejects incorrect shortest distance | true | true |
| validator | PASS | Validator accepts route and edge-weight sum | true | true |
| validator | PASS | Validator rejects incorrect route cost | true | true |
| validator | PASS | Validator accepts reachable negative-cycle certificate | true | true |
| validator | PASS | Validator rejects unreachable negative-cycle source | true | true |
| validator | PASS | Validator accepts minimum spanning tree | true | true |
| validator | PASS | Validator rejects MST with missing edge | true | true |
| validator | PASS | Validator rejects incorrect MST weight | true | true |
| validator | PASS | Validator compares Kruskal and Prim | true | true |
| validator | PASS | Validator accepts topological order | true | true |
| validator | PASS | Validator rejects violated edge order | true | true |
| validator | PASS | Validator rejects incomplete topological order | true | true |
| validator | PASS | Validator accepts directed-cycle impossibility proof | true | true |
| validator | PASS | Validator accepts bipartite colouring | true | true |
| validator | PASS | Validator rejects same-colour adjacent vertices | true | true |
| validator | PASS | Validator accepts odd-cycle certificate | true | true |
| validator | PASS | Validator accepts bridge and articulation sets | true | true |
| validator | PASS | Validator rejects incomplete bridge set | true | true |
| validator | PASS | Flow test fixture max-flow | 5 | 5 |
| validator | PASS | Validator accepts feasible maximum flow and min cut | true | true |
| validator | PASS | Validator rejects capacity-violating flow | true | true |
| validator | PASS | Validator rejects flow violating conservation | true | true |
| validator | PASS | Validator rejects incorrect min-cut partition | true | true |
| validator | PASS | ValidationReport total | 2 | 2 |
| validator | PASS | ValidationReport passed count | 1 | 1 |
| validator | PASS | ValidationReport reports failure | true | true |
| validator | PASS | ValidationReport text includes both statuses | true | true |

## Notes

- Campaign controller checks used temporary test-only implementations of Person B-owned ScoreManager and LevelController bases; rerun against the real bases during integration.
