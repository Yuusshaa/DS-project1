# Vault Heist

Vault Heist is a C++ data structures learning game built with Raylib. It
visualizes binary trees, BSTs, AVL trees, Max Heaps, and Heap Sort.

## Current status

The GUI is wired to `RealGameModel` and includes all 20 campaign levels,
Endless mode, leaderboard, and the expanded Sandbox with undo/redo. The real
model supports the campaign fixtures and actions, including AVL insertion
predictions, order statistics, and heap operations. The project owner reports
that the game was built, its automated test suites passed, and the GUI flows
were manually checked. See `docs/TEST_REPORT.md` for recorded results.

## Build setup

- The VS Code build configuration uses GCC, C++17, and Raylib from
  `C:\raylib\w64devkit`.
- The Visual Studio project uses C++20 and Raylib from
  `E:\vcpkg\installed\x64-windows` by default. Change the `RaylibRoot`
  property in `VaultHeist.vcxproj` if your installation is elsewhere.
- These are separate build configurations; use the toolchain configured for
  the IDE you choose. No CMake is required.

## Build and run

Open the repository workspace in VS Code, press **F5**, and choose **Run Vault
Heist**. The configuration builds the app and runs it with `vault heist` as
the working directory. To run the executable manually, change into this
project folder:

```powershell
Set-Location ".\vault heist"
.\vault_heist_demo.exe
```

The app loads `data/levels.json` and its save files relative to the project
folder. If your terminal is already inside `vault heist`, launch
`vault_heist_demo.exe` from that folder.

For Visual Studio, open `VaultHeist.vcxproj`, select **x64** and **Debug** or
**Release**, then build and run. The project sets its debugger working
directory to this project folder.

## Controls

- Select **Campaign**, then start level 1.1.
- Select **Endless survival** to start with an empty BST. Click the requested
  Insert or Delete button before its timer expires; the prompt pace increases
  as you survive longer. Three missed operations end the run, and survival
  time is the score.
- Open **Leaderboard** to view the ten best Endless runs on this computer.
  Entries rank by survival time, then valid operations, and are saved in
  `endless_leaderboard.dat` in the application's working directory.
- Choose **Save & main menu** during an Endless run to pause it, then select
  **Continue Endless** to resume. The current BST and run state are saved in
  `endless_run.dat` in the application's working directory.
- Click a **Quiz** button to start that traversal challenge, then click rooms
  in the requested order.
- Click **Search 60** to show a sample BST search path.
- In the AVL rotation levels, select the unbalanced node, choose **LL**, **RR**,
  **LR**, or **RL**, then perform the indicated left/right rotation sequence.
- Click **Reset level** to restore the sample tree and counters.
- From the main menu, open **Sandbox** and choose Binary, BST, AVL, or Max Heap.
- Type a seed and choose **Random setup** to create a repeatable setup. The
  displayed seed can be reused to regenerate it. Binary Tree selects a seeded
  sample; BST and AVL generate seeded keys; Max Heap uses seeded legal swaps
  to build a valid heap from its sample values.
- Use the **Read**, **Edit**, **AVL**, and **Heap** operation pages. The
  available operations depend on the selected structure; tree tooltips show
  node IDs for height and LCA queries.
- In Sandbox, use **Undo** and **Redo** or press **Ctrl+Z** and **Ctrl+Y** to
  move through the last 20 structure-changing operations. Restoring a tree may
  assign new node IDs, so the GUI clears any old node selection.
- Enter operation parameters in the two value fields; for range queries enter
  the high value second, and for LCA enter the second node ID. Press Enter to
  repeat the selected operation. **Reset selected structure** restores its
  starting state.
- Use **Main menu** during a level to return directly to the main menu, or
  press **Escape** to return to the previous menu.
- Close the window to exit.

Controls can vary by level. Follow the in-game prompt for challenge-specific
mouse, drag, and keyboard interactions.

## Course restrictions

The project implements its required data structures itself. It does not use
STL containers, enums, or global variables. `std::string` and Raylib are used
for text and GUI work. AVL leaf height is 1; an empty child has height 0.

## Adding levels

Level definitions live in `data/levels.json`. See
`data/LEVEL_AUTHORING.md` for the level format and workflow. Add one flat
object to its `levels` array with `act`, `number`, `title`, `concept`, `objective`, and
`implemented`. `scenarioId`, `optimalSteps`, and `alarmCapacity` are optional;
they default to scenario 1, the number of expected visits, and the calculated
alarm limit. Set `implemented` to `true` only after that level's model action
and GUI flow are ready. The campaign unlocks implemented levels in order after
the previous level earns at least one star. Stars and best scores are saved in
`campaign_progress.dat` in the application's working directory.

## Tests and benchmarks

The C++ model tests are in `test/`; their latest recorded results and
reproduction commands are in [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md).
The benchmark program is `benchmarks/bench.cpp`, and recorded results are in
`docs/benchmark_results.txt`.

The editable project-report source is
[`docs/Project_Report.md`](docs/Project_Report.md). It includes the required
architecture, complexity discussion, Section 10 benchmark summary, and the
eight supplied screenshots. The exported 12-page report is
`docs/Vault_Heist_Project_Report.pdf`; regenerate it with
`python docs/build_report_pdf.py` after editing the Markdown or screenshots.

## Submission contents

The course submission requires the complete source project, this README, the
unit tests and one test report, level data and its authoring guide, and an
8–12-page written report. The written report must include architecture,
complexity analysis, benchmark results, GUI screenshots, all four AVL rotation
screenshots, and heap construction, extraction, heapify, and final sorted
result screenshots. Submit one correctly named ZIP through Google Classroom
and check that it opens and extracts correctly before uploading.
