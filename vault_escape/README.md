# Vault Heist: The Escape Network

**A graph-algorithms game prototype for Design and Analysis of Algorithms**

Vault Heist: The Escape Network turns city navigation into a series of graph
missions. Districts are vertices; streets are directed or undirected edges
with travel costs and capacities. Players explore algorithm state, make
algorithmically meaningful choices, and verify results with independent
correctness checks.

> **Project status:** The C++17 graph engine, validators, and Person A's four
> campaign controllers are implemented. The graphical application, remaining
> six mission controllers, and final game build are part of the Person B and
> integration work. This folder does not yet contain a runnable Raylib game or
> a Makefile.

## Contents

- [Project goals](#project-goals)
- [Campaign](#campaign)
- [Algorithms and correctness](#algorithms-and-correctness)
- [Technology and constraints](#technology-and-constraints)
- [Build and test the engine](#build-and-test-the-engine)
- [Generate execution evidence](#generate-execution-evidence)
- [Project structure](#project-structure)
- [Documentation](#documentation)
- [Team split and next step](#team-split-and-next-step)

## Project goals

The project is designed to help students:

- Compare adjacency-list, adjacency-matrix, and edge-list representations.
- Trace traversal, shortest-path, spanning-tree, ordering, cut, and flow
  algorithms.
- See each algorithm's decisions and changing state rather than only its
  final answer.
- Validate algorithm results independently and inspect reproducible test and
  execution records.

The intended game loop is: inspect a mission graph, choose an algorithmic
action, observe the updated graph and state panel, and complete the objective
with a verified result.

## Campaign

The full design contains ten missions across five acts. The four missions
owned by the engine work are implemented; the other six require the game-side
controllers and final integration.

| Act | Mission | Main concept | Current engine status |
|---|---|---|---|
| 1 | 1.1 — Map the City | Graph representations | Game-side work |
| 1 | 1.2 — Scout the Districts | BFS, DFS, components, cycles | Game-side work |
| 2 | 2.1 — Fastest Escape | Dijkstra and a shortest route | Controller and graph implemented |
| 2 | 2.2 — Toll Trap | Bellman-Ford and negative cycles | Controller and both rounds implemented |
| 3 | 3.1 — Build the Tunnel | Kruskal and Union-Find | Controller and graph implemented |
| 3 | 3.2 — Power the District | Prim's minimum spanning tree | Controller and graph implemented |
| 4 | 4.1 — Schedule the Heist | Kahn topological sort | Game-side work |
| 4 | 4.2 — Crew Assignment | Bipartite checking | Game-side work |
| 5 | 5.1 — Find the Weak Point | Bridges and articulation points | Game-side work |
| 5 | 5.2 — Escape Capacity | Edmonds-Karp maximum flow | Game-side work |

The engine and mission controllers are Raylib-independent. A controller
exposes a `Scene` containing graph styles, labels, actions, and state-panel
blocks for the future GUI to render.

## Algorithms and correctness

| Algorithm | Typical complexity | Important behavior |
|---|---:|---|
| BFS / DFS | O(V + E) | Explicit state machines support player choices and deterministic automatic steps |
| Connected components / undirected cycle detection | O(V + E) | Handles disconnected graphs and returns cycle certificates |
| Dijkstra | O((V + E) log V) | Lazy binary heap; rejects negative weights |
| Bellman-Ford | O(VE) | Ignores unreachable sources during relaxation and reports reachable negative cycles |
| Kruskal | O(E log E) | Union by rank, path compression, and minimum spanning forests |
| Prim | O(E log V) | Lazy heap of candidate crossing edges |
| Kahn topological sort | O(V + E) | Returns an ordering or a directed-cycle certificate |
| Bipartite check | O(V + E) | Returns a two-colouring or an odd-cycle certificate |
| Bridges / articulation points | O(V + E) | Iterative low-link traversal; identifies parent edges by edge ID |
| Edmonds-Karp | O(VE²) | Uses forward and reverse residual arcs and reports a min-cut partition |

Independent validators check traversals, paths, MSTs, cycle and ordering
certificates, colourings, low-link results by removal checks, and flow against
the min-cut capacity. A deterministic randomized suite cross-checks 1,000
cases per category for shortest paths, MSTs, max flow, bridges, topological
certificates, and bipartite certificates.

## Technology and constraints

- **C++17** for the engine and tests.
- **GCC / MinGW g++** for the standalone commands below.
- **Python 3** for generating the Markdown test report.
- **Raylib 5.5** is planned for the game GUI; it is not required by the
  engine, tests, or trace runner.
- The engine uses its own `Vec`, `Queue`, and `MinHeap` implementations.
  Course constraints prohibit STL containers, `<algorithm>`, enums, and
  mutable globals in the core, tests, and tools.

## Build and test the engine

The commands in this section use **Windows PowerShell** and assume `g++` and
`python` are available on `PATH`. Run them from this directory
(`vault_escape`). No third-party C++ packages are needed for the engine tests.

Create a build directory:

```powershell
New-Item -ItemType Directory -Force .\build\logs | Out-Null
$Core = @(Get-ChildItem .\src\core -Filter '*.cpp' |
    ForEach-Object { $_.FullName })
```

Build and run each independently runnable engine suite:

```powershell
$Tests = Get-ChildItem .\tests -Filter 'test_*.cpp' |
    Where-Object { $_.Name -ne 'test_campaign_a.cpp' }

foreach ($Test in $Tests) {
    $Name = [IO.Path]::GetFileNameWithoutExtension($Test.Name)
    $Exe = Join-Path (Get-Location) "build\$Name.exe"
    $Log = Join-Path (Get-Location) "build\logs\$Name.log"

    & g++ -std=c++17 -Wall -Wextra -Werror -pedantic `
        -I .\src\core $Test.FullName $Core -o $Exe
    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed: $($Test.Name)"
    }

    & $Exe "--log=$Log"
    if ($LASTEXITCODE -ne 0) {
        throw "Tests failed: $($Test.Name)"
    }
}
```

`test_campaign_a.cpp` exercises the four controllers, but depends on the
game-side `LevelController` and `ScoreManager` implementations. Run it as part
of integration after those implementations are present; do not substitute
test doubles for the integrated check.

## Generate execution evidence

The trace runner executes representative cases for each algorithm and checks
the returned results with the validators. Compile and regenerate the evidence
file with:

```powershell
$Core = @(Get-ChildItem .\src\core -Filter '*.cpp' |
    ForEach-Object { $_.FullName })

& g++ -std=c++17 -Wall -Wextra -Werror -pedantic `
    -I .\src\core -I .\src\core\levels `
    .\tools\trace_runner.cpp .\src\core\levels\graphs_a.cpp $Core `
    -o .\build\trace_runner.exe
if ($LASTEXITCODE -ne 0) {
    throw 'Trace runner compilation failed'
}

& .\build\trace_runner.exe |
    Set-Content -Encoding utf8 .\docs\EXECUTION_EVIDENCE.md
if ($LASTEXITCODE -ne 0) {
    throw 'Trace runner failed'
}
```

After running the tests with `--log=<file>`, rebuild the report from the
resulting logs:

```powershell
python .\tools\make_test_report.py `
    --output .\docs\TEST_REPORT.md .\build\logs
```

The report generator exits with a non-zero status if any logged test failed.

## Project structure

```text
vault_escape/
├── docs/
│   ├── ENGINE_REPORT_CONTENT.md
│   ├── EXECUTION_EVIDENCE.md
│   └── TEST_REPORT.md
├── src/
│   └── core/
│       ├── algorithms.h
│       ├── algo_*.cpp
│       ├── graph.h / graph.cpp
│       ├── validator.h / validator.cpp
│       ├── expected.h / expected.cpp
│       └── levels/
│           ├── campaign_graphs.h
│           ├── graphs_a.cpp
│           ├── info_a.cpp
│           └── level*controller.h / level*controller.cpp
├── tests/
│   ├── test_*.cpp
│   └── testkit.h
└── tools/
    ├── make_test_report.py
    └── trace_runner.cpp
```

## Documentation

- [Test report](./docs/TEST_REPORT.md) — recorded cases, expected and actual
  values, and pass/fail results.
- [Execution evidence](./docs/EXECUTION_EVIDENCE.md) — algorithm inputs,
  recorded state transitions, final outputs, and validator reports.
- [Engine report content](./docs/ENGINE_REPORT_CONTENT.md) — concise
  architecture, complexity, testing, and limitations material for the final
  course report.

## Team split and next step

Person A owns the algorithms, independent validators, engine tests, execution
evidence, test-report tooling, and campaign missions 2.1, 2.2, 3.1, and 3.2.
Person B owns the GUI, packaging/build setup, scoring and shared controller
base implementations, and missions 1.1, 1.2, 4.1, 4.2, 5.1, and 5.2.

**Next step:** integrate Person B's game files with this engine, then run the
campaign tests against the real shared base classes and verify the complete
ten-mission game build. The current Person A test report notes that its
controller smoke tests used temporary base-class test doubles; those checks
must be repeated against the integrated implementation.
