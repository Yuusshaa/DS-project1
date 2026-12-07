# Vault Heist: The Escape Network

Vault Heist is a C++17 educational game for Design and Analysis of Algorithms.
Its ten-mission graph campaign is joined by interactive BST survival, an AVL
rotation lab, and a max-heap sandbox. Players inspect structures, make
algorithm decisions, and see each step reflected in the game UI. The graph
engine, algorithms, levels, scoring, and validation are independent of Raylib;
Raylib is used by the GUI only.

## Requirements

- g++ 11 or newer with C++17 support
- Raylib 5.5
- GNU Make
- Python 3 for regenerating the test report; Python packages are not needed
  for `make`, `make run`, or `make test`
- Python package `reportlab` to generate the PDF project report

The project is compiled with `-std=c++17 -Wall -Wextra`. The Windows Makefile
expects the supplied w64devkit and Raylib layout described below. Linux builds
expect Raylib headers and libraries under `/usr/local` by default.

## Setup and commands

### Windows

Install Raylib 5.5 and w64devkit under `C:\raylib`. The expected compiler is
`C:\raylib\w64devkit\bin\g++.exe`; Raylib's source directory and library are
under `C:\raylib\raylib\src`. Open the project in a w64devkit terminal and run:

```text
make
make run
make test
make evidence
make report
build.bat
run.bat
```

`build.bat` compiles `vault_escape.exe`; `run.bat` builds and launches it, and
forwards any arguments to the executable. If GNU Make is unavailable, use
`build.bat` to build and then run `vault_escape.exe`.

### Linux

Install g++ 11+, GNU Make, Raylib 5.5 development headers and libraries, and
Python 3. From the project root:

```sh
make
make run
make test
make evidence
make report
```

The default Raylib prefix is `/usr/local`. Override it when needed:

```sh
make RAYLIB_DIR=/path/to/raylib
```

Generate all per-level screenshots with
`bash tools/make_screenshots.sh` (Windows: `tools\make_screenshots.bat`).
Generate UI screenshots for the menu, map, briefing, gameplay, and results at
three window sizes with `vault_escape.exe --ui-shots build\ui-shots`.
Generate the PDF report with:

```text
python -m pip install reportlab
python docs/build_report_pdf.py
```

The game stores campaign progress in `campaign_progress.dat` in its working
directory. Gameplay prioritizes the current move and live data; open **Guide**
for detailed explanations. The GUI uses Orbitron for headings, Oxanium for
interface text, and JetBrains Mono for status labels. Chakra Petch remains a
bundled fallback. If bundled fonts cannot be loaded, the font manager tries
installed system fonts and then Raylib's default font. Font files and their SIL
Open Font License texts are bundled in `assets/fonts/` and `data/fonts/`.

## Controls

- Mouse: choose a campaign card; click graph vertices and edges; click enabled
  contextual buttons.
- `Enter`: advance from a level briefing (and open the map from the main menu).
- Main menu: `C` opens Campaign, `E` Survival, `S` Sandbox, `A` AVL Rotation
  Lab, and `H` How to Play.
- `Space`: perform one assisted Step; while Run is playing, pause or resume it.
- `G`: start animated Run.
- `M`: return to the campaign map from gameplay, briefing, or results. If a
  mission assigns `M` to an action, use the on-screen Map button instead.
- `Esc`: return to the main menu; in the menu it closes an open settings panel.
- Endless Survival: use Left/Right to choose a BST branch, Enter to confirm,
  and `P` to pause. Each operation has a deadline and mistakes consume lives.
- AVL Rotation Lab: enter unique comma-separated keys, load the sequence, and
  press Enter to insert each key or apply the indicated LL/RR/LR/RL rotation.
- Sandbox Lab: edit the comma-separated data or key fields, then build, insert,
  extract, heapify, undo, redo, or reset. Click heap nodes to select them.
- `F12`: save `vault_escape_screenshot.png` in the working directory.
- `F3`: toggle UI layout bounds and overflow diagnostics.
- Run, Step, Restart, speed, and Menu are always visible in the level controls.
  The contextual buttons below are shown only when their action applies.

| Level | Contextual buttons and keyboard keys |
| --- | --- |
| 1.1 Map the City | Representation tabs: List `L`, Matrix `M`, Edges `E`; confirm selected neighbours `Enter`; answer choices `1`-`4`. |
| 1.2 Scout the Districts | Backtrack `B`; component-count choices `1`-`4`. Click queue front, vertices, or cycle edge for the other decisions. |
| 2.1 Fastest Escape | No contextual keyboard action. Click the minimum tentative-distance vertex, then click adjacent vertices to walk the route. |
| 2.2 Toll Trap | Relax `R`, No change `N`, Detection round `N`; click the highlighted arc to relax it. |
| 3.1 Build the Tunnel | Accept `A`, Reject `R`; first click an edge to select it. |
| 3.2 Power the District | No contextual keyboard action; click the cheapest crossing edge. |
| 4.1 Schedule the Heist | Next round `N`, Impossible `I`; click an available task to remove it. |
| 4.2 Crew Assignment | Crew A `A`, Crew B `B`, Declare conflict `C`, Next round `N`; click the pending vertex or conflict edge as prompted. |
| 5.1 Find the Weak Point | Submit `S`; click vertices and edges to mark articulation points and bridges. |
| 5.2 Escape Capacity | Undo `U`, Clear `C`, No more paths `N`, Submit cut `S`; click vertices to build a residual path or choose the cut side. |

Button key hints are contextual and displayed in the game. Graph clicks and
the Step/Run controls remain available by mouse.

## Gameplay and scoring

Each level has an objective that must pass its independent validator before it
can clear. Wrong decisions add one mistake and the configured mistake penalty
to heat. Reaching the heat capacity fails the level. An assist is counted when
Step successfully performs an action; assisted actions do not add route heat.
Mistakes, heat, and assists persist across rounds of a level. Restart returns
to its first round and resets those counters.

Step performs one assisted, correct action. Run starts the same sequence of
assisted actions and animates one action per tick; Space pauses or resumes it.
Starting Run marks the run as automated. Per the scoring rules, automated runs
cannot earn more than one star.

Star rules (events = mistakes + assists):

- Invalid result or exhausted heat: **0 stars**.
- Route mission 2.1: **3** if optimal and events are zero; otherwise **2** if
  `routeCost * 4 <= referenceCost * 5` and events are at most one; otherwise
  **1**.
- All non-route missions: **3** if events are zero; **2** if events are at
  most two; otherwise **1**.
- If Run was started, cap the result at one star.

Non-route levels have heat capacity 100 and a 20-heat mistake penalty (five
mistakes exhaust the meter). Level 2.1 alone has a route heat capacity of 25
and a penalty of 2; its capacity is
`routeHeatCapacity(referenceCost) = (3 * referenceCost + 1) / 2 + 2` (used only
for 2.1). Route walking adds traversed edge weight to heat only when the action
is not assisted. Level 2.2 heat is mistakes times the configured penalty;
negative edge weights never affect heat.

## Campaign missions

| ID | Mission | Main algorithm | Complexity | How to win |
| --- | --- | --- | --- | --- |
| 1.1 | Map the City | Graph representations | O(V + E) storage for adjacency lists | Correctly answer seven questions about the graph's edge list, adjacency list, and matrix. |
| 1.2 | Scout the Districts | BFS, DFS, components, cycle detection | O(V + E) | Complete the traversals, identify all three components, and select a street on a cycle. |
| 2.1 | Fastest Escape | Dijkstra with a binary heap | O((V + E) log V) | Settle the shortest-path state and walk from Vault to Air at the optimal cost of 15. |
| 2.2 | Toll Trap | Bellman-Ford | O(VE) | Relax the first-round arcs correctly, then identify the reachable negative cycle in the detection round. |
| 3.1 | Build the Tunnel | Kruskal with Union-Find | O(E log E) | Process the candidate streets and build the minimum spanning tree of weight 42. |
| 3.2 | Power the District | Prim with a binary heap | O(E log V) | Grow a minimum spanning tree from Vault with total cost 37. |
| 4.1 | Schedule the Heist | Kahn topological sort | O(V + E) | Complete the first schedule, then report that the second-round dependency graph is cyclic. |
| 4.2 | Crew Assignment | Bipartite BFS | O(V + E) | Assign the first graph to two crews, then identify the odd-cycle conflict after the new edge. |
| 5.1 | Find the Weak Point | Low-link bridges and articulation points | O(V + E) | Mark every bridge and articulation point and submit the two sets. |
| 5.2 | Escape Capacity | Edmonds-Karp maximum flow | O(VE^2) | Augment shortest residual paths to flow 14, then submit a minimum cut of capacity 14. |

Levels 2.2, 4.1, and 4.2 contain two rounds; the other levels contain one.
Only 2.1 is a route-scoring mission.

## Project structure

```text
.
|-- .gitignore                       Excludes generated binaries and local progress
|-- Makefile                         Build, run, test, evidence, and report targets
|-- README.md                        Setup, controls, gameplay, and project map
|-- build.bat                        Windows game build script
|-- run.bat                          Windows build-and-run wrapper
|-- assets/
|   `-- images/                      Menu, manual, campaign, briefing, gameplay, results, and lab artwork
|-- data/
|   `-- fonts/                       Oxanium, Chakra Petch, JetBrains Mono, and OFL texts
|-- .vscode/
|   |-- launch.json                  VS Code debugger launch configuration
|   |-- settings.json                Editor and Code Runner settings
|   `-- tasks.json                   VS Code build task
|-- src/
|   |-- core/
|   |   |-- avltree.cpp              Interactive AVL rotation operations
|   |   |-- avltree.h                AVL node and rotation interface
|   |   |-- algo_cuts.cpp            Iterative low-link bridge/AP algorithm
|   |   |-- algo_flow.cpp            Edmonds-Karp residual-flow algorithm
|   |   |-- algo_mst.cpp             Kruskal, Prim, and Union-Find
|   |   |-- algo_order.cpp           Kahn topological sort and bipartite BFS
|   |   |-- algo_paths.cpp           Dijkstra and Bellman-Ford
|   |   |-- algo_traversal.cpp       BFS, DFS, components, and cycle detection
|   |   |-- algorithms.h             Machine, result, and algorithm declarations
|   |   |-- animation.cpp            Animation tick implementation
|   |   |-- animation.h              Animation tick interface
|   |   |-- constants.h              Shared constants and state identifiers
|   |   |-- dynarray.h                Project Vec<T> dynamic array
|   |   |-- expected.cpp             Independent campaign expected values
|   |   |-- expected.h               Expected-value lookup declarations
|   |   |-- graph.cpp                Vertex, edge, and sorted adjacency implementation
|   |   |-- graph.h                  Vertex, edge, and graph model declarations
|   |   |-- levelcontroller.cpp      Shared level lifecycle and scoring implementation
|   |   |-- levelcontroller.h        Shared level lifecycle and action interface
|   |   |-- levelinfo.h              Level metadata structure and constructors
|   |   |-- levelmanager.cpp          Campaign metadata, graphs, and factories
|   |   |-- levelmanager.h            Campaign manager declarations
|   |   |-- minheap.cpp               Project binary min-heap implementation
|   |   |-- minheap.h                 Project binary min-heap interface
|   |   |-- progress.cpp              Persistent campaign progress implementation
|   |   |-- progress.h                Campaign completion and star interface
|   |   |-- queue.h                   Project FIFO queue
|   |   |-- scene.h                   Renderer-neutral scene and panel data
|   |   |-- scoremanager.cpp          Heat, events, and star computation
|   |   |-- scoremanager.h            Score configuration and query interface
|   |   |-- sorting.h                 Merge sort for project containers
|   |   |-- trace.cpp                 Action trace and formatting implementation
|   |   |-- trace.h                   Trace log and formatting declarations
|   |   |-- validator.cpp             Independent result certificate checks
|   |   |-- validator.h               Validation result and check declarations
|   |   `-- levels/
|   |       |-- campaign_graphs.h     Campaign graph factory declarations
|   |       |-- graphs.cpp            Ten mission graph definitions
|   |       |-- info.cpp              Mission objectives and complexity metadata
|   |       |-- level11controller.cpp Level 1.1 graph-representation mission
|   |       |-- level11controller.h   Level 1.1 controller interface
|   |       |-- level12controller.cpp Level 1.2 traversal mission
|   |       |-- level12controller.h   Level 1.2 controller interface
|   |       |-- level21controller.cpp Level 2.1 shortest-route mission
|   |       |-- level21controller.h   Level 2.1 controller interface
|   |       |-- level22controller.cpp Level 2.2 negative-cycle mission
|   |       |-- level22controller.h   Level 2.2 controller interface
|   |       |-- level31controller.cpp Level 3.1 Kruskal mission
|   |       |-- level31controller.h   Level 3.1 controller interface
|   |       |-- level32controller.cpp Level 3.2 Prim mission
|   |       |-- level32controller.h   Level 3.2 controller interface
|   |       |-- level41controller.cpp Level 4.1 topological-sort mission
|   |       |-- level41controller.h   Level 4.1 controller interface
|   |       |-- level42controller.cpp Level 4.2 bipartite mission
|   |       |-- level42controller.h   Level 4.2 controller interface
|   |       |-- level51controller.cpp Level 5.1 low-link mission
|   |       |-- level51controller.h   Level 5.1 controller interface
|   |       |-- level52controller.cpp Level 5.2 maximum-flow mission
|   |       |-- level52controller.h   Level 5.2 controller interface
|   |       `-- level_scene_utils.h   Shared scene construction helpers
|   |-- gui/
|   |   |-- GameApp.cpp               Screens, input routing, and campaign loop
|   |   |-- GameApp.h                 Main application interface
|   |   |-- GameFont.cpp              Bundled and system-font loading implementation
|   |   |-- GameFont.h                System-font and fallback interface
|   |   |-- Renderer.cpp              Graph and algorithm-state drawing
|   |   |-- Renderer.h                Graph renderer interface
|   |   |-- StatePanel.cpp            Tables, chips, text, and trace panel
|   |   |-- StatePanel.h              State panel interface
|   |   |-- UiKit.cpp                 Canvas, theme, and control drawing
|   |   |-- UiKit.h                   Shared GUI helpers and canvas interface
|   |   `-- main.cpp                  Window startup and screenshot CLI
|-- tests/
|   |-- test_avl.cpp                 AVL rotation and balance checks
|   |-- test_bots.cpp                 Perfect, assisted, mistake, and fuzz gates
|   |-- test_campaign_a.cpp           Campaign and progression integration
|   |-- test_containers.cpp           Vec, Queue, and heap checks
|   |-- test_cuts.cpp                 Low-link result tests
|   |-- test_flow.cpp                 Maximum-flow result tests
|   |-- test_levels.cpp               Graph, layout, and metadata checks
|   |-- test_mst.cpp                  Kruskal, Prim, and spanning-tree checks
|   |-- test_order.cpp                Topological and bipartite tests
|   |-- test_paths.cpp                Shortest-path tests
|   |-- test_random.cpp               Deterministic randomized cross-checks
|   |-- test_score.cpp                Heat, assists, and star boundaries
|   |-- test_traversal.cpp            BFS, DFS, components, and cycles
|   |-- test_validator.cpp            Validator acceptance/rejection tests
|   `-- testkit.h                     Shared test assertions and log output
|-- tools/
|   |-- make_screenshots.sh           Unix 20-image screenshot runner
|   |-- make_screenshots.bat          Windows 20-image screenshot runner
|   |-- make_test_report.py           Test log to Markdown summary
|   `-- trace_runner.cpp              Algorithm state/evidence generator
`-- docs/
|   |-- ENGINE_REPORT_CONTENT.md        Algorithm and correctness notes
|   |-- EXECUTION_EVIDENCE.md           Recorded machine traces and validators
|   |-- TEST_REPORT.md                  13-suite totals and case tables
|   |-- Project_Report.md               Technical report source
|   |-- Project_Report.pdf              Generated six-page report
|   |-- FINAL_CHECKLIST.md              Spec and packaging checklist
|   |-- build_report_pdf.py             ReportLab PDF generator
|   `-- screenshots/
|       |-- level_1_1_mid.png           Level 1.1 after three bot actions
|       |-- level_1_1_end.png           Level 1.1 after bot completion
|       |-- level_1_2_mid.png           Level 1.2 after three bot actions
|       |-- level_1_2_end.png           Level 1.2 after bot completion
|       |-- level_2_1_mid.png           Level 2.1 after three bot actions
|       |-- level_2_1_end.png           Level 2.1 after bot completion
|       |-- level_2_2_mid.png           Level 2.2 after three bot actions
|       |-- level_2_2_end.png           Level 2.2 after bot completion
|       |-- level_3_1_mid.png           Level 3.1 after three bot actions
|       |-- level_3_1_end.png           Level 3.1 after bot completion
|       |-- level_3_2_mid.png           Level 3.2 after three bot actions
|       |-- level_3_2_end.png           Level 3.2 after bot completion
|       |-- level_4_1_mid.png           Level 4.1 after three bot actions
|       |-- level_4_1_end.png           Level 4.1 after bot completion
|       |-- level_4_2_mid.png           Level 4.2 after three bot actions
|       |-- level_4_2_end.png           Level 4.2 after bot completion
|       |-- level_5_1_mid.png           Level 5.1 after three bot actions*
|       |-- level_5_1_end.png           Level 5.1 after bot completion
|       |-- level_5_2_mid.png           Level 5.2 after three bot actions
|       `-- level_5_2_end.png           Level 5.2 after bot completion
```

*Level 5.1's bot can finish during its first call, so its mid image can show a
completed state. Runtime outputs (`build/`, the executable, and
`campaign_progress.dat`) are generated locally and are not source files.

## Module map to spec Section 4.2

| Spec module | Implementation |
| --- | --- |
| Graph | `src/core/graph.h` and `graph.cpp`: stable IDs, edge records, and sorted adjacency. |
| GraphAlgorithms | `src/core/algorithms.h` and `algo_*.cpp`: state machines and batch wrappers for traversal, paths, MST, order, cuts, and flow. |
| LevelManager | `src/core/levelmanager.h/.cpp` and `src/core/levels/`: level metadata, graphs, rounds, and controller construction. |
| Renderer | `src/gui/Renderer.h/.cpp`: graph geometry, edge/vertex states, marks, and legend. |
| StatePanel | `src/gui/StatePanel.h/.cpp`: scene text, tables, chips, and action log. |
| ScoreManager | `src/core/scoremanager.h/.cpp`: heat, mistakes, assists, route scoring, and stars. |
| Validator | `src/core/validator.h/.cpp`: independent certificates and correctness checks. |
| AnimationController | `src/core/animation.h/.cpp`: Run timing and animation ticks. |

## Known limitations

- The campaign uses ten small, fixed graph fixtures; it is a teaching
  visualization, not a general graph editor.
- Some validators use exhaustive subsets/removal checks and are intended for
  these small teaching graphs, not large production inputs.
- The game requires Raylib 5.5 and a desktop graphics context. Linux GUI
  behavior and every available desktop/window configuration should be verified
  on the target machine.
- `--shot` advances bot actions rather than capturing arbitrary user input.
- `--ui-shots <outDir>` captures five UI states at 1280x800, 1920x1080, and
  1000x640 for layout review.
  Level 5.1's bot can finish its marking/submission in one call, so its
  "mid" screenshot may already show a completed state.

## Credits

Team members: Yusha (i252620) and Hussain (i252067).

DynArray idea and colour theme reused from Project 1.

## Packaging

From the project directory, create the requested ZIP while omitting generated
build output, local campaign progress, and Git metadata:

```powershell
Compress-Archive -Path (Get-ChildItem -Force | Where-Object { $_.Name -notin @('build', '.git', 'vault_escape.exe', 'campaign_progress.dat', 'PROJECT2_i252620_I252067_SEB.zip') } | ForEach-Object { $_.FullName }) -DestinationPath PROJECT2_i252620_I252067_SEB.zip -Force
```

On Linux:

```sh
zip -r PROJECT2_i252620_I252067_SEB.zip . -x 'build/*' '.git/*' 'vault_escape.exe' 'campaign_progress.dat' 'PROJECT2_i252620_I252067_SEB.zip'
```
