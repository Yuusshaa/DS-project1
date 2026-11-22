# Vault Heist: Data Structures Learning Game

**Project report**  
Course submission draft - add author/course details before submission  
Version: 1.0

> **Screenshot note:** The eight screenshots supplied for this report are
> included in the relevant sections and stored in `docs/screenshots/`. The
> report uses this supplied image set. The PDF export is formatted as a
> 12-page report.

---

## Page 1 - Abstract and project goals

Vault Heist is an interactive C++ learning game that makes core data structures
visible through a small heist-themed interface. Players work with binary
trees, binary search trees (BSTs), AVL trees, and max heaps. The application
combines short guided campaign challenges with a sandbox where operations can
be inspected and repeated. The model records algorithm events so that the GUI
can animate comparisons, structural changes, rotations, swaps, and sorted
heap elements.

The project has two goals. First, it provides concrete examples of how a
structure changes during an operation. Second, it gives a student a codebase
in which the algorithms are implemented directly rather than delegated to
standard library containers. The same model code powers campaign interactions,
sandbox operations, validation, and the unit tests.

The source is organized into a model layer, a Raylib GUI layer, data files,
tests, and a standalone benchmark program. Campaign definitions are stored in
JSON and loaded at runtime. This keeps level text and progression data
separate from the algorithm implementation.

**Scope.** The implemented structures include a dynamic array, general binary
tree, BST, AVL tree with subtree sizes, and max heap with heap sort. The GUI
also includes campaign progression, an endless BST mode, a leaderboard,
save/restore support, and a sandbox with undo/redo. The level authoring guide
documents how to extend the campaign.

**Evidence to attach.** Add one representative application screen in the
first screenshot slot, then use the remaining slots listed later for the
required algorithm states.

**Screenshot 1 - Main menu**

![Vault Heist main menu](screenshots/01-main-menu.png)

---

## Page 2 - Requirements and user experience

The game presents each data structure as an interactive object rather than a
static diagram. A challenge specifies an objective and the expected operation;
the player interacts with the displayed structure and receives visual
feedback. The sandbox exposes operations by structure so that a learner can
explore inputs without the constraints of a campaign level.

### Main user flows

1. **Campaign:** choose an implemented level, read the objective, perform
   operations, and earn a result. Progress and best scores are persisted.
2. **Endless BST:** respond to timed insert/delete prompts. Misses end the run;
   survival time is used as the score. A run can be saved and resumed.
3. **Sandbox:** select Binary Tree, BST, AVL, or Max Heap; optionally seed a
   random setup; select an operation page; provide parameters; inspect the
   resulting structure and event feedback. Undo and redo cover recent
   structure-changing operations.
4. **Traversal quiz:** start a traversal challenge and click rooms in the
   requested order.

### Controls

The GUI is mouse-first for menu selection and tree interaction. The sandbox
supports keyboard entry in its value fields; Enter repeats the selected
operation, Ctrl+Z undoes, Ctrl+Y redoes, and Escape returns to the prior menu.
Some campaign levels use specific drag or keyboard interactions, so the
on-screen prompt is authoritative for each challenge. The root README points
to the full control list and build instructions.

The application loads `data/levels.json` relative to its working directory.
Save files are also written relative to that directory. Launching from the
`vault heist` project folder avoids path ambiguity.

**Screenshot 2 - Campaign traversal challenge**

![Campaign traversal level](screenshots/02-campaign-level.png)

---

## Page 3 - System architecture

The project uses a small layered architecture to keep presentation separate
from data-structure behavior.

```text
┌────────────────────────────────────────┐
│ Raylib GUI: menus, input, drawing       │
│ gui/GameApp, LevelManager, main         │
└───────────────────┬────────────────────┘
                    │ actions / ModelView / events
┌───────────────────▼────────────────────┐
│ Game model: scenarios, actions, saves   │
│ RealGameModel implements GameModel      │
└─────────┬─────────────────────┬────────┘
          │                     │
┌─────────▼─────────┐  ┌────────▼─────────┐
│ Structures        │  │ Support          │
│ DynArray, trees,  │  │ EventLog,        │
│ BST, AVL, MaxHeap │  │ Validator, saves │
└───────────────────┘  └──────────────────┘

Data: data/levels.json       Tests: test/       Benchmarks: benchmarks/
```

### Layer responsibilities

- **GUI:** reads user input, draws views, manages navigation, and animates
  events. It does not implement tree rotations or heap sifting.
- **Game model:** loads scenarios, dispatches actions to the selected
  structure, constructs a display-oriented `ModelView`, stores status, and
  serializes/restores snapshots.
- **Data structures:** own nodes or array storage and implement operations.
  The BST is the base for AVL behavior; the AVL tree updates height and
  subtree-size metadata as it repairs balance.
- **Event log:** stores operation events for explanations and animations.
  Logging can be disabled to avoid measuring visualization overhead in
  benchmarks.
- **Level manager:** reads level metadata and resolves scenario IDs and
  campaign order from the JSON data file.
- **Validation and tests:** validate structural invariants and compare
  operation outcomes to expected sequences and edge cases.

The model/GUI boundary is represented by the `GameModel` interface and
`ModelView`. This makes the GUI consume a stable snapshot of nodes, edges, and
status rather than traversing internal structures directly.

---

## Page 4 - Data structures and algorithms

### Dynamic array

`DynArray<T>` owns a contiguous allocated buffer and grows its capacity when
full. Appending is amortized constant time; occasional growth copies the
existing elements. Indexed access is constant time. The project uses this
array for tree traversal results, events, and heap storage.

### Binary tree

`BinaryTree` manages nodes and supports recursive and iterative preorder,
inorder, postorder, and level-order traversals. It also provides height,
diameter, path lookup, lowest common ancestor (LCA), mirror/symmetry checks,
copying, and reconstruction from traversal pairs. Height uses leaf = 1 and
empty = 0. Traversals visit each node once.

### Binary search tree

`BST` inserts and searches by comparing the key with the current node, then
choosing left or right. Deletion handles zero, one, and two-child cases. It
also supports predecessor/successor and range queries. Its runtime depends on
height `h`: search, insert, and delete are `O(h)`, with worst case `O(n)` for a
skewed tree.

### AVL tree

`AVLTree` is a self-balancing BST. After insertions and deletions, it updates
height and subtree-size metadata and repairs nodes whose balance factor is
outside `[-1, 1]`. The four cases are left-left (single right rotation),
right-right (single left rotation), left-right (left then right), and
right-left (right then left). Height remains `O(log n)`, making search,
insert, delete, rank, and kth-element queries logarithmic.

### Max heap and heap sort

`MaxHeap` stores an active max heap at the start of an array. Bottom-up heap
construction calls sift-down from the last internal node toward the root.
Extraction moves the root maximum into a sorted region and repairs the active
heap. Repeating extraction yields ascending final order in the stored array.

**Screenshot 3 - AVL single-rotation challenge in progress**

![AVL single rotation challenge in progress](screenshots/03-avl-single-rotation-progress.png)

This image documents the level interface and tree state. It does not show the
completed rotation result.

---

## Page 5 - Complexity analysis

Let `n` be the number of elements and `h` the height of a tree. The table
describes the principal operation costs. Auxiliary space excludes storage for
the structure itself unless noted.

| Structure / operation | Time | Extra space | Notes |
|---|---:|---:|---|
| Dynamic array indexed access | `O(1)` | `O(1)` | Direct index |
| Dynamic array append | Amortized `O(1)`, worst `O(n)` | `O(n)` on growth | Capacity expansion copies elements |
| Binary tree traversal | `O(n)` | `O(h)` recursive; up to `O(n)` iterative | Visits each node |
| Binary tree height / diameter | `O(n)` | `O(h)` | Recursive postorder computation |
| Binary tree path / LCA | `O(n)` | `O(h)` | General tree has no key-order shortcut |
| BST search / insert / delete | `O(h)`, worst `O(n)` | `O(h)` | A sorted insertion sequence can skew it |
| BST range query | `O(n)` worst | `O(h + k)` result/stack | `k` is output size; pruning helps |
| AVL search / insert / delete | `O(log n)` | `O(log n)` | Rotations are constant work per repaired node |
| AVL rank / kth element | `O(log n)` | `O(log n)` | Uses subtree-size metadata |
| Heap build (bottom-up) | `O(n)` | `O(1)` extra | Sum of sift distances is linear |
| Heap insert / extract max | `O(log n)` | `O(1)` | Sift-up/down along height |
| Heap sort | `O(n log n)` | `O(1)` extra | In-place after input storage |

The difference between `O(h)` and `O(log n)` is central to the learning
objectives. A BST does not guarantee balance, so input order can materially
change its shape. AVL rotations maintain a logarithmic height invariant.
Bottom-up heap construction is linear, unlike inserting every element
individually, which is `O(n log n)` in the worst case.

---

## Page 6 - Correctness and invariants

The implementation uses explicit invariants to reason about correctness.

- **Binary tree ownership:** each node belongs to one parent link at most;
  clearing or replacing a tree releases its nodes. Traversal outputs should
  contain exactly the nodes reachable from the root.
- **BST ordering:** every key in a node's left subtree is smaller and every
  key in its right subtree is larger. Duplicate keys are rejected.
- **Parent links:** each child's parent pointer agrees with the pointer from
  its parent. The validator checks this alongside reachability.
- **AVL metadata:** node height equals one plus the larger child height;
  subtree size equals one plus the sizes of both children; balance factor is
  the left height minus the right height and remains within `[-1, 1]`.
- **Heap ordering:** every active parent is at least as large as each active
  child. The sorted region is ascending and begins with values no smaller than
  those remaining in the max heap.
- **Model state:** actions are accepted only when valid for the selected
  structure/mode. Snapshot restoration validates the reconstructed state.

Events are generated alongside mutations. For example, a search records
comparisons, a rotation records structural changes, and heap operations record
comparisons and swaps. The GUI consumes these events to explain how an action
progressed. This makes the event stream useful both for visualization and for
checking expected behavior in tests.

The `Validator` class checks structural reachability, parent links, BST order,
AVL balance/metadata, and heap validity. Validators are complementary to unit
tests: invariants catch broad classes of malformed states, while targeted
tests cover expected outcomes and boundary cases.

---

## Page 7 - Test strategy and results

The test programs are standalone C++ executables using the local `Tally` and
`CHECK` test helper. They do not require a third-party test framework. Tests
cover operations, edge cases, invariants, event behavior, and model-level
scenarios. The detailed case mapping and PowerShell compile commands are in
`docs/TEST_REPORT.md`.

| Test program | Focus | Recorded checks | Recorded result |
|---|---|---:|---|
| `test/binarytreetset.cpp` | Ownership, traversals, height/diameter, paths, LCA, symmetry, reconstruction, copy | 99 | 99 passed, 0 failed |
| `test/test_bst.cpp` | Insert/search/delete, ordering, links, range and order operations, degenerate input | 107 | 107 passed, 0 failed |
| `test/test_avl.cpp` | All rotation cases, deletion repair, metadata, rank/kth, sorted input | 1660 | 1660 passed, 0 failed |
| `test/test_heap.cpp` | Build, sift, insert/extract, sorted region, heap sort and edge cases | 247 | 247 passed, 0 failed |
| `test/test_gamemodel.cpp` | Scenarios, actions, views, snapshots, heap and campaign loading | 325 | 325 passed, 0 failed |

These are the project owner's recorded results, as currently stated in the
test report; they are not a fresh test run performed for this report. Re-run
the commands in `docs/TEST_REPORT.md` using the configured GCC toolchain
before final submission if the source has changed since the recorded run.

**Screenshot 4 - Invalid rotation drop feedback**

![Invalid rotation drop feedback](screenshots/04-avl-single-rotation-invalid-drop.png)

This is a GUI feedback example, not evidence of a completed AVL rotation.

---

## Page 8 - Benchmark method and results (Section 10)

The benchmark source is `benchmarks/bench.cpp`; the recorded output is
`docs/benchmark_results.txt`. It compares randomized and ordered inputs for
BST/AVL height and search cost, counts AVL rotations, compares a BST inorder
scan with AVL subtree-size order statistics, measures bottom-up heap build,
and compares sorting algorithms. The raw measurement table is preserved in
the text file so results can be traced back to recorded values.

### Representative recorded measurements

| Measurement | Input | Result |
|---|---|---|
| Tree height, `n=10,000` | Random | BST 32; AVL 16 |
| Tree height, `n=5,000` | Sorted | BST 5,000; AVL 13 |
| Search, 10,000 queries, `n=5,000` | Sorted | BST 2,422.183 average comparisons; AVL 11.360 |
| Search, 10,000 queries, `n=10,000` | Random | BST 16.802 average comparisons; AVL 12.594 |
| Heap build, `n=10,000` | Random | 18,771 comparisons; reported time 0.002 s |
| Heap sort, `n=10,000` | Random | 235,341 comparisons; 124,139 swaps; sorted = yes; reported time 0.004 s |
| Sorting comparison, `n=10,000` | Random | Insertion 25,777,202 comparisons; merge 120,432; quick 179,189; heap 235,336 |

These measurements illustrate the asymptotic behavior: ordered BST input
produces linear height and expensive searches, while AVL height stays small.
Heap sort has `O(n log n)` comparison growth and remains in-place. The table
also shows that comparison counts and elapsed time tell different stories;
very short measurements can be rounded to zero at the timer's resolution.

**Method and limitations.** The stored output lists counts and elapsed CPU
seconds from one local run. It does not record CPU model, operating system,
compiler version, optimization flags, repetitions, or confidence intervals.
Values are therefore illustrative, not a hardware-independent performance
claim. Treat `0.000` seconds as below the displayed precision, not as zero
work. Re-run under the same compiler and machine for a reproducible report.

---

## Page 9 - Benchmark discussion and visual demonstrations

The tree-height results expose the cost of unbalanced insertion directly. For
sorted keys, BST height grows with `n`, so a search may inspect a large fraction
of the tree. AVL insertion performs rotations that constrain height; in the
recorded runs, sorted inputs at 100, 1,000, and 5,000 elements produced AVL
heights 7, 10, and 13. This is consistent with logarithmic growth.

The heap build comparison count is near linear as input size grows, matching
bottom-up heap construction. Heap sort performs more comparisons as expected
for `O(n log n)` sorting. Across random, ascending, reverse, and duplicate
inputs, the recorded sorted flag is `yes`. In the sorting comparison, insertion
sort's comparisons grow sharply on 10,000 random values, while merge, quick,
and heap sort remain far lower in the recorded run. Timing at small sizes is
coarse, so comparisons provide the more stable comparison in this dataset.

### Required operation evidence

Capture each screen with enough context to show the operation and its result.
For a rotation, capture the tree before or during the challenge prompt and the
balanced result after the correct operation. Use deterministic seeded or
campaign scenarios when possible.

**Screenshot 5 - Rotation level result screen**

![Rotation level result screen](screenshots/05-avl-level-result.png)

The result screen records completion of level 3.2. The four specific rotation
result images are still needed if the assignment requires visual proof of each
case individually.

**Screenshot 6 - Heap construction before swaps**

![Heap build initial state](screenshots/06-heap-build-start.png)

**Screenshot 7 - Heap construction after swaps**

![Heap build completed state](screenshots/07-heap-build-result.png)

Together, screenshots 6 and 7 show the level's initial array and the completed
max heap.

**Screenshot 8 - AVL rotation case selector and initial tree**

![AVL rotation case selector](screenshots/08-avl-rotation-cases-prompt.png)

This demonstrates the LL, RR, LR, and RL controls. The tree visible here is
the starting state, not the completed output for all four cases.

---

## Page 10 - Completion, extension, and conclusion

Heap extraction, sift-down, and final ascending order are described in the
algorithm and benchmark sections. The supplied image set focuses on the game
interface, the rotation challenge, and heap construction. Images are labeled
according to what is visible in them; the rotation prompt and level result are
not described as four separate rotation outcomes.

### Adding levels

Level data is in `data/levels.json`. The authoring guide documents supported
fields and the workflow. In brief: add a unique `(act, number)` object, select
an existing scenario or add a model fixture, implement the interaction and
success/failure flow, then mark the level `implemented: true` only when it is
playable. Keep the GUI thin: route actions through the model so the tested
algorithm remains the source of behavior. Run the model tests after modifying
fixtures or action handling.

### Known limitations

Benchmark timing data currently lacks environment metadata and repeated-run
statistics. Manual GUI verification is reported in the test report but does
not include a per-level signed checklist. The supplied screenshot set shows
the interface, rotation-level interaction and result, and heap construction;
the report describes extraction, sift-down, and sorting in text and benchmark
results. These are evidence and reproducibility limits; the data-structure
test suite separately provides recorded automated check counts.

### Conclusion

Vault Heist connects standard data-structure algorithms to visible interaction.
Its architecture keeps rendering separate from mutation, the event stream
supports explanations, and the tests cover structure-level and model-level
behavior. Complexity analysis and benchmark data show why tree balance matters
and how heap operations support sorting. With the listed images inserted and
the local benchmark environment noted, this report documents the required
project architecture, algorithms, tests, measured results, and level extension
process.

### Submission checklist

- Include the source tree and runtime assets under `vault heist/`.
- Include this report and all eight supplied screenshots in `docs/screenshots/`.
- Include `docs/TEST_REPORT.md` and `docs/benchmark_results.txt`.
- Include `data/levels.json` and `data/LEVEL_AUTHORING.md`.
- Build and launch from the documented working directory; verify the ZIP
  extracts into a single clean project folder.
