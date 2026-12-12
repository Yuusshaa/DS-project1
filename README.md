<div align="center">

<img src="https://raw.githubusercontent.com/Yuusshaa/DS-project1/master/vault_escape/assets/images/heist_menu_artwork.png" alt="Vault Heist: The Escape Network" width="100%">

# 🏦 Vault Heist &nbsp;×&nbsp; 🚨 Vault Escape

**Two heist-themed C++ games that teach data structures and algorithms by making you play them.**

</div>

---

## 🎬 The Story

Every good heist has two halves.

**Vault Heist** is the job: the crew slips into the vault, reads the guards' patrol routes, and cracks its tree-shaped security before the alarm fills.

**Vault Escape** is the getaway: the crew maps the city, finds the fastest way out, and keeps the network connected before the alarm is raised.

They are **two separate games**. Each runs entirely on its own, so play them in either order.

---

## 🎮 The Two Games

| | 🏦 Vault Heist | 🚨 Vault Escape |
|---|---|---|
| **Teaches** | Binary trees, BST, AVL, Max Heap, Heap Sort | BFS/DFS, shortest paths, MST, topological sort, bipartite, bridges, max flow |
| **Campaign** | 20 levels in 4 acts | 10 missions in 5 acts |
| **Other modes** | Endless Survival, Leaderboard, Sandbox | Endless Survival, AVL Rotation Lab, Sandbox Lab |
| **Folder** | [`vault heist/`](vault%20heist/) | [`vault_escape/`](vault_escape/) |

Both are built in **C++ with a Raylib GUI**, with the data structures written from scratch (no STL containers).

---

## 🏦 Vault Heist

Instead of reading about AVL rotations, you pick the unbalanced node, choose **LL / RR / LR / RL**, and the vault tells you if you were right.

<div align="center">
<img src="https://raw.githubusercontent.com/Yuusshaa/DS-project1/master/vault%20heist/docs/screenshots/02-campaign-level.png" alt="Level 1.1 Patrol Traversal" width="49%">
<img src="https://raw.githubusercontent.com/Yuusshaa/DS-project1/master/vault%20heist/docs/screenshots/07-heap-build-result.png" alt="Level 4.1 Activate the Vault" width="49%">
<br>
<sub><b>Left:</b> Level 1.1, Patrol Traversal. <b>Right:</b> Level 4.1, Activate the Vault (building a max heap mid-game).</sub>
</div>

**Campaign (20 levels)**

| Act | Theme | Levels |
|:---:|-------|--------|
| 1 | Binary trees | Patrol Traversal, Rebuild Blueprint, Height and Diameter, Meeting Room, Mirror the Vault |
| 2 | BST | Search Heist, Stash Loot, Steal and Collapse, Range Raid, Lazy Architect |
| 3 | AVL | Read the Badges, Single Rotations, Double Rotations, Auto Balance, Order Statistic Heist |
| 4 | Max heap | Activate the Vault, Repair Security Locks, Extract the Greatest, Race the Guards, Final Vault |

**Other modes:** ⏱️ *Endless Survival* (insert/delete on a BST before the timer runs out; 3 misses end the run), 🏆 *Leaderboard* (your top 10 runs), 🧰 *Sandbox* (Binary, BST, AVL, Max Heap with seeded setups and undo/redo).

**Run it (Windows):** open the repo in VS Code, press **F5**, and pick **Run Vault Heist**, or open `vault heist/VaultHeist.vcxproj` in Visual Studio (x64). Details in [`vault heist/readme.md`](vault%20heist/readme.md).

---

## 🚨 Vault Escape: The Escape Network

Instead of reading Dijkstra's pseudocode, you decide which district to settle next, and the game checks you against independently computed answers.

<div align="center">
<img src="https://raw.githubusercontent.com/Yuusshaa/DS-project1/master/vault_escape/docs/screenshots/level_2_1_end.png" alt="Level 2.1 Fastest Escape" width="49%">
<img src="https://raw.githubusercontent.com/Yuusshaa/DS-project1/master/vault_escape/docs/screenshots/level_5_2_end.png" alt="Level 5.2 Escape Capacity" width="49%">
<br>
<sub><b>Left:</b> Level 2.1, Fastest Escape (Dijkstra, optimal cost 15). <b>Right:</b> Level 5.2, Escape Capacity (max flow, then pick a minimum cut).</sub>
</div>

**Campaign (10 missions)**

| ID | Mission | Algorithm |
|----|---------|-----------|
| 1.1 | Map the City | Graph representations |
| 1.2 | Scout the Districts | BFS, DFS, components, cycle detection |
| 2.1 | Fastest Escape | Dijkstra |
| 2.2 | Toll Trap | Bellman-Ford |
| 3.1 | Build the Tunnel | Kruskal + Union-Find |
| 3.2 | Power the District | Prim |
| 4.1 | Schedule the Heist | Topological sort |
| 4.2 | Crew Assignment | Bipartite check |
| 5.1 | Find the Weak Point | Bridges and articulation points |
| 5.2 | Escape Capacity | Edmonds-Karp max flow + min cut |

**Scoring:** wrong moves add *heat* and hitting the cap fails the level. Zero mistakes and zero assists earns ⭐⭐⭐, and using the auto-solve **Run** button caps you at one star.

**Run it:**

```bash
git clone https://github.com/Yuusshaa/DS-project1.git
cd DS-project1/vault_escape
make          # build
make run      # build + launch
make test     # 14 test suites, 1,040 checks (no Raylib needed)
```

Needs g++ 11+ (C++17), GNU Make, and Raylib 6.2 for the GUI (5.5 and 6.0 will not compile it). On Windows, install Raylib + w64devkit under `C:\raylib` and run `make` from a w64devkit terminal, or use `build.bat` / `run.bat`. Details in [`vault_escape/README.md`](vault_escape/README.md).

---

## 👥 Developers

| Developer | GitHub |
|-----------|--------|
| Yusha | [@Yuusshaa](https://github.com/Yuusshaa) |
| Muhammad Hussain Usman | [@mhussainusman](https://github.com/mhussainusman) |

<div align="center">

*Built as semester projects — BS Software Engineering, FAST-NUCES Islamabad*

</div>
