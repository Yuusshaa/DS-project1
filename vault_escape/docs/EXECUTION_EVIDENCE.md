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
Vertices (6):
  0: Vault
  1: Bank
  2: Metro
  3: Docks
  4: Airfield
  5: Mall
Edges (10):
  0: Vault -- Bank, weight=9, capacity=0
  1: Vault -- Metro, weight=4, capacity=0
  2: Metro -- Bank, weight=3, capacity=0
  3: Bank -- Docks, weight=6, capacity=0
  4: Metro -- Docks, weight=9, capacity=0
  5: Docks -- Airfield, weight=5, capacity=0
  6: Bank -- Mall, weight=2, capacity=0
  7: Mall -- Airfield, weight=6, capacity=0
  8: Metro -- Mall, weight=8, capacity=0
  9: Vault -- Docks, weight=15, capacity=0
```

STEP 0: Start Dijkstra at Vault
STATE 0: dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] settled=[0, 0, 0, 0, 0, 0] order=[] heap=[(0,0,0)]
STEP 1: Settle Vault at distance 0; relaxed edges [0, 1, 9]
STATE 1: dist=[0, 9, 4, 15, 1000000000, 1000000000] settled=[1, 0, 0, 0, 0, 0] order=[0] heap=[(4,2,0), (9,1,0), (15,3,0)]
STEP 2: Settle Metro at distance 4; relaxed edges [2, 4, 8]
STATE 2: dist=[0, 7, 4, 13, 1000000000, 12] settled=[1, 0, 1, 0, 0, 0] order=[0, 2] heap=[(7,1,0), (12,5,0), (9,1,0), (15,3,0), (13,3,0)]
STEP 3: Settle Bank at distance 7; relaxed edges [6]
STATE 3: dist=[0, 7, 4, 13, 1000000000, 9] settled=[1, 1, 1, 0, 0, 0] order=[0, 2, 1] heap=[(9,1,0), (9,5,0), (13,3,0), (15,3,0), (12,5,0)]
STEP 4: Settle Mall at distance 9; relaxed edges [7]
STATE 4: dist=[0, 7, 4, 13, 15, 9] settled=[1, 1, 1, 0, 0, 1] order=[0, 2, 1, 5] heap=[(12,5,0), (15,3,0), (13,3,0), (15,4,0)]
STEP 5: Settle Docks at distance 13; relaxed edges []
STATE 5: dist=[0, 7, 4, 13, 15, 9] settled=[1, 1, 1, 1, 0, 1] order=[0, 2, 1, 5, 3] heap=[(15,3,0), (15,4,0)]
STEP 6: Settle Airfield at distance 15; relaxed edges []
STATE 6: dist=[0, 7, 4, 13, 15, 9] settled=[1, 1, 1, 1, 1, 1] order=[0, 2, 1, 5, 3, 4] heap=[]

### FINAL OUTPUT

```text
ok=true
dist=[0, 7, 4, 13, 15, 9]
parent=[-1, 2, 0, 2, 5, 1]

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
Vertices (7):
  0: Vault
  1: Market
  2: Bank
  3: Docks
  4: Airfield
  5: Old Town
  6: Safehouse
Edges (8):
  0: Vault -> Bank, weight=4, capacity=0
  1: Vault -> Market, weight=5, capacity=0
  2: Bank -> Market, weight=-2, capacity=0
  3: Market -> Docks, weight=3, capacity=0
  4: Bank -> Docks, weight=4, capacity=0
  5: Docks -> Airfield, weight=5, capacity=0
  6: Old Town -> Safehouse, weight=-4, capacity=0
  7: Safehouse -> Old Town, weight=1, capacity=0
```

STEP 0: Start Bellman-Ford at Vault
STATE 0: pass=1 next=0 arc=0:0->2(4) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0
STEP 1: Relax arc 0: Vault -> Bank (weight 4)
STATE 1: pass=1 next=1 arc=1:0->1(5) dist=[0, 1000000000, 4, 1000000000, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 2: Relax arc 1: Vault -> Market (weight 5)
STATE 2: pass=1 next=2 arc=2:2->1(-2) dist=[0, 5, 4, 1000000000, 1000000000, 1000000000, 1000000000] changes=2 negCycle=0
STEP 3: Relax arc 2: Bank -> Market (weight -2)
STATE 3: pass=1 next=3 arc=3:1->3(3) dist=[0, 2, 4, 1000000000, 1000000000, 1000000000, 1000000000] changes=3 negCycle=0
STEP 4: Relax arc 3: Market -> Docks (weight 3)
STATE 4: pass=1 next=4 arc=4:2->3(4) dist=[0, 2, 4, 5, 1000000000, 1000000000, 1000000000] changes=4 negCycle=0
STEP 5: Keep arc 4: Bank -> Docks (weight 4)
STATE 5: pass=1 next=5 arc=5:3->4(5) dist=[0, 2, 4, 5, 1000000000, 1000000000, 1000000000] changes=4 negCycle=0
STEP 6: Relax arc 5: Docks -> Airfield (weight 5)
STATE 6: pass=1 next=6 arc=6:5->6(-4) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=5 negCycle=0
STEP 7: Skip 2 arcs with unreachable source
STATE 7: pass=2 next=0 arc=0:0->2(4) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 8: Keep arc 0: Vault -> Bank (weight 4)
STATE 8: pass=2 next=1 arc=1:0->1(5) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 9: Keep arc 1: Vault -> Market (weight 5)
STATE 9: pass=2 next=2 arc=2:2->1(-2) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 10: Keep arc 2: Bank -> Market (weight -2)
STATE 10: pass=2 next=3 arc=3:1->3(3) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 11: Keep arc 3: Market -> Docks (weight 3)
STATE 11: pass=2 next=4 arc=4:2->3(4) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 12: Keep arc 4: Bank -> Docks (weight 4)
STATE 12: pass=2 next=5 arc=5:3->4(5) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 13: Keep arc 5: Docks -> Airfield (weight 5)
STATE 13: pass=2 next=6 arc=6:5->6(-4) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 14: Skip 2 arcs with unreachable source; Pass 2 made no changes; Bellman-Ford finished
STATE 14: pass=2 next=8 arc=none dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0

### FINAL OUTPUT

```text
dist=[0, 2, 4, 5, 10, 1000000000, 1000000000]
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
Vertices (7):
  0: Vault
  1: Market
  2: Bank
  3: Docks
  4: Airfield
  5: Old Town
  6: Safehouse
Edges (9):
  0: Vault -> Bank, weight=4, capacity=0
  1: Vault -> Market, weight=5, capacity=0
  2: Bank -> Market, weight=-2, capacity=0
  3: Market -> Docks, weight=3, capacity=0
  4: Bank -> Docks, weight=4, capacity=0
  5: Docks -> Airfield, weight=5, capacity=0
  6: Old Town -> Safehouse, weight=-4, capacity=0
  7: Safehouse -> Old Town, weight=1, capacity=0
  8: Docks -> Bank, weight=-6, capacity=0
```

STEP 0: Start Bellman-Ford at Vault
STATE 0: pass=1 next=0 arc=0:0->2(4) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0
STEP 1: Relax arc 0: Vault -> Bank (weight 4)
STATE 1: pass=1 next=1 arc=1:0->1(5) dist=[0, 1000000000, 4, 1000000000, 1000000000, 1000000000, 1000000000] changes=1 negCycle=0
STEP 2: Relax arc 1: Vault -> Market (weight 5)
STATE 2: pass=1 next=2 arc=2:2->1(-2) dist=[0, 5, 4, 1000000000, 1000000000, 1000000000, 1000000000] changes=2 negCycle=0
STEP 3: Relax arc 2: Bank -> Market (weight -2)
STATE 3: pass=1 next=3 arc=3:1->3(3) dist=[0, 2, 4, 1000000000, 1000000000, 1000000000, 1000000000] changes=3 negCycle=0
STEP 4: Relax arc 3: Market -> Docks (weight 3)
STATE 4: pass=1 next=4 arc=4:2->3(4) dist=[0, 2, 4, 5, 1000000000, 1000000000, 1000000000] changes=4 negCycle=0
STEP 5: Keep arc 4: Bank -> Docks (weight 4)
STATE 5: pass=1 next=5 arc=5:3->4(5) dist=[0, 2, 4, 5, 1000000000, 1000000000, 1000000000] changes=4 negCycle=0
STEP 6: Relax arc 5: Docks -> Airfield (weight 5)
STATE 6: pass=1 next=6 arc=6:5->6(-4) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=5 negCycle=0
STEP 7: Skip 2 arcs with unreachable source
STATE 7: pass=1 next=8 arc=8:3->2(-6) dist=[0, 2, 4, 5, 10, 1000000000, 1000000000] changes=5 negCycle=0
STEP 8: Relax arc 8: Docks -> Bank (weight -6)
STATE 8: pass=2 next=0 arc=0:0->2(4) dist=[0, 2, -1, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 9: Keep arc 0: Vault -> Bank (weight 4)
STATE 9: pass=2 next=1 arc=1:0->1(5) dist=[0, 2, -1, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 10: Keep arc 1: Vault -> Market (weight 5)
STATE 10: pass=2 next=2 arc=2:2->1(-2) dist=[0, 2, -1, 5, 10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 11: Relax arc 2: Bank -> Market (weight -2)
STATE 11: pass=2 next=3 arc=3:1->3(3) dist=[0, -3, -1, 5, 10, 1000000000, 1000000000] changes=1 negCycle=0
STEP 12: Relax arc 3: Market -> Docks (weight 3)
STATE 12: pass=2 next=4 arc=4:2->3(4) dist=[0, -3, -1, 0, 10, 1000000000, 1000000000] changes=2 negCycle=0
STEP 13: Keep arc 4: Bank -> Docks (weight 4)
STATE 13: pass=2 next=5 arc=5:3->4(5) dist=[0, -3, -1, 0, 10, 1000000000, 1000000000] changes=2 negCycle=0
STEP 14: Relax arc 5: Docks -> Airfield (weight 5)
STATE 14: pass=2 next=6 arc=6:5->6(-4) dist=[0, -3, -1, 0, 5, 1000000000, 1000000000] changes=3 negCycle=0
STEP 15: Skip 2 arcs with unreachable source
STATE 15: pass=2 next=8 arc=8:3->2(-6) dist=[0, -3, -1, 0, 5, 1000000000, 1000000000] changes=3 negCycle=0
STEP 16: Relax arc 8: Docks -> Bank (weight -6)
STATE 16: pass=3 next=0 arc=0:0->2(4) dist=[0, -3, -6, 0, 5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 17: Keep arc 0: Vault -> Bank (weight 4)
STATE 17: pass=3 next=1 arc=1:0->1(5) dist=[0, -3, -6, 0, 5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 18: Keep arc 1: Vault -> Market (weight 5)
STATE 18: pass=3 next=2 arc=2:2->1(-2) dist=[0, -3, -6, 0, 5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 19: Relax arc 2: Bank -> Market (weight -2)
STATE 19: pass=3 next=3 arc=3:1->3(3) dist=[0, -8, -6, 0, 5, 1000000000, 1000000000] changes=1 negCycle=0
STEP 20: Relax arc 3: Market -> Docks (weight 3)
STATE 20: pass=3 next=4 arc=4:2->3(4) dist=[0, -8, -6, -5, 5, 1000000000, 1000000000] changes=2 negCycle=0
STEP 21: Keep arc 4: Bank -> Docks (weight 4)
STATE 21: pass=3 next=5 arc=5:3->4(5) dist=[0, -8, -6, -5, 5, 1000000000, 1000000000] changes=2 negCycle=0
STEP 22: Relax arc 5: Docks -> Airfield (weight 5)
STATE 22: pass=3 next=6 arc=6:5->6(-4) dist=[0, -8, -6, -5, 0, 1000000000, 1000000000] changes=3 negCycle=0
STEP 23: Skip 2 arcs with unreachable source
STATE 23: pass=3 next=8 arc=8:3->2(-6) dist=[0, -8, -6, -5, 0, 1000000000, 1000000000] changes=3 negCycle=0
STEP 24: Relax arc 8: Docks -> Bank (weight -6)
STATE 24: pass=4 next=0 arc=0:0->2(4) dist=[0, -8, -11, -5, 0, 1000000000, 1000000000] changes=0 negCycle=0
STEP 25: Keep arc 0: Vault -> Bank (weight 4)
STATE 25: pass=4 next=1 arc=1:0->1(5) dist=[0, -8, -11, -5, 0, 1000000000, 1000000000] changes=0 negCycle=0
STEP 26: Keep arc 1: Vault -> Market (weight 5)
STATE 26: pass=4 next=2 arc=2:2->1(-2) dist=[0, -8, -11, -5, 0, 1000000000, 1000000000] changes=0 negCycle=0
STEP 27: Relax arc 2: Bank -> Market (weight -2)
STATE 27: pass=4 next=3 arc=3:1->3(3) dist=[0, -13, -11, -5, 0, 1000000000, 1000000000] changes=1 negCycle=0
STEP 28: Relax arc 3: Market -> Docks (weight 3)
STATE 28: pass=4 next=4 arc=4:2->3(4) dist=[0, -13, -11, -10, 0, 1000000000, 1000000000] changes=2 negCycle=0
STEP 29: Keep arc 4: Bank -> Docks (weight 4)
STATE 29: pass=4 next=5 arc=5:3->4(5) dist=[0, -13, -11, -10, 0, 1000000000, 1000000000] changes=2 negCycle=0
STEP 30: Relax arc 5: Docks -> Airfield (weight 5)
STATE 30: pass=4 next=6 arc=6:5->6(-4) dist=[0, -13, -11, -10, -5, 1000000000, 1000000000] changes=3 negCycle=0
STEP 31: Skip 2 arcs with unreachable source
STATE 31: pass=4 next=8 arc=8:3->2(-6) dist=[0, -13, -11, -10, -5, 1000000000, 1000000000] changes=3 negCycle=0
STEP 32: Relax arc 8: Docks -> Bank (weight -6)
STATE 32: pass=5 next=0 arc=0:0->2(4) dist=[0, -13, -16, -10, -5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 33: Keep arc 0: Vault -> Bank (weight 4)
STATE 33: pass=5 next=1 arc=1:0->1(5) dist=[0, -13, -16, -10, -5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 34: Keep arc 1: Vault -> Market (weight 5)
STATE 34: pass=5 next=2 arc=2:2->1(-2) dist=[0, -13, -16, -10, -5, 1000000000, 1000000000] changes=0 negCycle=0
STEP 35: Relax arc 2: Bank -> Market (weight -2)
STATE 35: pass=5 next=3 arc=3:1->3(3) dist=[0, -18, -16, -10, -5, 1000000000, 1000000000] changes=1 negCycle=0
STEP 36: Relax arc 3: Market -> Docks (weight 3)
STATE 36: pass=5 next=4 arc=4:2->3(4) dist=[0, -18, -16, -15, -5, 1000000000, 1000000000] changes=2 negCycle=0
STEP 37: Keep arc 4: Bank -> Docks (weight 4)
STATE 37: pass=5 next=5 arc=5:3->4(5) dist=[0, -18, -16, -15, -5, 1000000000, 1000000000] changes=2 negCycle=0
STEP 38: Relax arc 5: Docks -> Airfield (weight 5)
STATE 38: pass=5 next=6 arc=6:5->6(-4) dist=[0, -18, -16, -15, -10, 1000000000, 1000000000] changes=3 negCycle=0
STEP 39: Skip 2 arcs with unreachable source
STATE 39: pass=5 next=8 arc=8:3->2(-6) dist=[0, -18, -16, -15, -10, 1000000000, 1000000000] changes=3 negCycle=0
STEP 40: Relax arc 8: Docks -> Bank (weight -6)
STATE 40: pass=6 next=0 arc=0:0->2(4) dist=[0, -18, -21, -15, -10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 41: Keep arc 0: Vault -> Bank (weight 4)
STATE 41: pass=6 next=1 arc=1:0->1(5) dist=[0, -18, -21, -15, -10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 42: Keep arc 1: Vault -> Market (weight 5)
STATE 42: pass=6 next=2 arc=2:2->1(-2) dist=[0, -18, -21, -15, -10, 1000000000, 1000000000] changes=0 negCycle=0
STEP 43: Relax arc 2: Bank -> Market (weight -2)
STATE 43: pass=6 next=3 arc=3:1->3(3) dist=[0, -23, -21, -15, -10, 1000000000, 1000000000] changes=1 negCycle=0
STEP 44: Relax arc 3: Market -> Docks (weight 3)
STATE 44: pass=6 next=4 arc=4:2->3(4) dist=[0, -23, -21, -20, -10, 1000000000, 1000000000] changes=2 negCycle=0
STEP 45: Keep arc 4: Bank -> Docks (weight 4)
STATE 45: pass=6 next=5 arc=5:3->4(5) dist=[0, -23, -21, -20, -10, 1000000000, 1000000000] changes=2 negCycle=0
STEP 46: Relax arc 5: Docks -> Airfield (weight 5)
STATE 46: pass=6 next=6 arc=6:5->6(-4) dist=[0, -23, -21, -20, -15, 1000000000, 1000000000] changes=3 negCycle=0
STEP 47: Skip 2 arcs with unreachable source
STATE 47: pass=6 next=8 arc=8:3->2(-6) dist=[0, -23, -21, -20, -15, 1000000000, 1000000000] changes=3 negCycle=0
STEP 48: Relax arc 8: Docks -> Bank (weight -6)
STATE 48: pass=7 next=0 arc=0:0->2(4) dist=[0, -23, -26, -20, -15, 1000000000, 1000000000] changes=0 negCycle=0
STEP 49: Keep arc 0: Vault -> Bank (weight 4)
STATE 49: pass=7 next=1 arc=1:0->1(5) dist=[0, -23, -26, -20, -15, 1000000000, 1000000000] changes=0 negCycle=0
STEP 50: Keep arc 1: Vault -> Market (weight 5)
STATE 50: pass=7 next=2 arc=2:2->1(-2) dist=[0, -23, -26, -20, -15, 1000000000, 1000000000] changes=0 negCycle=0
STEP 51: Relax arc 2: Bank -> Market (weight -2)
STATE 51: pass=7 next=3 arc=3:1->3(3) dist=[0, -28, -26, -20, -15, 1000000000, 1000000000] changes=1 negCycle=0
STEP 52: Relax arc 3: Market -> Docks (weight 3)
STATE 52: pass=7 next=4 arc=4:2->3(4) dist=[0, -28, -26, -25, -15, 1000000000, 1000000000] changes=2 negCycle=0
STEP 53: Keep arc 4: Bank -> Docks (weight 4)
STATE 53: pass=7 next=5 arc=5:3->4(5) dist=[0, -28, -26, -25, -15, 1000000000, 1000000000] changes=2 negCycle=0
STEP 54: Relax arc 5: Docks -> Airfield (weight 5)
STATE 54: pass=7 next=6 arc=6:5->6(-4) dist=[0, -28, -26, -25, -20, 1000000000, 1000000000] changes=3 negCycle=0
STEP 55: Skip 2 arcs with unreachable source
STATE 55: pass=7 next=8 arc=8:3->2(-6) dist=[0, -28, -26, -25, -20, 1000000000, 1000000000] changes=3 negCycle=0
STEP 56: Reachable negative cycle detected
STATE 56: pass=7 next=9 arc=none dist=[0, -28, -31, -25, -20, 1000000000, 1000000000] changes=4 negCycle=1

### FINAL OUTPUT

```text
negativeCycle=true
cycle=[3, 2, 1, 3]

```
### VERIFICATION

```text
[PASS] negative-cycle graph is directed
[PASS] cycle is a valid directed closed walk
[PASS] cycle has negative total weight - cycle weight -5
[PASS] negative cycle is reachable from source
```

## Kruskal

### INITIAL GRAPH + INPUT

```text
Input: Minimum spanning tree for all districts
Vertices (6):
  0: Vault
  1: Bank
  2: Market
  3: Metro
  4: Mall
  5: Airfield
Edges (11):
  0: Vault -- Bank, weight=4, capacity=0
  1: Vault -- Market, weight=2, capacity=0
  2: Bank -- Market, weight=1, capacity=0
  3: Bank -- Metro, weight=5, capacity=0
  4: Market -- Metro, weight=8, capacity=0
  5: Market -- Mall, weight=10, capacity=0
  6: Metro -- Mall, weight=2, capacity=0
  7: Metro -- Airfield, weight=6, capacity=0
  8: Mall -- Airfield, weight=3, capacity=0
  9: Bank -- Airfield, weight=11, capacity=0
  10: Vault -- Metro, weight=5, capacity=0
```

STEP 0: Initialize Kruskal with 11 edges
STATE 0: accepted=[] weight=0 components=6 status=[0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
STEP 1: Accept edge 2 (Bank-Market, weight 1)
STATE 1: accepted=[2] weight=1 components=5 status=[0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0]
STEP 2: Accept edge 1 (Vault-Market, weight 2)
STATE 2: accepted=[2, 1] weight=3 components=4 status=[0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0]
STEP 3: Accept edge 6 (Metro-Mall, weight 2)
STATE 3: accepted=[2, 1, 6] weight=5 components=3 status=[0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0]
STEP 4: Accept edge 8 (Mall-Airfield, weight 3)
STATE 4: accepted=[2, 1, 6, 8] weight=8 components=2 status=[0, 1, 1, 0, 0, 0, 1, 0, 1, 0, 0]
STEP 5: Reject edge 0 (Vault-Bank, weight 4)
STATE 5: accepted=[2, 1, 6, 8] weight=8 components=2 status=[2, 1, 1, 0, 0, 0, 1, 0, 1, 0, 0]
STEP 6: Accept edge 3 (Bank-Metro, weight 5)
STATE 6: accepted=[2, 1, 6, 8, 3] weight=13 components=1 status=[2, 1, 1, 1, 0, 0, 1, 0, 1, 0, 0]
STEP 7: Reject edge 10 (Vault-Metro, weight 5)
STATE 7: accepted=[2, 1, 6, 8, 3] weight=13 components=1 status=[2, 1, 1, 1, 0, 0, 1, 0, 1, 0, 2]
STEP 8: Reject edge 7 (Metro-Airfield, weight 6)
STATE 8: accepted=[2, 1, 6, 8, 3] weight=13 components=1 status=[2, 1, 1, 1, 0, 0, 1, 2, 1, 0, 2]
STEP 9: Reject edge 4 (Market-Metro, weight 8)
STATE 9: accepted=[2, 1, 6, 8, 3] weight=13 components=1 status=[2, 1, 1, 1, 2, 0, 1, 2, 1, 0, 2]
STEP 10: Reject edge 5 (Market-Mall, weight 10)
STATE 10: accepted=[2, 1, 6, 8, 3] weight=13 components=1 status=[2, 1, 1, 1, 2, 2, 1, 2, 1, 0, 2]
STEP 11: Reject edge 9 (Bank-Airfield, weight 11)
STATE 11: accepted=[2, 1, 6, 8, 3] weight=13 components=1 status=[2, 1, 1, 1, 2, 2, 1, 2, 1, 2, 2]

### FINAL OUTPUT

```text
edges=[2, 1, 6, 8, 3]
weight=13
spanning=true

```
### VERIFICATION

```text
[PASS] MST graph is undirected
[PASS] graph is non-empty
[PASS] MST edges are valid and unique
[PASS] MST has V-1 edges
[PASS] reported MST weight matches selected edges
[PASS] MST edges form a connected acyclic tree
[PASS] input graph is connected
[PASS] MST weight is minimum by exhaustive edge subsets - minimum 13, candidate 13
```

## Prim

### INITIAL GRAPH + INPUT

```text
Input: Start at Vault (vertex 0)
Vertices (6):
  0: Vault
  1: Bank
  2: Market
  3: Metro
  4: Mall
  5: Airfield
Edges (11):
  0: Vault -- Bank, weight=4, capacity=0
  1: Vault -- Market, weight=2, capacity=0
  2: Bank -- Market, weight=1, capacity=0
  3: Bank -- Metro, weight=5, capacity=0
  4: Market -- Metro, weight=8, capacity=0
  5: Market -- Mall, weight=10, capacity=0
  6: Metro -- Mall, weight=2, capacity=0
  7: Metro -- Airfield, weight=6, capacity=0
  8: Mall -- Airfield, weight=3, capacity=0
  9: Bank -- Airfield, weight=11, capacity=0
  10: Vault -- Metro, weight=5, capacity=0
```

STEP 0: Start Prim at Vault
STATE 0: tree=[] weight=0 inTree=[1, 0, 0, 0, 0, 0] frontier=[1, 0, 10]
STEP 1: Add edge 1 (Vault-Market, weight 2)
STATE 1: tree=[1] weight=2 inTree=[1, 0, 1, 0, 0, 0] frontier=[2, 0, 10, 4, 5]
STEP 2: Add edge 2 (Bank-Market, weight 1)
STATE 2: tree=[1, 2] weight=3 inTree=[1, 1, 1, 0, 0, 0] frontier=[3, 10, 4, 5, 9]
STEP 3: Add edge 3 (Bank-Metro, weight 5)
STATE 3: tree=[1, 2, 3] weight=8 inTree=[1, 1, 1, 1, 0, 0] frontier=[6, 7, 5, 9]
STEP 4: Add edge 6 (Metro-Mall, weight 2)
STATE 4: tree=[1, 2, 3, 6] weight=10 inTree=[1, 1, 1, 1, 1, 0] frontier=[8, 7, 9]
STEP 5: Add edge 8 (Mall-Airfield, weight 3)
STATE 5: tree=[1, 2, 3, 6, 8] weight=13 inTree=[1, 1, 1, 1, 1, 1] frontier=[]

### FINAL OUTPUT

```text
edges=[1, 2, 3, 6, 8]
weight=13
spanning=true

```
### VERIFICATION

```text
[PASS] MST graph is undirected
[PASS] graph is non-empty
[PASS] MST edges are valid and unique
[PASS] MST has V-1 edges
[PASS] reported MST weight matches selected edges
[PASS] MST edges form a connected acyclic tree
[PASS] input graph is connected
[PASS] MST weight is minimum by exhaustive edge subsets - minimum 13, candidate 13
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
```
