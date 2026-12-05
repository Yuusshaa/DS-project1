# Vault Heist - Execution Evidence

All traces below are produced by executing the C++17 algorithm wrappers. Machine-based algorithms emit an action and state snapshot for each transition. Batch helpers emit their actual search events; their API does not expose per-event snapshots, so the full result is shown at completion.

## BFS

### INITIAL GRAPH + INPUT

```text
Input: BFS from vertex 0
Vertices (6):
  0: Vault
  1: Bank
  2: Market
  3: Docks
  4: Airfield
  5: Island
Edges (5):
  0: Vault -- Bank, weight=1, capacity=0
  1: Vault -- Market, weight=1, capacity=0
  2: Bank -- Docks, weight=1, capacity=0
  3: Market -- Docks, weight=1, capacity=0
  4: Docks -- Airfield, weight=1, capacity=0
```

STEP 0: Start BFS at Vault
STATE 0: queue=[0] order=[] dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000]
STEP 1: Expand Vault; discovered [Bank, Market]
STATE 1: queue=[1, 2] order=[0] dist=[0, 1, 1, 1000000000, 1000000000, 1000000000]
STEP 2: Expand Bank; discovered [Docks]
STATE 2: queue=[2, 3] order=[0, 1] dist=[0, 1, 1, 2, 1000000000, 1000000000]
STEP 3: Expand Market; discovered []
STATE 3: queue=[3] order=[0, 1, 2] dist=[0, 1, 1, 2, 1000000000, 1000000000]
STEP 4: Expand Docks; discovered [Airfield]
STATE 4: queue=[4] order=[0, 1, 2, 3] dist=[0, 1, 1, 2, 3, 1000000000]
STEP 5: Expand Airfield; discovered []
STATE 5: queue=[] order=[0, 1, 2, 3, 4] dist=[0, 1, 1, 2, 3, 1000000000]

### FINAL OUTPUT

```text
order=[0, 1, 2, 3, 4]
dist=[0, 1, 1, 2, 3, 1000000000]

```
### VERIFICATION

```text
[PASS] source vertex is valid
[PASS] parent arrays match vertex count
[PASS] traversal visits each reachable vertex once
[PASS] traversal begins at source
[PASS] parent links are real traversal edges
[PASS] parents appear before children
[PASS] BFS order follows nondecreasing shortest layers
```

## DFS

### INITIAL GRAPH + INPUT

```text
Input: DFS from vertex 0
Vertices (6):
  0: Vault
  1: Bank
  2: Market
  3: Docks
  4: Airfield
  5: Island
Edges (5):
  0: Vault -- Bank, weight=1, capacity=0
  1: Vault -- Market, weight=1, capacity=0
  2: Bank -- Docks, weight=1, capacity=0
  3: Market -- Docks, weight=1, capacity=0
  4: Docks -- Airfield, weight=1, capacity=0
```

STEP 0: Start DFS at Vault
STATE 0: stack=[0] order=[0] disc=[1, -1, -1, -1, -1, -1] fin=[-1, -1, -1, -1, -1, -1]
STEP 1: Enter Bank from Vault via edge 0
STATE 1: stack=[0, 1] order=[0, 1] disc=[1, 2, -1, -1, -1, -1] fin=[-1, -1, -1, -1, -1, -1]
STEP 2: Enter Docks from Bank via edge 2
STATE 2: stack=[0, 1, 3] order=[0, 1, 3] disc=[1, 2, -1, 3, -1, -1] fin=[-1, -1, -1, -1, -1, -1]
STEP 3: Enter Market from Docks via edge 3
STATE 3: stack=[0, 1, 3, 2] order=[0, 1, 3, 2] disc=[1, 2, 4, 3, -1, -1] fin=[-1, -1, -1, -1, -1, -1]
STEP 4: Backtrack from Market
STATE 4: stack=[0, 1, 3] order=[0, 1, 3, 2] disc=[1, 2, 4, 3, -1, -1] fin=[-1, -1, 5, -1, -1, -1]
STEP 5: Enter Airfield from Docks via edge 4
STATE 5: stack=[0, 1, 3, 4] order=[0, 1, 3, 2, 4] disc=[1, 2, 4, 3, 6, -1] fin=[-1, -1, 5, -1, -1, -1]
STEP 6: Backtrack from Airfield
STATE 6: stack=[0, 1, 3] order=[0, 1, 3, 2, 4] disc=[1, 2, 4, 3, 6, -1] fin=[-1, -1, 5, -1, 7, -1]
STEP 7: Backtrack from Docks
STATE 7: stack=[0, 1] order=[0, 1, 3, 2, 4] disc=[1, 2, 4, 3, 6, -1] fin=[-1, -1, 5, 8, 7, -1]
STEP 8: Backtrack from Bank
STATE 8: stack=[0] order=[0, 1, 3, 2, 4] disc=[1, 2, 4, 3, 6, -1] fin=[-1, 9, 5, 8, 7, -1]
STEP 9: Backtrack from Vault
STATE 9: stack=[] order=[0, 1, 3, 2, 4] disc=[1, 2, 4, 3, 6, -1] fin=[10, 9, 5, 8, 7, -1]

### FINAL OUTPUT

```text
order=[0, 1, 3, 2, 4]
parent=[-1, 0, 3, 1, 3, -1]

```
### VERIFICATION

```text
[PASS] source vertex is valid
[PASS] parent arrays match vertex count
[PASS] traversal visits each reachable vertex once
[PASS] traversal begins at source
[PASS] parent links are real traversal edges
[PASS] parents appear before children
[PASS] DFS non-tree edges join ancestor and descendant
```

## Connected components

### INITIAL GRAPH + INPUT

```text
Input: Undirected graph; classify every vertex
Vertices (5):
  0: Vault
  1: Bank
  2: Market
  3: Docks
  4: Airfield
Edges (4):
  0: Vault -- Bank, weight=1, capacity=0
  1: Bank -- Market, weight=1, capacity=0
  2: Market -- Vault, weight=1, capacity=0
  3: Docks -- Airfield, weight=1, capacity=0
```

STEP 0: Start component 0 at Vault
STEP 1: Visit Vault in component 0
STEP 2: Visit Bank in component 0
STEP 3: Visit Market in component 0
STEP 4: Start component 1 at Docks
STEP 5: Visit Docks in component 1
STEP 6: Visit Airfield in component 1

### FINAL OUTPUT

```text
count=2
labels=[0, 0, 0, 1, 1]

```
### VERIFICATION

```text
[PASS] component array matches vertex count
[PASS] component ids are in range
[PASS] component labels match graph connectivity
```

## Undirected cycle detection

### INITIAL GRAPH + INPUT

```text
Input: Search for a cycle in every component
Vertices (5):
  0: Vault
  1: Bank
  2: Market
  3: Docks
  4: Airfield
Edges (4):
  0: Vault -- Bank, weight=1, capacity=0
  1: Bank -- Market, weight=1, capacity=0
  2: Market -- Vault, weight=1, capacity=0
  3: Docks -- Airfield, weight=1, capacity=0
```

STEP 0: Start cycle search at Vault
STEP 1: Cycle found using edge 2

### FINAL OUTPUT

```text
found=true
vertices=[0, 1, 2, 0]

```
### VERIFICATION

```text
[PASS] cycle graph is undirected
[PASS] cycle certificate is closed and uses graph edges
```

## Dijkstra

### INITIAL GRAPH + INPUT

```text
Input: source=Vault (vertex 0)
Vertices (7):
  0: Vault
  1: Bank
  2: Metro
  3: Park
  4: Mall
  5: Docks
  6: Air
Edges (10):
  0: Vault -- Bank, weight=5, capacity=0
  1: Vault -- Metro, weight=4, capacity=0
  2: Metro -- Bank, weight=2, capacity=0
  3: Bank -- Park, weight=1, capacity=0
  4: Metro -- Park, weight=4, capacity=0
  5: Bank -- Mall, weight=4, capacity=0
  6: Park -- Mall, weight=2, capacity=0
  7: Park -- Docks, weight=6, capacity=0
  8: Mall -- Air, weight=9, capacity=0
  9: Docks -- Air, weight=3, capacity=0
```

STEP 0: Start Dijkstra at Vault
STATE 0: dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] settled=[0, 0, 0, 0, 0, 0, 0] order=[] heap=[(0,0,0)]
STEP 1: Settle Vault at distance 0; relaxed edges [0, 1]
STATE 1: dist=[0, 5, 4, 1000000000, 1000000000, 1000000000, 1000000000] settled=[1, 0, 0, 0, 0, 0, 0] order=[0] heap=[(4,2,0), (5,1,0)]
STEP 2: Settle Metro at distance 4; relaxed edges [4]
STATE 2: dist=[0, 5, 4, 8, 1000000000, 1000000000, 1000000000] settled=[1, 0, 1, 0, 0, 0, 0] order=[0, 2] heap=[(5,1,0), (8,3,0)]
STEP 3: Settle Bank at distance 5; relaxed edges [3, 5]
STATE 3: dist=[0, 5, 4, 6, 9, 1000000000, 1000000000] settled=[1, 1, 1, 0, 0, 0, 0] order=[0, 2, 1] heap=[(6,3,0), (8,3,0), (9,4,0)]
STEP 4: Settle Park at distance 6; relaxed edges [6, 7]
STATE 4: dist=[0, 5, 4, 6, 8, 12, 1000000000] settled=[1, 1, 1, 1, 0, 0, 0] order=[0, 2, 1, 3] heap=[(8,3,0), (9,4,0), (8,4,0), (12,5,0)]
STEP 5: Settle Mall at distance 8; relaxed edges [8]
STATE 5: dist=[0, 5, 4, 6, 8, 12, 17] settled=[1, 1, 1, 1, 1, 0, 0] order=[0, 2, 1, 3, 4] heap=[(9,4,0), (12,5,0), (17,6,0)]
STEP 6: Settle Docks at distance 12; relaxed edges [9]
STATE 6: dist=[0, 5, 4, 6, 8, 12, 15] settled=[1, 1, 1, 1, 1, 1, 0] order=[0, 2, 1, 3, 4, 5] heap=[(15,6,0), (17,6,0)]
STEP 7: Settle Air at distance 15; relaxed edges []
STATE 7: dist=[0, 5, 4, 6, 8, 12, 15] settled=[1, 1, 1, 1, 1, 1, 1] order=[0, 2, 1, 3, 4, 5, 6] heap=[(17,6,0)]

### FINAL OUTPUT

```text
ok=true
dist=[0, 5, 4, 6, 8, 12, 15]
parent=[-1, 0, 0, 1, 3, 3, 5]

```
### VERIFICATION

```text
[PASS] source vertex is valid
[PASS] distance and parent arrays match vertex count
[PASS] source distance and parent are correct
[PASS] finite distances match source reachability
[PASS] parent paths are valid and equal reported distances
[PASS] all edge relaxation inequalities hold
```

## Bellman-Ford - no reachable negative cycle

### INITIAL GRAPH + INPUT

```text
Input: source=Vault (vertex 0); includes an unreachable negative cycle
Vertices (8):
  0: Vault
  1: Bank
  2: Metro
  3: Park
  4: Docks
  5: Air
  6: Ruins
  7: Isle
Edges (9):
  0: Metro -> Docks, weight=-1, capacity=0
  1: Vault -> Metro, weight=1, capacity=0
  2: Docks -> Air, weight=-1, capacity=0
  3: Metro -> Park, weight=1, capacity=0
  4: Bank -> Park, weight=1, capacity=0
  5: Vault -> Bank, weight=3, capacity=0
  6: Bank -> Docks, weight=2, capacity=0
  7: Ruins -> Isle, weight=-3, capacity=0
  8: Isle -> Ruins, weight=1, capacity=0
```

STEP 0: Start Bellman-Ford at Vault
STATE 0: pass=1 next=0 arc=0:2->4(-1) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0
STEP 1: Skip 1 arc with unreachable source
STATE 1: pass=1 next=1 arc=1:0->2(1) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0
STEP 2: Relax arc 1: Vault -> Metro (weight 1)
STATE 2: pass=1 next=2 arc=2:4->5(-1) dist=[0, 1000000000, 1, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 3: Skip 1 arc with unreachable source
STATE 3: pass=1 next=3 arc=3:2->3(1) dist=[0, 1000000000, 1, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 4: Relax arc 3: Metro -> Park (weight 1)
STATE 4: pass=1 next=4 arc=4:1->3(1) dist=[0, 1000000000, 1, 2, 1000000000, 1000000000, 1000000000, 1000000000] changes=2 negCycle=0
STEP 5: Skip 1 arc with unreachable source
STATE 5: pass=1 next=5 arc=5:0->1(3) dist=[0, 1000000000, 1, 2, 1000000000, 1000000000, 1000000000, 1000000000] changes=2 negCycle=0
STEP 6: Relax arc 5: Vault -> Bank (weight 3)
STATE 6: pass=1 next=6 arc=6:1->4(2) dist=[0, 3, 1, 2, 1000000000, 1000000000, 1000000000, 1000000000] changes=3 negCycle=0
STEP 7: Relax arc 6: Bank -> Docks (weight 2)
STATE 7: pass=1 next=7 arc=7:6->7(-3) dist=[0, 3, 1, 2, 5, 1000000000, 1000000000, 1000000000] changes=4 negCycle=0
STEP 8: Skip 2 arcs with unreachable source
STATE 8: pass=2 next=0 arc=0:2->4(-1) dist=[0, 3, 1, 2, 5, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0
STEP 9: Relax arc 0: Metro -> Docks (weight -1)
STATE 9: pass=2 next=1 arc=1:0->2(1) dist=[0, 3, 1, 2, 0, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 10: Keep arc 1: Vault -> Metro (weight 1)
STATE 10: pass=2 next=2 arc=2:4->5(-1) dist=[0, 3, 1, 2, 0, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 11: Relax arc 2: Docks -> Air (weight -1)
STATE 11: pass=2 next=3 arc=3:2->3(1) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 12: Keep arc 3: Metro -> Park (weight 1)
STATE 12: pass=2 next=4 arc=4:1->3(1) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 13: Keep arc 4: Bank -> Park (weight 1)
STATE 13: pass=2 next=5 arc=5:0->1(3) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 14: Keep arc 5: Vault -> Bank (weight 3)
STATE 14: pass=2 next=6 arc=6:1->4(2) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 15: Keep arc 6: Bank -> Docks (weight 2)
STATE 15: pass=2 next=7 arc=7:6->7(-3) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 16: Skip 2 arcs with unreachable source
STATE 16: pass=3 next=0 arc=0:2->4(-1) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 17: Keep arc 0: Metro -> Docks (weight -1)
STATE 17: pass=3 next=1 arc=1:0->2(1) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 18: Keep arc 1: Vault -> Metro (weight 1)
STATE 18: pass=3 next=2 arc=2:4->5(-1) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 19: Keep arc 2: Docks -> Air (weight -1)
STATE 19: pass=3 next=3 arc=3:2->3(1) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 20: Keep arc 3: Metro -> Park (weight 1)
STATE 20: pass=3 next=4 arc=4:1->3(1) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 21: Keep arc 4: Bank -> Park (weight 1)
STATE 21: pass=3 next=5 arc=5:0->1(3) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 22: Keep arc 5: Vault -> Bank (weight 3)
STATE 22: pass=3 next=6 arc=6:1->4(2) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 23: Keep arc 6: Bank -> Docks (weight 2)
STATE 23: pass=3 next=7 arc=7:6->7(-3) dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 24: Skip 2 arcs with unreachable source; Pass 3 made no changes; Bellman-Ford finished
STATE 24: pass=3 next=9 arc=none dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0

### FINAL OUTPUT

```text
dist=[0, 3, 1, 2, 0, -1, 1000000000, 1000000000]
negativeCycle=false

```
### VERIFICATION

```text
[PASS] source vertex is valid
[PASS] distance and parent arrays match vertex count
[PASS] source distance and parent are correct
[PASS] finite distances match source reachability
[PASS] parent paths are valid and equal reported distances
[PASS] all edge relaxation inequalities hold
```

## Bellman-Ford - reachable negative cycle

### INITIAL GRAPH + INPUT

```text
Input: source=Vault (vertex 0); Docks->Bank rebate added
Vertices (8):
  0: Vault
  1: Bank
  2: Metro
  3: Park
  4: Docks
  5: Air
  6: Ruins
  7: Isle
Edges (10):
  0: Metro -> Docks, weight=-1, capacity=0
  1: Vault -> Metro, weight=1, capacity=0
  2: Docks -> Air, weight=-1, capacity=0
  3: Metro -> Park, weight=1, capacity=0
  4: Bank -> Park, weight=1, capacity=0
  5: Vault -> Bank, weight=3, capacity=0
  6: Bank -> Docks, weight=2, capacity=0
  7: Ruins -> Isle, weight=-3, capacity=0
  8: Isle -> Ruins, weight=1, capacity=0
  9: Docks -> Bank, weight=-6, capacity=0
```

STEP 0: Start Bellman-Ford at Vault
STATE 0: pass=1 next=0 arc=0:2->4(-1) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0
STEP 1: Skip 1 arc with unreachable source
STATE 1: pass=1 next=1 arc=1:0->2(1) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0
STEP 2: Relax arc 1: Vault -> Metro (weight 1)
STATE 2: pass=1 next=2 arc=2:4->5(-1) dist=[0, 1000000000, 1, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 3: Skip 1 arc with unreachable source
STATE 3: pass=1 next=3 arc=3:2->3(1) dist=[0, 1000000000, 1, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 4: Relax arc 3: Metro -> Park (weight 1)
STATE 4: pass=1 next=4 arc=4:1->3(1) dist=[0, 1000000000, 1, 2, 1000000000, 1000000000, 1000000000, 1000000000] changes=2 negCycle=0
STEP 5: Skip 1 arc with unreachable source
STATE 5: pass=1 next=5 arc=5:0->1(3) dist=[0, 1000000000, 1, 2, 1000000000, 1000000000, 1000000000, 1000000000] changes=2 negCycle=0
STEP 6: Relax arc 5: Vault -> Bank (weight 3)
STATE 6: pass=1 next=6 arc=6:1->4(2) dist=[0, 3, 1, 2, 1000000000, 1000000000, 1000000000, 1000000000] changes=3 negCycle=0
STEP 7: Relax arc 6: Bank -> Docks (weight 2)
STATE 7: pass=1 next=7 arc=7:6->7(-3) dist=[0, 3, 1, 2, 5, 1000000000, 1000000000, 1000000000] changes=4 negCycle=0
STEP 8: Skip 2 arcs with unreachable source
STATE 8: pass=1 next=9 arc=9:4->1(-6) dist=[0, 3, 1, 2, 5, 1000000000, 1000000000, 1000000000] changes=4 negCycle=0
STEP 9: Relax arc 9: Docks -> Bank (weight -6)
STATE 9: pass=2 next=0 arc=0:2->4(-1) dist=[0, -1, 1, 2, 5, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0
STEP 10: Relax arc 0: Metro -> Docks (weight -1)
STATE 10: pass=2 next=1 arc=1:0->2(1) dist=[0, -1, 1, 2, 0, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 11: Keep arc 1: Vault -> Metro (weight 1)
STATE 11: pass=2 next=2 arc=2:4->5(-1) dist=[0, -1, 1, 2, 0, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 12: Relax arc 2: Docks -> Air (weight -1)
STATE 12: pass=2 next=3 arc=3:2->3(1) dist=[0, -1, 1, 2, 0, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 13: Keep arc 3: Metro -> Park (weight 1)
STATE 13: pass=2 next=4 arc=4:1->3(1) dist=[0, -1, 1, 2, 0, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 14: Relax arc 4: Bank -> Park (weight 1)
STATE 14: pass=2 next=5 arc=5:0->1(3) dist=[0, -1, 1, 0, 0, -1, 1000000000, 1000000000] changes=3 negCycle=0
STEP 15: Keep arc 5: Vault -> Bank (weight 3)
STATE 15: pass=2 next=6 arc=6:1->4(2) dist=[0, -1, 1, 0, 0, -1, 1000000000, 1000000000] changes=3 negCycle=0
STEP 16: Keep arc 6: Bank -> Docks (weight 2)
STATE 16: pass=2 next=7 arc=7:6->7(-3) dist=[0, -1, 1, 0, 0, -1, 1000000000, 1000000000] changes=3 negCycle=0
STEP 17: Skip 2 arcs with unreachable source
STATE 17: pass=2 next=9 arc=9:4->1(-6) dist=[0, -1, 1, 0, 0, -1, 1000000000, 1000000000] changes=3 negCycle=0
STEP 18: Relax arc 9: Docks -> Bank (weight -6)
STATE 18: pass=3 next=0 arc=0:2->4(-1) dist=[0, -6, 1, 0, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 19: Keep arc 0: Metro -> Docks (weight -1)
STATE 19: pass=3 next=1 arc=1:0->2(1) dist=[0, -6, 1, 0, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 20: Keep arc 1: Vault -> Metro (weight 1)
STATE 20: pass=3 next=2 arc=2:4->5(-1) dist=[0, -6, 1, 0, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 21: Keep arc 2: Docks -> Air (weight -1)
STATE 21: pass=3 next=3 arc=3:2->3(1) dist=[0, -6, 1, 0, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 22: Keep arc 3: Metro -> Park (weight 1)
STATE 22: pass=3 next=4 arc=4:1->3(1) dist=[0, -6, 1, 0, 0, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 23: Relax arc 4: Bank -> Park (weight 1)
STATE 23: pass=3 next=5 arc=5:0->1(3) dist=[0, -6, 1, -5, 0, -1, 1000000000, 1000000000] changes=1 negCycle=0
STEP 24: Keep arc 5: Vault -> Bank (weight 3)
STATE 24: pass=3 next=6 arc=6:1->4(2) dist=[0, -6, 1, -5, 0, -1, 1000000000, 1000000000] changes=1 negCycle=0
STEP 25: Relax arc 6: Bank -> Docks (weight 2)
STATE 25: pass=3 next=7 arc=7:6->7(-3) dist=[0, -6, 1, -5, -4, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 26: Skip 2 arcs with unreachable source
STATE 26: pass=3 next=9 arc=9:4->1(-6) dist=[0, -6, 1, -5, -4, -1, 1000000000, 1000000000] changes=2 negCycle=0
STEP 27: Relax arc 9: Docks -> Bank (weight -6)
STATE 27: pass=4 next=0 arc=0:2->4(-1) dist=[0, -10, 1, -5, -4, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 28: Keep arc 0: Metro -> Docks (weight -1)
STATE 28: pass=4 next=1 arc=1:0->2(1) dist=[0, -10, 1, -5, -4, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 29: Keep arc 1: Vault -> Metro (weight 1)
STATE 29: pass=4 next=2 arc=2:4->5(-1) dist=[0, -10, 1, -5, -4, -1, 1000000000, 1000000000] changes=0 negCycle=0
STEP 30: Relax arc 2: Docks -> Air (weight -1)
STATE 30: pass=4 next=3 arc=3:2->3(1) dist=[0, -10, 1, -5, -4, -5, 1000000000, 1000000000] changes=1 negCycle=0
STEP 31: Keep arc 3: Metro -> Park (weight 1)
STATE 31: pass=4 next=4 arc=4:1->3(1) dist=[0, -10, 1, -5, -4, -5, 1000000000, 1000000000] changes=1 negCycle=0
STEP 32: Relax arc 4: Bank -> Park (weight 1)
STATE 32: pass=4 next=5 arc=5:0->1(3) dist=[0, -10, 1, -9, -4, -5, 1000000000, 1000000000] changes=2 negCycle=0
STEP 33: Keep arc 5: Vault -> Bank (weight 3)
STATE 33: pass=4 next=6 arc=6:1->4(2) dist=[0, -10, 1, -9, -4, -5, 1000000000, 1000000000] changes=2 negCycle=0
STEP 34: Relax arc 6: Bank -> Docks (weight 2)
STATE 34: pass=4 next=7 arc=7:6->7(-3) dist=[0, -10, 1, -9, -8, -5, 1000000000, 1000000000] changes=3 negCycle=0
STEP 35: Skip 2 arcs with unreachable source
STATE 35: pass=4 next=9 arc=9:4->1(-6) dist=[0, -10, 1, -9, -8, -5, 1000000000, 1000000000] changes=3 negCycle=0
STEP 36: Relax arc 9: Docks -> Bank (weight -6)
STATE 36: pass=5 next=0 arc=0:2->4(-1) dist=[0, -14, 1, -9, -8, -5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 37: Keep arc 0: Metro -> Docks (weight -1)
STATE 37: pass=5 next=1 arc=1:0->2(1) dist=[0, -14, 1, -9, -8, -5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 38: Keep arc 1: Vault -> Metro (weight 1)
STATE 38: pass=5 next=2 arc=2:4->5(-1) dist=[0, -14, 1, -9, -8, -5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 39: Relax arc 2: Docks -> Air (weight -1)
STATE 39: pass=5 next=3 arc=3:2->3(1) dist=[0, -14, 1, -9, -8, -9, 1000000000, 1000000000] changes=1 negCycle=0
STEP 40: Keep arc 3: Metro -> Park (weight 1)
STATE 40: pass=5 next=4 arc=4:1->3(1) dist=[0, -14, 1, -9, -8, -9, 1000000000, 1000000000] changes=1 negCycle=0
STEP 41: Relax arc 4: Bank -> Park (weight 1)
STATE 41: pass=5 next=5 arc=5:0->1(3) dist=[0, -14, 1, -13, -8, -9, 1000000000, 1000000000] changes=2 negCycle=0
STEP 42: Keep arc 5: Vault -> Bank (weight 3)
STATE 42: pass=5 next=6 arc=6:1->4(2) dist=[0, -14, 1, -13, -8, -9, 1000000000, 1000000000] changes=2 negCycle=0
STEP 43: Relax arc 6: Bank -> Docks (weight 2)
STATE 43: pass=5 next=7 arc=7:6->7(-3) dist=[0, -14, 1, -13, -12, -9, 1000000000, 1000000000] changes=3 negCycle=0
STEP 44: Skip 2 arcs with unreachable source
STATE 44: pass=5 next=9 arc=9:4->1(-6) dist=[0, -14, 1, -13, -12, -9, 1000000000, 1000000000] changes=3 negCycle=0
STEP 45: Relax arc 9: Docks -> Bank (weight -6)
STATE 45: pass=6 next=0 arc=0:2->4(-1) dist=[0, -18, 1, -13, -12, -9, 1000000000, 1000000000] changes=0 negCycle=0
STEP 46: Keep arc 0: Metro -> Docks (weight -1)
STATE 46: pass=6 next=1 arc=1:0->2(1) dist=[0, -18, 1, -13, -12, -9, 1000000000, 1000000000] changes=0 negCycle=0
STEP 47: Keep arc 1: Vault -> Metro (weight 1)
STATE 47: pass=6 next=2 arc=2:4->5(-1) dist=[0, -18, 1, -13, -12, -9, 1000000000, 1000000000] changes=0 negCycle=0
STEP 48: Relax arc 2: Docks -> Air (weight -1)
STATE 48: pass=6 next=3 arc=3:2->3(1) dist=[0, -18, 1, -13, -12, -13, 1000000000, 1000000000] changes=1 negCycle=0
STEP 49: Keep arc 3: Metro -> Park (weight 1)
STATE 49: pass=6 next=4 arc=4:1->3(1) dist=[0, -18, 1, -13, -12, -13, 1000000000, 1000000000] changes=1 negCycle=0
STEP 50: Relax arc 4: Bank -> Park (weight 1)
STATE 50: pass=6 next=5 arc=5:0->1(3) dist=[0, -18, 1, -17, -12, -13, 1000000000, 1000000000] changes=2 negCycle=0
STEP 51: Keep arc 5: Vault -> Bank (weight 3)
STATE 51: pass=6 next=6 arc=6:1->4(2) dist=[0, -18, 1, -17, -12, -13, 1000000000, 1000000000] changes=2 negCycle=0
STEP 52: Relax arc 6: Bank -> Docks (weight 2)
STATE 52: pass=6 next=7 arc=7:6->7(-3) dist=[0, -18, 1, -17, -16, -13, 1000000000, 1000000000] changes=3 negCycle=0
STEP 53: Skip 2 arcs with unreachable source
STATE 53: pass=6 next=9 arc=9:4->1(-6) dist=[0, -18, 1, -17, -16, -13, 1000000000, 1000000000] changes=3 negCycle=0
STEP 54: Relax arc 9: Docks -> Bank (weight -6)
STATE 54: pass=7 next=0 arc=0:2->4(-1) dist=[0, -22, 1, -17, -16, -13, 1000000000, 1000000000] changes=0 negCycle=0
STEP 55: Keep arc 0: Metro -> Docks (weight -1)
STATE 55: pass=7 next=1 arc=1:0->2(1) dist=[0, -22, 1, -17, -16, -13, 1000000000, 1000000000] changes=0 negCycle=0
STEP 56: Keep arc 1: Vault -> Metro (weight 1)
STATE 56: pass=7 next=2 arc=2:4->5(-1) dist=[0, -22, 1, -17, -16, -13, 1000000000, 1000000000] changes=0 negCycle=0
STEP 57: Relax arc 2: Docks -> Air (weight -1)
STATE 57: pass=7 next=3 arc=3:2->3(1) dist=[0, -22, 1, -17, -16, -17, 1000000000, 1000000000] changes=1 negCycle=0
STEP 58: Keep arc 3: Metro -> Park (weight 1)
STATE 58: pass=7 next=4 arc=4:1->3(1) dist=[0, -22, 1, -17, -16, -17, 1000000000, 1000000000] changes=1 negCycle=0
STEP 59: Relax arc 4: Bank -> Park (weight 1)
STATE 59: pass=7 next=5 arc=5:0->1(3) dist=[0, -22, 1, -21, -16, -17, 1000000000, 1000000000] changes=2 negCycle=0
STEP 60: Keep arc 5: Vault -> Bank (weight 3)
STATE 60: pass=7 next=6 arc=6:1->4(2) dist=[0, -22, 1, -21, -16, -17, 1000000000, 1000000000] changes=2 negCycle=0
STEP 61: Relax arc 6: Bank -> Docks (weight 2)
STATE 61: pass=7 next=7 arc=7:6->7(-3) dist=[0, -22, 1, -21, -20, -17, 1000000000, 1000000000] changes=3 negCycle=0
STEP 62: Skip 2 arcs with unreachable source
STATE 62: pass=7 next=9 arc=9:4->1(-6) dist=[0, -22, 1, -21, -20, -17, 1000000000, 1000000000] changes=3 negCycle=0
STEP 63: Relax arc 9: Docks -> Bank (weight -6)
STATE 63: pass=8 next=0 arc=0:2->4(-1) dist=[0, -26, 1, -21, -20, -17, 1000000000, 1000000000] changes=0 negCycle=0
STEP 64: Keep arc 0: Metro -> Docks (weight -1)
STATE 64: pass=8 next=1 arc=1:0->2(1) dist=[0, -26, 1, -21, -20, -17, 1000000000, 1000000000] changes=0 negCycle=0
STEP 65: Keep arc 1: Vault -> Metro (weight 1)
STATE 65: pass=8 next=2 arc=2:4->5(-1) dist=[0, -26, 1, -21, -20, -17, 1000000000, 1000000000] changes=0 negCycle=0
STEP 66: Relax arc 2: Docks -> Air (weight -1)
STATE 66: pass=8 next=3 arc=3:2->3(1) dist=[0, -26, 1, -21, -20, -21, 1000000000, 1000000000] changes=1 negCycle=0
STEP 67: Keep arc 3: Metro -> Park (weight 1)
STATE 67: pass=8 next=4 arc=4:1->3(1) dist=[0, -26, 1, -21, -20, -21, 1000000000, 1000000000] changes=1 negCycle=0
STEP 68: Relax arc 4: Bank -> Park (weight 1)
STATE 68: pass=8 next=5 arc=5:0->1(3) dist=[0, -26, 1, -25, -20, -21, 1000000000, 1000000000] changes=2 negCycle=0
STEP 69: Keep arc 5: Vault -> Bank (weight 3)
STATE 69: pass=8 next=6 arc=6:1->4(2) dist=[0, -26, 1, -25, -20, -21, 1000000000, 1000000000] changes=2 negCycle=0
STEP 70: Relax arc 6: Bank -> Docks (weight 2)
STATE 70: pass=8 next=7 arc=7:6->7(-3) dist=[0, -26, 1, -25, -24, -21, 1000000000, 1000000000] changes=3 negCycle=0
STEP 71: Skip 2 arcs with unreachable source
STATE 71: pass=8 next=9 arc=9:4->1(-6) dist=[0, -26, 1, -25, -24, -21, 1000000000, 1000000000] changes=3 negCycle=0
STEP 72: Reachable negative cycle detected
STATE 72: pass=8 next=10 arc=none dist=[0, -30, 1, -25, -24, -21, 1000000000, 1000000000] changes=4 negCycle=1

### FINAL OUTPUT

```text
negativeCycle=true
cycle=[1, 4, 1]

```
### VERIFICATION

```text
[PASS] negative-cycle graph is directed
[PASS] cycle is a valid directed closed walk
[PASS] cycle has negative total weight - cycle weight -4
[PASS] negative cycle is reachable from source
```

## Kruskal

### INITIAL GRAPH + INPUT

```text
Input: Minimum spanning tree for all districts
Vertices (7):
  0: Vault
  1: Bank
  2: Metro
  3: Park
  4: Mall
  5: Docks
  6: Air
Edges (12):
  0: Vault -- Bank, weight=13, capacity=0
  1: Vault -- Metro, weight=19, capacity=0
  2: Bank -- Metro, weight=12, capacity=0
  3: Bank -- Park, weight=14, capacity=0
  4: Metro -- Park, weight=8, capacity=0
  5: Bank -- Mall, weight=15, capacity=0
  6: Park -- Mall, weight=6, capacity=0
  7: Park -- Docks, weight=11, capacity=0
  8: Metro -- Docks, weight=1, capacity=0
  9: Mall -- Air, weight=5, capacity=0
  10: Docks -- Air, weight=10, capacity=0
  11: Park -- Air, weight=3, capacity=0
```

STEP 0: Initialize Kruskal with 12 edges
STATE 0: accepted=[] weight=0 components=7 status=[0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
STEP 1: Accept edge 8 (Metro-Docks, weight 1)
STATE 1: accepted=[8] weight=1 components=6 status=[0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0]
STEP 2: Accept edge 11 (Park-Air, weight 3)
STATE 2: accepted=[8, 11] weight=4 components=5 status=[0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1]
STEP 3: Accept edge 9 (Mall-Air, weight 5)
STATE 3: accepted=[8, 11, 9] weight=9 components=4 status=[0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1]
STEP 4: Reject edge 6 (Park-Mall, weight 6)
STATE 4: accepted=[8, 11, 9] weight=9 components=4 status=[0, 0, 0, 0, 0, 0, 2, 0, 1, 1, 0, 1]
STEP 5: Accept edge 4 (Metro-Park, weight 8)
STATE 5: accepted=[8, 11, 9, 4] weight=17 components=3 status=[0, 0, 0, 0, 1, 0, 2, 0, 1, 1, 0, 1]
STEP 6: Reject edge 10 (Docks-Air, weight 10)
STATE 6: accepted=[8, 11, 9, 4] weight=17 components=3 status=[0, 0, 0, 0, 1, 0, 2, 0, 1, 1, 2, 1]
STEP 7: Reject edge 7 (Park-Docks, weight 11)
STATE 7: accepted=[8, 11, 9, 4] weight=17 components=3 status=[0, 0, 0, 0, 1, 0, 2, 2, 1, 1, 2, 1]
STEP 8: Accept edge 2 (Bank-Metro, weight 12)
STATE 8: accepted=[8, 11, 9, 4, 2] weight=29 components=2 status=[0, 0, 1, 0, 1, 0, 2, 2, 1, 1, 2, 1]
STEP 9: Accept edge 0 (Vault-Bank, weight 13)
STATE 9: accepted=[8, 11, 9, 4, 2, 0] weight=42 components=1 status=[1, 0, 1, 0, 1, 0, 2, 2, 1, 1, 2, 1]
STEP 10: Reject edge 3 (Bank-Park, weight 14)
STATE 10: accepted=[8, 11, 9, 4, 2, 0] weight=42 components=1 status=[1, 0, 1, 2, 1, 0, 2, 2, 1, 1, 2, 1]
STEP 11: Reject edge 5 (Bank-Mall, weight 15)
STATE 11: accepted=[8, 11, 9, 4, 2, 0] weight=42 components=1 status=[1, 0, 1, 2, 1, 2, 2, 2, 1, 1, 2, 1]
STEP 12: Reject edge 1 (Vault-Metro, weight 19)
STATE 12: accepted=[8, 11, 9, 4, 2, 0] weight=42 components=1 status=[1, 2, 1, 2, 1, 2, 2, 2, 1, 1, 2, 1]

### FINAL OUTPUT

```text
edges=[8, 11, 9, 4, 2, 0]
weight=42
spanning=true

```
### VERIFICATION

```text
[PASS] MST graph is undirected
[PASS] MST edges are valid and unique
[PASS] forest has V-components edges
[PASS] reported MST weight matches selected edges
[PASS] selected edges form a spanning forest
[PASS] graph is within the 16-edge brute-force bound
[PASS] forest weight is minimum by exhaustive edge subsets - minimum 42, candidate 42
```

## Prim

### INITIAL GRAPH + INPUT

```text
Input: Start at Vault (vertex 0)
Vertices (7):
  0: Vault
  1: Bank
  2: Metro
  3: Park
  4: Mall
  5: Docks
  6: Air
Edges (10):
  0: Vault -- Bank, weight=11, capacity=0
  1: Vault -- Metro, weight=18, capacity=0
  2: Bank -- Metro, weight=4, capacity=0
  3: Bank -- Park, weight=7, capacity=0
  4: Metro -- Park, weight=9, capacity=0
  5: Park -- Mall, weight=5, capacity=0
  6: Park -- Docks, weight=2, capacity=0
  7: Mall -- Air, weight=14, capacity=0
  8: Docks -- Air, weight=8, capacity=0
  9: Park -- Air, weight=20, capacity=0
```

STEP 0: Start Prim at Vault
STATE 0: tree=[] weight=0 inTree=[1, 0, 0, 0, 0, 0, 0] frontier=[0, 1]
STEP 1: Add edge 0 (Vault-Bank, weight 11)
STATE 1: tree=[0] weight=11 inTree=[1, 1, 0, 0, 0, 0, 0] frontier=[2, 3, 1]
STEP 2: Add edge 2 (Bank-Metro, weight 4)
STATE 2: tree=[0, 2] weight=15 inTree=[1, 1, 1, 0, 0, 0, 0] frontier=[3, 4]
STEP 3: Add edge 3 (Bank-Park, weight 7)
STATE 3: tree=[0, 2, 3] weight=22 inTree=[1, 1, 1, 1, 0, 0, 0] frontier=[6, 5, 9]
STEP 4: Add edge 6 (Park-Docks, weight 2)
STATE 4: tree=[0, 2, 3, 6] weight=24 inTree=[1, 1, 1, 1, 0, 1, 0] frontier=[5, 8, 9]
STEP 5: Add edge 5 (Park-Mall, weight 5)
STATE 5: tree=[0, 2, 3, 6, 5] weight=29 inTree=[1, 1, 1, 1, 1, 1, 0] frontier=[8, 7, 9]
STEP 6: Add edge 8 (Docks-Air, weight 8)
STATE 6: tree=[0, 2, 3, 6, 5, 8] weight=37 inTree=[1, 1, 1, 1, 1, 1, 1] frontier=[]

### FINAL OUTPUT

```text
edges=[0, 2, 3, 6, 5, 8]
weight=37
spanning=true

```
### VERIFICATION

```text
[PASS] MST graph is undirected
[PASS] MST edges are valid and unique
[PASS] forest has V-components edges
[PASS] reported MST weight matches selected edges
[PASS] selected edges form a spanning forest
[PASS] graph is within the 16-edge brute-force bound
[PASS] forest weight is minimum by exhaustive edge subsets - minimum 37, candidate 37
```

## Kahn topological sort - DAG

### INITIAL GRAPH + INPUT

```text
Input: Remove every zero-indegree vertex
Vertices (4):
  0: Plan
  1: Scout
  2: Crew
  3: Escape
Edges (4):
  0: Plan -> Scout, weight=1, capacity=0
  1: Plan -> Crew, weight=1, capacity=0
  2: Scout -> Escape, weight=1, capacity=0
  3: Crew -> Escape, weight=1, capacity=0
```

STEP 0: Initialize Kahn with 1 available vertices
STATE 0: ready=[0] order=[] indegree=[0, 1, 1, 2] removed=[0, 0, 0, 0]
STEP 1: Take Plan
STATE 1: ready=[1, 2] order=[0] indegree=[0, 0, 0, 2] removed=[1, 0, 0, 0]
STEP 2: Take Scout
STATE 2: ready=[2] order=[0, 1] indegree=[0, 0, 0, 1] removed=[1, 1, 0, 0]
STEP 3: Take Crew
STATE 3: ready=[3] order=[0, 1, 2] indegree=[0, 0, 0, 0] removed=[1, 1, 1, 0]
STEP 4: Take Escape
STATE 4: ready=[] order=[0, 1, 2, 3] indegree=[0, 0, 0, 0] removed=[1, 1, 1, 1]

### FINAL OUTPUT

```text
ok=true
order=[0, 1, 2, 3]

```
### VERIFICATION

```text
[PASS] topological-sort graph is directed
[PASS] topological order contains every vertex once
[PASS] every directed edge points forward in order
```

## Kahn topological sort - directed cycle

### INITIAL GRAPH + INPUT

```text
Input: DAG with an added Escape->Plan arc
Vertices (4):
  0: Plan
  1: Scout
  2: Crew
  3: Escape
Edges (5):
  0: Plan -> Scout, weight=1, capacity=0
  1: Plan -> Crew, weight=1, capacity=0
  2: Scout -> Escape, weight=1, capacity=0
  3: Crew -> Escape, weight=1, capacity=0
  4: Escape -> Plan, weight=1, capacity=0
```

STEP 0: Initialize Kahn with 0 available vertices
STATE 0: ready=[] order=[] indegree=[1, 1, 1, 2] removed=[0, 0, 0, 0]

### FINAL OUTPUT

```text
ok=false
remaining=[0, 1, 2, 3]
cycle=[0, 1, 3, 0]

```
### VERIFICATION

```text
[PASS] topological-sort graph is directed
[PASS] cycle certificate proves no topological order
```

## Bipartite check - even cycle

### INITIAL GRAPH + INPUT

```text
Input: Two-colour the crew network
Vertices (4):
  0: Crew0
  1: Crew1
  2: Crew2
  3: Crew3
Edges (4):
  0: Crew0 -- Crew1, weight=1, capacity=0
  1: Crew1 -- Crew2, weight=1, capacity=0
  2: Crew2 -- Crew3, weight=1, capacity=0
  3: Crew3 -- Crew0, weight=1, capacity=0
```

STEP 0: Start two-colouring at Crew0 with colour 0
STEP 1: Colour Crew1 with 1
STEP 2: Colour Crew3 with 1
STEP 3: Colour Crew2 with 0

### FINAL OUTPUT

```text
bipartite=true
colours=[0, 1, 0, 1]

```
### VERIFICATION

```text
[PASS] bipartite graph is undirected
[PASS] every vertex has one of two colours
[PASS] no edge joins equal colours
```

## Bipartite check - odd cycle

### INITIAL GRAPH + INPUT

```text
Input: Detect the conflict proving the crew graph is not bipartite
Vertices (3):
  0: Crew0
  1: Crew1
  2: Crew2
Edges (3):
  0: Crew0 -- Crew1, weight=1, capacity=0
  1: Crew1 -- Crew2, weight=1, capacity=0
  2: Crew2 -- Crew0, weight=1, capacity=0
```

STEP 0: Start two-colouring at Crew0 with colour 0
STEP 1: Colour Crew1 with 1
STEP 2: Colour Crew2 with 1
STEP 3: Conflict on edge 1 (Crew1-Crew2)

### FINAL OUTPUT

```text
bipartite=false
oddCycle=[1, 0, 2, 1]

```
### VERIFICATION

```text
[PASS] odd-cycle graph is undirected
[PASS] certificate is a valid odd cycle
```

## Bridges and articulation points

### INITIAL GRAPH + INPUT

```text
Input: Find streets and districts whose removal disconnects the network
Vertices (5):
  0: Vault
  1: Bank
  2: Market
  3: Docks
  4: Airfield
Edges (5):
  0: Vault -- Bank, weight=1, capacity=0
  1: Bank -- Market, weight=1, capacity=0
  2: Market -- Vault, weight=1, capacity=0
  3: Market -- Docks, weight=1, capacity=0
  4: Docks -- Airfield, weight=1, capacity=0
```

STEP 0: Initialize low-link search on 5 vertices
STATE 0: current=-1 stack=[] disc=[-1, -1, -1, -1, -1] low=[-1, -1, -1, -1, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 1: Discover root Vault: disc=1 low=1
STATE 1: current=0 stack=[0] disc=[1, -1, -1, -1, -1] low=[1, -1, -1, -1, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 2: Discover Bank from Vault via edge 0: disc=2 low=2
STATE 2: current=1 stack=[0, 1] disc=[1, 2, -1, -1, -1] low=[1, 2, -1, -1, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 3: Skip parent edge 0 at Bank
STATE 3: current=1 stack=[0, 1] disc=[1, 2, -1, -1, -1] low=[1, 2, -1, -1, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 4: Discover Market from Bank via edge 1: disc=3 low=3
STATE 4: current=2 stack=[0, 1, 2] disc=[1, 2, 3, -1, -1] low=[1, 2, 3, -1, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 5: Examine edge 2 from Market to Vault: low=1
STATE 5: current=2 stack=[0, 1, 2] disc=[1, 2, 3, -1, -1] low=[1, 2, 1, -1, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 6: Skip parent edge 1 at Market
STATE 6: current=2 stack=[0, 1, 2] disc=[1, 2, 3, -1, -1] low=[1, 2, 1, -1, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 7: Discover Docks from Market via edge 3: disc=4 low=4
STATE 7: current=3 stack=[0, 1, 2, 3] disc=[1, 2, 3, 4, -1] low=[1, 2, 1, 4, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 8: Skip parent edge 3 at Docks
STATE 8: current=3 stack=[0, 1, 2, 3] disc=[1, 2, 3, 4, -1] low=[1, 2, 1, 4, -1] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 9: Discover Airfield from Docks via edge 4: disc=5 low=5
STATE 9: current=4 stack=[0, 1, 2, 3, 4] disc=[1, 2, 3, 4, 5] low=[1, 2, 1, 4, 5] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 10: Skip parent edge 4 at Airfield
STATE 10: current=4 stack=[0, 1, 2, 3, 4] disc=[1, 2, 3, 4, 5] low=[1, 2, 1, 4, 5] bridges=[] articulation=[0, 0, 0, 0, 0]
STEP 11: Finish Airfield: disc=5 low=5
STATE 11: current=3 stack=[0, 1, 2, 3] disc=[1, 2, 3, 4, 5] low=[1, 2, 1, 4, 5] bridges=[4] articulation=[0, 0, 0, 1, 0]
STEP 12: Finish Docks: disc=4 low=4
STATE 12: current=2 stack=[0, 1, 2] disc=[1, 2, 3, 4, 5] low=[1, 2, 1, 4, 5] bridges=[4, 3] articulation=[0, 0, 1, 1, 0]
STEP 13: Finish Market: disc=3 low=1
STATE 13: current=1 stack=[0, 1] disc=[1, 2, 3, 4, 5] low=[1, 1, 1, 4, 5] bridges=[4, 3] articulation=[0, 0, 1, 1, 0]
STEP 14: Finish Bank: disc=2 low=1
STATE 14: current=0 stack=[0] disc=[1, 2, 3, 4, 5] low=[1, 1, 1, 4, 5] bridges=[4, 3] articulation=[0, 0, 1, 1, 0]
STEP 15: Examine edge 2 from Vault to Market: low=1
STATE 15: current=0 stack=[0] disc=[1, 2, 3, 4, 5] low=[1, 1, 1, 4, 5] bridges=[4, 3] articulation=[0, 0, 1, 1, 0]
STEP 16: Finish Vault: disc=1 low=1
STATE 16: current=-1 stack=[] disc=[1, 2, 3, 4, 5] low=[1, 1, 1, 4, 5] bridges=[4, 3] articulation=[0, 0, 1, 1, 0]

### FINAL OUTPUT

```text
bridges=[3, 4]
articulation=[2, 3]

```
### VERIFICATION

```text
[PASS] cut-analysis graph is undirected
[PASS] bridge set matches edge-removal component counts
[PASS] articulation set matches vertex-removal component counts
```

## Edmonds-Karp maximum flow

### INITIAL GRAPH + INPUT

```text
Input: source=Gate0, sink=Gate3
Vertices (4):
  0: Gate0
  1: Gate1
  2: Gate2
  3: Gate3
Edges (5):
  0: Gate0 -> Gate1, weight=1, capacity=3
  1: Gate0 -> Gate2, weight=1, capacity=2
  2: Gate1 -> Gate2, weight=1, capacity=1
  3: Gate1 -> Gate3, weight=1, capacity=2
  4: Gate2 -> Gate3, weight=1, capacity=3
```

STEP 0: Initialize Edmonds-Karp from Gate0 to Gate3
STATE 0: flow=0 augmentations=0 edges=[0/3, 0/2, 0/1, 0/2, 0/3] lastPath=[]
STEP 1: Augment by 2 along [Gate0, Gate1, Gate3]; flow=2
STATE 1: flow=2 augmentations=1 edges=[2/3, 0/2, 0/1, 2/2, 0/3] lastPath=[0, 1, 3]
STEP 2: Augment by 2 along [Gate0, Gate2, Gate3]; flow=4
STATE 2: flow=4 augmentations=2 edges=[2/3, 2/2, 0/1, 2/2, 2/3] lastPath=[0, 2, 3]
STEP 3: Augment by 1 along [Gate0, Gate1, Gate2, Gate3]; flow=5
STATE 3: flow=5 augmentations=3 edges=[3/3, 2/2, 1/1, 2/2, 3/3] lastPath=[0, 1, 2, 3]

### FINAL OUTPUT

```text
value=5
flow=[3, 2, 1, 2, 3]
sourceSide=[1, 0, 0, 0]
cutCapacity=5

```
### VERIFICATION

```text
[PASS] flow network is directed
[PASS] source and sink are valid and distinct
[PASS] flow and cut arrays have correct sizes
[PASS] every edge flow respects capacity
[PASS] flow conservation and value hold
[PASS] reported cut separates source and sink
[PASS] maximum-flow value equals reported cut capacity - flow 5, cut 5
[PASS] flow network is within the 12-vertex brute-force bound
[PASS] flow value equals brute-force minimum cut - flow 5, minimum cut 5
```

