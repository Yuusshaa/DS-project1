# Test Report

Generated from 1 TestKit log file(s).

## Summary

| Suite | Passed | Failed |
| --- | ---: | ---: |
| avl | 58 | 0 |
| bots | 250 | 0 |
| campaign-a | 42 | 0 |
| containers | 173 | 0 |
| cuts | 19 | 0 |
| flow | 31 | 0 |
| levels | 127 | 0 |
| mst | 45 | 0 |
| order | 54 | 0 |
| paths | 47 | 0 |
| random | 6 | 0 |
| score | 49 | 0 |
| traversal | 59 | 0 |
| validator | 80 | 0 |

**Total:** 1040 passed, 0 failed.


## avl

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| empty tree is balanced | true | true | PASS |
| empty tree has no root | true | true | PASS |
| first insert succeeds | true | true | PASS |
| duplicate insert rejected | true | true | PASS |
| duplicate keeps one node | 1 | 1 | PASS |
| insert rotation case key | true | true | PASS |
| insert rotation case key | true | true | PASS |
| insert rotation case key | true | true | PASS |
| detect unbalanced ancestor | true | true | PASS |
| classify rotation | true | true | PASS |
| apply LL rotation | true | true | PASS |
| balanced root value | 20 | 20 | PASS |
| rotation preserves AVL balance | true | true | PASS |
| rotation preserves node count | 3 | 3 | PASS |
| insert rotation case key | true | true | PASS |
| insert rotation case key | true | true | PASS |
| insert rotation case key | true | true | PASS |
| detect unbalanced ancestor | true | true | PASS |
| classify rotation | true | true | PASS |
| apply RR rotation | true | true | PASS |
| balanced root value | 20 | 20 | PASS |
| rotation preserves AVL balance | true | true | PASS |
| rotation preserves node count | 3 | 3 | PASS |
| insert rotation case key | true | true | PASS |
| insert rotation case key | true | true | PASS |
| insert rotation case key | true | true | PASS |
| detect unbalanced ancestor | true | true | PASS |
| classify rotation | true | true | PASS |
| apply LR child rotation | true | true | PASS |
| apply LR root rotation | true | true | PASS |
| balanced root value | 20 | 20 | PASS |
| rotation preserves AVL balance | true | true | PASS |
| rotation preserves node count | 3 | 3 | PASS |
| insert rotation case key | true | true | PASS |
| insert rotation case key | true | true | PASS |
| insert rotation case key | true | true | PASS |
| detect unbalanced ancestor | true | true | PASS |
| classify rotation | true | true | PASS |
| apply RL child rotation | true | true | PASS |
| apply RL root rotation | true | true | PASS |
| balanced root value | 20 | 20 | PASS |
| rotation preserves AVL balance | true | true | PASS |
| rotation preserves node count | 3 | 3 | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| insert subtree rotation key | true | true | PASS |
| rotate non-root subtree | true | true | PASS |
| rotation leaves tree root unchanged | 50 | 50 | PASS |
| subtree reattached beneath original parent | 20 | 20 | PASS |
| rotation preserves transferred subtree | 25 | 25 | PASS |
| non-root rotation preserves AVL balance | true | true | PASS |

## bots

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Level 0 perfect bot clears | true | true | PASS |
| Level 0 perfect bot earns three stars | 3 | 3 | PASS |
| Level 0 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 0 perfect bot has no assists | 0 | 0 | PASS |
| Level 0 perfect bot validates | true | true | PASS |
| Level 0 scene sizes stay synchronized | true | true | PASS |
| Level 1 perfect bot clears | true | true | PASS |
| Level 1 perfect bot earns three stars | 3 | 3 | PASS |
| Level 1 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 1 perfect bot has no assists | 0 | 0 | PASS |
| Level 1 perfect bot validates | true | true | PASS |
| Level 1 scene sizes stay synchronized | true | true | PASS |
| Level 2 perfect bot clears | true | true | PASS |
| Level 2 perfect bot earns three stars | 3 | 3 | PASS |
| Level 2 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 2 perfect bot has no assists | 0 | 0 | PASS |
| Level 2 perfect bot validates | true | true | PASS |
| Level 2 scene sizes stay synchronized | true | true | PASS |
| Level 3 perfect bot clears | true | true | PASS |
| Level 3 perfect bot earns three stars | 3 | 3 | PASS |
| Level 3 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 3 perfect bot has no assists | 0 | 0 | PASS |
| Level 3 perfect bot validates | true | true | PASS |
| Level 3 scene sizes stay synchronized | true | true | PASS |
| Level 4 perfect bot clears | true | true | PASS |
| Level 4 perfect bot earns three stars | 3 | 3 | PASS |
| Level 4 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 4 perfect bot has no assists | 0 | 0 | PASS |
| Level 4 perfect bot validates | true | true | PASS |
| Level 4 scene sizes stay synchronized | true | true | PASS |
| Level 5 perfect bot clears | true | true | PASS |
| Level 5 perfect bot earns three stars | 3 | 3 | PASS |
| Level 5 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 5 perfect bot has no assists | 0 | 0 | PASS |
| Level 5 perfect bot validates | true | true | PASS |
| Level 5 scene sizes stay synchronized | true | true | PASS |
| Level 6 perfect bot clears | true | true | PASS |
| Level 6 perfect bot earns three stars | 3 | 3 | PASS |
| Level 6 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 6 perfect bot has no assists | 0 | 0 | PASS |
| Level 6 perfect bot validates | true | true | PASS |
| Level 6 scene sizes stay synchronized | true | true | PASS |
| Level 7 perfect bot clears | true | true | PASS |
| Level 7 perfect bot earns three stars | 3 | 3 | PASS |
| Level 7 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 7 perfect bot has no assists | 0 | 0 | PASS |
| Level 7 perfect bot validates | true | true | PASS |
| Level 7 scene sizes stay synchronized | true | true | PASS |
| Level 8 perfect bot clears | true | true | PASS |
| Level 8 perfect bot earns three stars | 3 | 3 | PASS |
| Level 8 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 8 perfect bot has no assists | 0 | 0 | PASS |
| Level 8 perfect bot validates | true | true | PASS |
| Level 8 scene sizes stay synchronized | true | true | PASS |
| Level 9 perfect bot clears | true | true | PASS |
| Level 9 perfect bot earns three stars | 3 | 3 | PASS |
| Level 9 perfect bot has no mistakes | 0 | 0 | PASS |
| Level 9 perfect bot has no assists | 0 | 0 | PASS |
| Level 9 perfect bot validates | true | true | PASS |
| Level 9 scene sizes stay synchronized | true | true | PASS |
| Level 0 step bot clears | true | true | PASS |
| Level 0 step bot records assists | true | true | PASS |
| Level 0 step bot earns at most two stars | true | true | PASS |
| Level 0 step bot scene sizes stay synchronized | true | true | PASS |
| Level 0 run bot clears | true | true | PASS |
| Level 0 run bot records auto-run | true | true | PASS |
| Level 0 run bot earns at most one star | true | true | PASS |
| Level 0 run bot scene sizes stay synchronized | true | true | PASS |
| Level 1 step bot clears | true | true | PASS |
| Level 1 step bot records assists | true | true | PASS |
| Level 1 step bot earns at most two stars | true | true | PASS |
| Level 1 step bot scene sizes stay synchronized | true | true | PASS |
| Level 1 run bot clears | true | true | PASS |
| Level 1 run bot records auto-run | true | true | PASS |
| Level 1 run bot earns at most one star | true | true | PASS |
| Level 1 run bot scene sizes stay synchronized | true | true | PASS |
| Level 2 step bot clears | true | true | PASS |
| Level 2 step bot records assists | true | true | PASS |
| Level 2 step bot earns at most two stars | true | true | PASS |
| Level 2 step bot scene sizes stay synchronized | true | true | PASS |
| Level 2 run bot clears | true | true | PASS |
| Level 2 run bot records auto-run | true | true | PASS |
| Level 2 run bot earns at most one star | true | true | PASS |
| Level 2 run bot scene sizes stay synchronized | true | true | PASS |
| Level 3 step bot clears | true | true | PASS |
| Level 3 step bot records assists | true | true | PASS |
| Level 3 step bot earns at most two stars | true | true | PASS |
| Level 3 step bot scene sizes stay synchronized | true | true | PASS |
| Level 3 run bot clears | true | true | PASS |
| Level 3 run bot records auto-run | true | true | PASS |
| Level 3 run bot earns at most one star | true | true | PASS |
| Level 3 run bot scene sizes stay synchronized | true | true | PASS |
| Level 4 step bot clears | true | true | PASS |
| Level 4 step bot records assists | true | true | PASS |
| Level 4 step bot earns at most two stars | true | true | PASS |
| Level 4 step bot scene sizes stay synchronized | true | true | PASS |
| Level 4 run bot clears | true | true | PASS |
| Level 4 run bot records auto-run | true | true | PASS |
| Level 4 run bot earns at most one star | true | true | PASS |
| Level 4 run bot scene sizes stay synchronized | true | true | PASS |
| Level 5 step bot clears | true | true | PASS |
| Level 5 step bot records assists | true | true | PASS |
| Level 5 step bot earns at most two stars | true | true | PASS |
| Level 5 step bot scene sizes stay synchronized | true | true | PASS |
| Level 5 run bot clears | true | true | PASS |
| Level 5 run bot records auto-run | true | true | PASS |
| Level 5 run bot earns at most one star | true | true | PASS |
| Level 5 run bot scene sizes stay synchronized | true | true | PASS |
| Level 6 step bot clears | true | true | PASS |
| Level 6 step bot records assists | true | true | PASS |
| Level 6 step bot earns at most two stars | true | true | PASS |
| Level 6 step bot scene sizes stay synchronized | true | true | PASS |
| Level 6 run bot clears | true | true | PASS |
| Level 6 run bot records auto-run | true | true | PASS |
| Level 6 run bot earns at most one star | true | true | PASS |
| Level 6 run bot scene sizes stay synchronized | true | true | PASS |
| Level 7 step bot clears | true | true | PASS |
| Level 7 step bot records assists | true | true | PASS |
| Level 7 step bot earns at most two stars | true | true | PASS |
| Level 7 step bot scene sizes stay synchronized | true | true | PASS |
| Level 7 run bot clears | true | true | PASS |
| Level 7 run bot records auto-run | true | true | PASS |
| Level 7 run bot earns at most one star | true | true | PASS |
| Level 7 run bot scene sizes stay synchronized | true | true | PASS |
| Level 8 step bot clears | true | true | PASS |
| Level 8 step bot records assists | true | true | PASS |
| Level 8 step bot earns at most two stars | true | true | PASS |
| Level 8 step bot scene sizes stay synchronized | true | true | PASS |
| Level 8 run bot clears | true | true | PASS |
| Level 8 run bot records auto-run | true | true | PASS |
| Level 8 run bot earns at most one star | true | true | PASS |
| Level 8 run bot scene sizes stay synchronized | true | true | PASS |
| Level 9 step bot clears | true | true | PASS |
| Level 9 step bot records assists | true | true | PASS |
| Level 9 step bot earns at most two stars | true | true | PASS |
| Level 9 step bot scene sizes stay synchronized | true | true | PASS |
| Level 9 run bot clears | true | true | PASS |
| Level 9 run bot records auto-run | true | true | PASS |
| Level 9 run bot earns at most one star | true | true | PASS |
| Level 9 run bot scene sizes stay synchronized | true | true | PASS |
| Level 0 wrong input reaches failure | true | true | PASS |
| Level 0 failed run has zero stars | 0 | 0 | PASS |
| Level 0 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 0 restart returns to playing | true | true | PASS |
| Level 0 restart clears mistakes | 0 | 0 | PASS |
| Level 0 restart clears heat | 0 | 0 | PASS |
| Level 0 restart restores scene sizes | true | true | PASS |
| Level 0 single mistake is retained | 1 | 1 | PASS |
| Level 0 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 0 one-mistake bot clears and validates | true | true | PASS |
| Level 1 wrong input reaches failure | true | true | PASS |
| Level 1 failed run has zero stars | 0 | 0 | PASS |
| Level 1 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 1 restart returns to playing | true | true | PASS |
| Level 1 restart clears mistakes | 0 | 0 | PASS |
| Level 1 restart clears heat | 0 | 0 | PASS |
| Level 1 restart restores scene sizes | true | true | PASS |
| Level 1 single mistake is retained | 1 | 1 | PASS |
| Level 1 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 1 one-mistake bot clears and validates | true | true | PASS |
| Level 2 wrong input reaches failure | true | true | PASS |
| Level 2 failed run has zero stars | 0 | 0 | PASS |
| Level 2 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 2 restart returns to playing | true | true | PASS |
| Level 2 restart clears mistakes | 0 | 0 | PASS |
| Level 2 restart clears heat | 0 | 0 | PASS |
| Level 2 restart restores scene sizes | true | true | PASS |
| Level 2 single mistake is retained | 1 | 1 | PASS |
| Level 2 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 2 one-mistake bot clears and validates | true | true | PASS |
| Level 3 wrong input reaches failure | true | true | PASS |
| Level 3 failed run has zero stars | 0 | 0 | PASS |
| Level 3 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 3 restart returns to playing | true | true | PASS |
| Level 3 restart clears mistakes | 0 | 0 | PASS |
| Level 3 restart clears heat | 0 | 0 | PASS |
| Level 3 restart restores scene sizes | true | true | PASS |
| Level 3 single mistake is retained | 1 | 1 | PASS |
| Level 3 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 3 one-mistake bot clears and validates | true | true | PASS |
| Level 4 wrong input reaches failure | true | true | PASS |
| Level 4 failed run has zero stars | 0 | 0 | PASS |
| Level 4 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 4 restart returns to playing | true | true | PASS |
| Level 4 restart clears mistakes | 0 | 0 | PASS |
| Level 4 restart clears heat | 0 | 0 | PASS |
| Level 4 restart restores scene sizes | true | true | PASS |
| Level 4 single mistake is retained | 1 | 1 | PASS |
| Level 4 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 4 one-mistake bot clears and validates | true | true | PASS |
| Level 5 wrong input reaches failure | true | true | PASS |
| Level 5 failed run has zero stars | 0 | 0 | PASS |
| Level 5 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 5 restart returns to playing | true | true | PASS |
| Level 5 restart clears mistakes | 0 | 0 | PASS |
| Level 5 restart clears heat | 0 | 0 | PASS |
| Level 5 restart restores scene sizes | true | true | PASS |
| Level 5 single mistake is retained | 1 | 1 | PASS |
| Level 5 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 5 one-mistake bot clears and validates | true | true | PASS |
| Level 6 wrong input reaches failure | true | true | PASS |
| Level 6 failed run has zero stars | 0 | 0 | PASS |
| Level 6 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 6 restart returns to playing | true | true | PASS |
| Level 6 restart clears mistakes | 0 | 0 | PASS |
| Level 6 restart clears heat | 0 | 0 | PASS |
| Level 6 restart restores scene sizes | true | true | PASS |
| Level 6 single mistake is retained | 1 | 1 | PASS |
| Level 6 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 6 one-mistake bot clears and validates | true | true | PASS |
| Level 7 wrong input reaches failure | true | true | PASS |
| Level 7 failed run has zero stars | 0 | 0 | PASS |
| Level 7 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 7 restart returns to playing | true | true | PASS |
| Level 7 restart clears mistakes | 0 | 0 | PASS |
| Level 7 restart clears heat | 0 | 0 | PASS |
| Level 7 restart restores scene sizes | true | true | PASS |
| Level 7 single mistake is retained | 1 | 1 | PASS |
| Level 7 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 7 one-mistake bot clears and validates | true | true | PASS |
| Level 8 wrong input reaches failure | true | true | PASS |
| Level 8 failed run has zero stars | 0 | 0 | PASS |
| Level 8 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 8 restart returns to playing | true | true | PASS |
| Level 8 restart clears mistakes | 0 | 0 | PASS |
| Level 8 restart clears heat | 0 | 0 | PASS |
| Level 8 restart restores scene sizes | true | true | PASS |
| Level 8 single mistake is retained | 1 | 1 | PASS |
| Level 8 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 8 one-mistake bot clears and validates | true | true | PASS |
| Level 9 wrong input reaches failure | true | true | PASS |
| Level 9 failed run has zero stars | 0 | 0 | PASS |
| Level 9 wrong-input scene sizes stay synchronized | true | true | PASS |
| Level 9 restart returns to playing | true | true | PASS |
| Level 9 restart clears mistakes | 0 | 0 | PASS |
| Level 9 restart clears heat | 0 | 0 | PASS |
| Level 9 restart restores scene sizes | true | true | PASS |
| Level 9 single mistake is retained | 1 | 1 | PASS |
| Level 9 one-mistake bot earns two stars | 2 | 2 | PASS |
| Level 9 one-mistake bot clears and validates | true | true | PASS |
| Level 0 survives 2000 random input calls | true | true | PASS |
| Level 1 survives 2000 random input calls | true | true | PASS |
| Level 2 survives 2000 random input calls | true | true | PASS |
| Level 3 survives 2000 random input calls | true | true | PASS |
| Level 4 survives 2000 random input calls | true | true | PASS |
| Level 5 survives 2000 random input calls | true | true | PASS |
| Level 6 survives 2000 random input calls | true | true | PASS |
| Level 7 survives 2000 random input calls | true | true | PASS |
| Level 8 survives 2000 random input calls | true | true | PASS |
| Level 9 survives 2000 random input calls | true | true | PASS |

## campaign-a

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Expected lookup contains level 2.1 cost | true | true | PASS |
| Level 2.1 shortest route cost | 15 | 15 | PASS |
| Expected lookup contains level 2.1 path | true | true | PASS |
| Level 2.1 route matches expected path | true | true | PASS |
| Expected lookup contains level 2.2 round 1 distances | true | true | PASS |
| Level 2.2 distances match expected outputs | true | true | PASS |
| Expected lookup contains level 2.2 cycle flag | true | true | PASS |
| Level 2.2 reachable negative cycle | 1 | 1 | PASS |
| Expected lookup contains level 3.1 MST weight | true | true | PASS |
| Level 3.1 Kruskal weight | 42 | 42 | PASS |
| Expected lookup contains level 3.1 MST edges | true | true | PASS |
| Level 3.1 MST edge set matches expected output | true | true | PASS |
| Expected lookup contains level 3.2 MST weight | true | true | PASS |
| Level 3.2 Prim weight | 37 | 37 | PASS |
| Expected lookup contains level 3.2 MST edges | true | true | PASS |
| Level 3.2 MST edge set matches expected output | true | true | PASS |
| Expected lookup contains level 4.1 stuck count | true | true | PASS |
| Level 4.1 round 2 remaining count | 5 | 5 | PASS |
| Expected lookup contains level 4.2 round 1 status | true | true | PASS |
| Level 4.2 round 1 is bipartite | 1 | 1 | PASS |
| Expected lookup contains level 4.2 round 2 status | true | true | PASS |
| Level 4.2 round 2 is not bipartite | 0 | 0 | PASS |
| Level 2.1 wrong settlement counts as mistake | 1 | 1 | PASS |
| Level 2.1 bot completes optimal route | true | true | PASS |
| Level 2.1 heat includes the mistake penalty | 17 | 17 | PASS |
| Level 2.1 route cost equals reference | 15 | 15 | PASS |
| Level 2.1 final validation passes | true | true | PASS |
| Level 2.1 scene includes every graph vertex | 7 | 7 | PASS |
| Level 2.1 scene includes state panels | true | true | PASS |
| Level 2.2 wrong relaxation decision counts as mistake | 1 | 1 | PASS |
| Level 2.2 bot detects reachable negative cycle | true | true | PASS |
| Level 2.2 final validation passes | true | true | PASS |
| Level 2.2 scene matches current graph | 10 | 10 | PASS |
| Level 2.2 exposes explicit round transition | true | true | PASS |
| Level 2.2 explicit transition reaches result | true | true | PASS |
| Level 3.1 invalid edge pick counts as mistake | 1 | 1 | PASS |
| Level 3.1 Kruskal controller clears | true | true | PASS |
| Level 3.1 final validation passes | true | true | PASS |
| Level 3.1 scene includes all streets | 12 | 12 | PASS |
| Level 3.2 Prim controller clears | true | true | PASS |
| Level 3.2 final validation passes | true | true | PASS |
| Level 3.2 crossing-edge panel exists | true | true | PASS |

## containers

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Vec starts empty | true | true | PASS |
| Vec grows and preserves aliased push value | 0 | 0 | PASS |
| Vec size after growth | 9 | 9 | PASS |
| Vec back | 0 | 0 | PASS |
| Vec pop | 0 | 0 | PASS |
| Vec size after pop | 8 | 8 | PASS |
| Vec copy is deep | 0 | 0 | PASS |
| Vec copy assignment | 0 | 0 | PASS |
| Vec assignment is deep | 0 | 0 | PASS |
| Vec assignment copies contents | 3 | 3 | PASS |
| Vec self assignment | 3 | 3 | PASS |
| Vec insertAt shifts right | 42 | 42 | PASS |
| Vec insertAt retains following item | 2 | 2 | PASS |
| Vec removeAt shifts left | 2 | 2 | PASS |
| Vec indexOf | 5 | 5 | PASS |
| Vec contains | true | true | PASS |
| Vec absent indexOf | -1 | -1 | PASS |
| Vec resize grows | 10 | 10 | PASS |
| Vec resize fill | -1 | -1 | PASS |
| Vec resize truncates | 3 | 3 | PASS |
| Vec assign size | 4 | 4 | PASS |
| Vec assign fill | 6 | 6 | PASS |
| Vec clear | true | true | PASS |
| Vec empty pop returns default | 0 | 0 | PASS |
| Queue starts empty | true | true | PASS |
| Queue empty pop returns default | 0 | 0 | PASS |
| Queue size | 100 | 100 | PASS |
| Queue front | 0 | 0 | PASS |
| Queue at is relative to front | 50 | 50 | PASS |
| Queue FIFO pop | 0 | 0 | PASS |
| Queue FIFO pop | 1 | 1 | PASS |
| Queue FIFO pop | 2 | 2 | PASS |
| Queue FIFO pop | 3 | 3 | PASS |
| Queue FIFO pop | 4 | 4 | PASS |
| Queue FIFO pop | 5 | 5 | PASS |
| Queue FIFO pop | 6 | 6 | PASS |
| Queue FIFO pop | 7 | 7 | PASS |
| Queue FIFO pop | 8 | 8 | PASS |
| Queue FIFO pop | 9 | 9 | PASS |
| Queue FIFO pop | 10 | 10 | PASS |
| Queue FIFO pop | 11 | 11 | PASS |
| Queue FIFO pop | 12 | 12 | PASS |
| Queue FIFO pop | 13 | 13 | PASS |
| Queue FIFO pop | 14 | 14 | PASS |
| Queue FIFO pop | 15 | 15 | PASS |
| Queue FIFO pop | 16 | 16 | PASS |
| Queue FIFO pop | 17 | 17 | PASS |
| Queue FIFO pop | 18 | 18 | PASS |
| Queue FIFO pop | 19 | 19 | PASS |
| Queue FIFO pop | 20 | 20 | PASS |
| Queue FIFO pop | 21 | 21 | PASS |
| Queue FIFO pop | 22 | 22 | PASS |
| Queue FIFO pop | 23 | 23 | PASS |
| Queue FIFO pop | 24 | 24 | PASS |
| Queue FIFO pop | 25 | 25 | PASS |
| Queue FIFO pop | 26 | 26 | PASS |
| Queue FIFO pop | 27 | 27 | PASS |
| Queue FIFO pop | 28 | 28 | PASS |
| Queue FIFO pop | 29 | 29 | PASS |
| Queue FIFO pop | 30 | 30 | PASS |
| Queue FIFO pop | 31 | 31 | PASS |
| Queue FIFO pop | 32 | 32 | PASS |
| Queue FIFO pop | 33 | 33 | PASS |
| Queue FIFO pop | 34 | 34 | PASS |
| Queue FIFO pop | 35 | 35 | PASS |
| Queue FIFO pop | 36 | 36 | PASS |
| Queue size after pops | 63 | 63 | PASS |
| Queue remains FIFO after append | 37 | 37 | PASS |
| Queue drains in order | 37 | 37 | PASS |
| Queue drains in order | 38 | 38 | PASS |
| Queue drains in order | 39 | 39 | PASS |
| Queue drains in order | 40 | 40 | PASS |
| Queue drains in order | 41 | 41 | PASS |
| Queue drains in order | 42 | 42 | PASS |
| Queue drains in order | 43 | 43 | PASS |
| Queue drains in order | 44 | 44 | PASS |
| Queue drains in order | 45 | 45 | PASS |
| Queue drains in order | 46 | 46 | PASS |
| Queue drains in order | 47 | 47 | PASS |
| Queue drains in order | 48 | 48 | PASS |
| Queue drains in order | 49 | 49 | PASS |
| Queue drains in order | 50 | 50 | PASS |
| Queue drains in order | 51 | 51 | PASS |
| Queue drains in order | 52 | 52 | PASS |
| Queue drains in order | 53 | 53 | PASS |
| Queue drains in order | 54 | 54 | PASS |
| Queue drains in order | 55 | 55 | PASS |
| Queue drains in order | 56 | 56 | PASS |
| Queue drains in order | 57 | 57 | PASS |
| Queue drains in order | 58 | 58 | PASS |
| Queue drains in order | 59 | 59 | PASS |
| Queue drains in order | 60 | 60 | PASS |
| Queue drains in order | 61 | 61 | PASS |
| Queue drains in order | 62 | 62 | PASS |
| Queue drains in order | 63 | 63 | PASS |
| Queue drains in order | 64 | 64 | PASS |
| Queue drains in order | 65 | 65 | PASS |
| Queue drains in order | 66 | 66 | PASS |
| Queue drains in order | 67 | 67 | PASS |
| Queue drains in order | 68 | 68 | PASS |
| Queue drains in order | 69 | 69 | PASS |
| Queue drains in order | 70 | 70 | PASS |
| Queue drains in order | 71 | 71 | PASS |
| Queue drains in order | 72 | 72 | PASS |
| Queue drains in order | 73 | 73 | PASS |
| Queue drains in order | 74 | 74 | PASS |
| Queue drains in order | 75 | 75 | PASS |
| Queue drains in order | 76 | 76 | PASS |
| Queue drains in order | 77 | 77 | PASS |
| Queue drains in order | 78 | 78 | PASS |
| Queue drains in order | 79 | 79 | PASS |
| Queue drains in order | 80 | 80 | PASS |
| Queue drains in order | 81 | 81 | PASS |
| Queue drains in order | 82 | 82 | PASS |
| Queue drains in order | 83 | 83 | PASS |
| Queue drains in order | 84 | 84 | PASS |
| Queue drains in order | 85 | 85 | PASS |
| Queue drains in order | 86 | 86 | PASS |
| Queue drains in order | 87 | 87 | PASS |
| Queue drains in order | 88 | 88 | PASS |
| Queue drains in order | 89 | 89 | PASS |
| Queue drains in order | 90 | 90 | PASS |
| Queue drains in order | 91 | 91 | PASS |
| Queue drains in order | 92 | 92 | PASS |
| Queue drains in order | 93 | 93 | PASS |
| Queue drains in order | 94 | 94 | PASS |
| Queue drains in order | 95 | 95 | PASS |
| Queue drains in order | 96 | 96 | PASS |
| Queue drains in order | 97 | 97 | PASS |
| Queue drains in order | 98 | 98 | PASS |
| Queue drains in order | 99 | 99 | PASS |
| Queue drains in order | 100 | 100 | PASS |
| Queue empty after drain | true | true | PASS |
| Queue clear | true | true | PASS |
| MinHeap size | 4 | 4 | PASS |
| MinHeap top key | 1 | 1 | PASS |
| MinHeap top tie by a | 1 | 1 | PASS |
| MinHeap top tie by b | 2 | 2 | PASS |
| MinHeap pop order | true | true | PASS |
| MinHeap pop order | true | true | PASS |
| MinHeap pop order | true | true | PASS |
| MinHeap empty pop defaults | true | true | PASS |
| MinHeap clear | true | true | PASS |
| mergeSort orders keys | 1 | 1 | PASS |
| mergeSort preserves equal-key order one | 1 | 1 | PASS |
| mergeSort preserves equal-key order two | 3 | 3 | PASS |
| mergeSort preserves equal-key order three | 5 | 5 | PASS |
| mergeSort handles final key | 3 | 3 | PASS |
| first vertex gets stable id zero | 0 | 0 | PASS |
| first edge gets stable id zero | 0 | 0 | PASS |
| Graph vertex count | 4 | 4 | PASS |
| Graph edge count | 4 | 4 | PASS |
| Graph vertex label | C | C | PASS |
| Undirected edge appears in both adjacency lists | true | true | PASS |
| Directed edge preserves direction | true | true | PASS |
| Parallel edges return first edge id | 1 | 1 | PASS |
| Adjacency sorted by destination then edge id | 1 | 1 | PASS |
| Second parallel edge follows first | 2 | 2 | PASS |
| Degree counts adjacency entries | 3 | 3 | PASS |
| Directed out degree | 2 | 2 | PASS |
| In degree includes directed incoming arcs | 3 | 3 | PASS |
| Matrix entry respects direction | 0 | 0 | PASS |
| Matrix weight uses first matching edge | 3 | 3 | PASS |
| Missing matrix weight is zero | 0 | 0 | PASS |
| Mixed graph is neither fully directed nor undirected | true | true | PASS |
| otherEnd returns opposite endpoint | 2 | 2 | PASS |
| Graph detects negative edge weight | true | true | PASS |
| TraceLog size | 2 | 2 | PASS |
| TraceLog line | finish | finish | PASS |
| TraceLog clear | 0 | 0 | PASS |
| Integer list formatting | [0, 2, 5] | [0, 2, 5] | PASS |
| Label list formatting | [A, C, D] | [A, C, D] | PASS |
| Formatted trace line | edge 3: 7 | edge 3: 7 | PASS |

## cuts

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Low-link search begins with empty stack | true | true | PASS |
| Low-link first micro-step discovers a root | true | true | PASS |
| Low-link root discovery number | 1 | 1 | PASS |
| Low-link machine finishes | true | true | PASS |
| Path has three bridges | 3 | 3 | PASS |
| Path vertices one and two are articulation points | true | true | PASS |
| Path cuts match removal-and-recount oracle | true | true | PASS |
| Path bridge IDs are sorted | 0 | 0 | PASS |
| Path articulation IDs are sorted | 1 | 1 | PASS |
| Cycle has no bridges | 0 | 0 | PASS |
| Cycle has no articulation points | 0 | 0 | PASS |
| Cycle cuts match removal-and-recount oracle | true | true | PASS |
| Parallel parent edges are not bridges | 1 | 1 | PASS |
| Only edge to final vertex is bridge | 2 | 2 | PASS |
| Parallel-edge articulation point | 1 | 1 | PASS |
| Parallel-edge result matches removal oracle | true | true | PASS |
| Disconnected paths return all bridges | 3 | 3 | PASS |
| Disconnected roots have discovery numbers | 5 | 5 | PASS |
| Disconnected result matches removal oracle | true | true | PASS |

## flow

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Edmonds-Karp finds first shortest path length | 4 | 4 | PASS |
| Edmonds-Karp first path tie-break begins at A | 1 | 1 | PASS |
| Edmonds-Karp first bottleneck | 1 | 1 | PASS |
| Edmonds-Karp accepts first augmenting path | true | true | PASS |
| Edmonds-Karp first augmentation value | 1 | 1 | PASS |
| Edmonds-Karp forward residual is exhausted | 0 | 0 | PASS |
| Edmonds-Karp reverse residual is available | 1 | 1 | PASS |
| Edmonds-Karp finds longer rerouting path | 6 | 6 | PASS |
| Edmonds-Karp reroutes through reverse residual | 1 | 1 | PASS |
| Edmonds-Karp reverse-edge path is valid | true | true | PASS |
| Edmonds-Karp applies reverse residual edge | true | true | PASS |
| Reverse augmentation cancels prior edge flow | 0 | 0 | PASS |
| Edmonds-Karp maximum flow value | 2 | 2 | PASS |
| Edmonds-Karp counts augmentations | 2 | 2 | PASS |
| Edmonds-Karp has no remaining augmenting path | true | true | PASS |
| Final flow is feasible | true | true | PASS |
| Minimum cut capacity equals maximum flow | 2 | 2 | PASS |
| Edmonds-Karp rejects non-residual path | true | true | PASS |
| Edmonds-Karp rejects invalid path without changing flow | true | true | PASS |
| Invalid path leaves flow zero | 0 | 0 | PASS |
| Flow wrapper returns max-flow value | 2 | 2 | PASS |
| Flow wrapper returns min-cut capacity | 2 | 2 | PASS |
| Flow wrapper returns two augmentations | 2 | 2 | PASS |
| Flow wrapper result satisfies capacity/conservation | true | true | PASS |
| No-path network has zero flow | 0 | 0 | PASS |
| No-path network cut is zero | 0 | 0 | PASS |
| Residual tie-break setup path augments | true | true | PASS |
| Residual tie-break path augments | true | true | PASS |
| Residual tie-break prefers lower edge id before direction | 0 | 0 | PASS |
| Residual tie-break leaves higher edge id unused | 0 | 0 | PASS |
| Residual tie-break preserves maximum flow | 2 | 2 | PASS |

## levels

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Level 0 has non-empty info | true | true | PASS |
| Level 0 round count | 1 | 1 | PASS |
| Level 0 route flag | true | true | PASS |
| Level 0 round 1 vertex count | 6 | 6 | PASS |
| Level 0 round 1 edge count | 8 | 8 | PASS |
| Level 0 round 1 geometry and adjacency | true | true | PASS |
| Level 1 has non-empty info | true | true | PASS |
| Level 1 round count | 1 | 1 | PASS |
| Level 1 route flag | true | true | PASS |
| Level 1 round 1 vertex count | 10 | 10 | PASS |
| Level 1 round 1 edge count | 8 | 8 | PASS |
| Level 1 round 1 geometry and adjacency | true | true | PASS |
| Level 2 has non-empty info | true | true | PASS |
| Level 2 round count | 1 | 1 | PASS |
| Level 2 route flag | true | true | PASS |
| Level 2 round 1 vertex count | 7 | 7 | PASS |
| Level 2 round 1 edge count | 10 | 10 | PASS |
| Level 2 round 1 geometry and adjacency | true | true | PASS |
| Level 3 has non-empty info | true | true | PASS |
| Level 3 round count | 2 | 2 | PASS |
| Level 3 route flag | true | true | PASS |
| Level 3 round 1 vertex count | 8 | 8 | PASS |
| Level 3 round 1 edge count | 9 | 9 | PASS |
| Level 3 round 1 geometry and adjacency | true | true | PASS |
| Level 3 round 2 vertex count | 8 | 8 | PASS |
| Level 3 round 2 edge count | 10 | 10 | PASS |
| Level 3 round 2 geometry and adjacency | true | true | PASS |
| Level 4 has non-empty info | true | true | PASS |
| Level 4 round count | 1 | 1 | PASS |
| Level 4 route flag | true | true | PASS |
| Level 4 round 1 vertex count | 7 | 7 | PASS |
| Level 4 round 1 edge count | 12 | 12 | PASS |
| Level 4 round 1 geometry and adjacency | true | true | PASS |
| Level 5 has non-empty info | true | true | PASS |
| Level 5 round count | 1 | 1 | PASS |
| Level 5 route flag | true | true | PASS |
| Level 5 round 1 vertex count | 7 | 7 | PASS |
| Level 5 round 1 edge count | 10 | 10 | PASS |
| Level 5 round 1 geometry and adjacency | true | true | PASS |
| Level 6 has non-empty info | true | true | PASS |
| Level 6 round count | 2 | 2 | PASS |
| Level 6 route flag | true | true | PASS |
| Level 6 round 1 vertex count | 7 | 7 | PASS |
| Level 6 round 1 edge count | 8 | 8 | PASS |
| Level 6 round 1 geometry and adjacency | true | true | PASS |
| Level 6 round 2 vertex count | 7 | 7 | PASS |
| Level 6 round 2 edge count | 9 | 9 | PASS |
| Level 6 round 2 geometry and adjacency | true | true | PASS |
| Level 7 has non-empty info | true | true | PASS |
| Level 7 round count | 2 | 2 | PASS |
| Level 7 route flag | true | true | PASS |
| Level 7 round 1 vertex count | 8 | 8 | PASS |
| Level 7 round 1 edge count | 8 | 8 | PASS |
| Level 7 round 1 geometry and adjacency | true | true | PASS |
| Level 7 round 2 vertex count | 8 | 8 | PASS |
| Level 7 round 2 edge count | 9 | 9 | PASS |
| Level 7 round 2 geometry and adjacency | true | true | PASS |
| Level 8 has non-empty info | true | true | PASS |
| Level 8 round count | 1 | 1 | PASS |
| Level 8 route flag | true | true | PASS |
| Level 8 round 1 vertex count | 8 | 8 | PASS |
| Level 8 round 1 edge count | 9 | 9 | PASS |
| Level 8 round 1 geometry and adjacency | true | true | PASS |
| Level 9 has non-empty info | true | true | PASS |
| Level 9 round count | 1 | 1 | PASS |
| Level 9 route flag | true | true | PASS |
| Level 9 round 1 vertex count | 6 | 6 | PASS |
| Level 9 round 1 edge count | 8 | 8 | PASS |
| Level 9 round 1 geometry and adjacency | true | true | PASS |
| Level 0 controller is registered | true | true | PASS |
| Level 0 initial scene matches graph | true | true | PASS |
| Level 1 controller is registered | true | true | PASS |
| Level 1 initial scene matches graph | true | true | PASS |
| Level 2 controller is registered | true | true | PASS |
| Level 2 initial scene matches graph | true | true | PASS |
| Level 3 controller is registered | true | true | PASS |
| Level 3 initial scene matches graph | true | true | PASS |
| Level 4 controller is registered | true | true | PASS |
| Level 4 initial scene matches graph | true | true | PASS |
| Level 5 controller is registered | true | true | PASS |
| Level 5 initial scene matches graph | true | true | PASS |
| Level 6 controller is registered | true | true | PASS |
| Level 6 initial scene matches graph | true | true | PASS |
| Level 7 controller is registered | true | true | PASS |
| Level 7 initial scene matches graph | true | true | PASS |
| Level 8 controller is registered | true | true | PASS |
| Level 8 initial scene matches graph | true | true | PASS |
| Level 9 controller is registered | true | true | PASS |
| Level 9 initial scene matches graph | true | true | PASS |
| Level 1.1 degree of Bank | 3 | 3 | PASS |
| Level 1.1 degree of Mall | 3 | 3 | PASS |
| Level 1.1 directed Mall-Docks matrix | 1 | 1 | PASS |
| Level 1.1 reverse Docks-Mall matrix | 0 | 0 | PASS |
| Level 1.2 connected components | 3 | 3 | PASS |
| Level 1.2 cycle exists | true | true | PASS |
| Expected route cost exists | true | true | PASS |
| Level 2.1 optimal route cost | 15 | 15 | PASS |
| Expected route list exists | true | true | PASS |
| Level 2.1 expected path matches machine path | true | true | PASS |
| Expected Bellman-Ford distances exist | true | true | PASS |
| Level 2.2 distances match expected | true | true | PASS |
| Round one ignores unreachable negative cycle | true | true | PASS |
| Expected cycle flag exists | true | true | PASS |
| Level 2.2 detects reachable cycle | 1 | 1 | PASS |
| Expected level 3.1 weight exists | true | true | PASS |
| Level 3.1 MST weight | 42 | 42 | PASS |
| Expected level 3.1 edge set exists | true | true | PASS |
| Level 3.1 MST edge set matches | true | true | PASS |
| Expected level 3.2 weight exists | true | true | PASS |
| Level 3.2 MST weight | 37 | 37 | PASS |
| Expected level 3.2 edge set exists | true | true | PASS |
| Level 3.2 MST edge set matches | true | true | PASS |
| Level 4.1 round one is a DAG | true | true | PASS |
| Expected level 4.1 stuck count exists | 5 | 5 | PASS |
| Level 4.1 round two blocked vertices | 5 | 5 | PASS |
| Level 4.1 round two cycle is valid | true | true | PASS |
| Expected level 4.2 first status exists | true | true | PASS |
| Level 4.2 round one is bipartite | 1 | 1 | PASS |
| Expected level 4.2 second status exists | true | true | PASS |
| Level 4.2 round two is not bipartite | 0 | 0 | PASS |
| Level 4.2 odd-cycle certificate is valid | true | true | PASS |
| Expected bridge ids exist | true | true | PASS |
| Level 5.1 bridges match expected | true | true | PASS |
| Expected articulation ids exist | true | true | PASS |
| Level 5.1 articulation points match expected | true | true | PASS |
| Expected level 5.2 flow exists | true | true | PASS |
| Level 5.2 maximum flow | 14 | 14 | PASS |

## mst

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Kruskal edge count | 7 | 7 | PASS |
| Kruskal sorts lightest first | 0 | 0 | PASS |
| Kruskal tie-breaks by edge id | 1 | 1 | PASS |
| Kruskal starts with one component per vertex | 5 | 5 | PASS |
| Kruskal picks current minimum | true | true | PASS |
| Kruskal rejects a heavier pick | true | true | PASS |
| Kruskal rejects a heavy edge processing attempt | true | true | PASS |
| Kruskal invalid pick leaves state unchanged | accepted=[] weight=0 components=5 status=[0, 0, 0, 0, 0, 0, 0] | accepted=[] weight=0 components=5 status=[0, 0, 0, 0, 0, 0, 0] | PASS |
| Kruskal finishes | true | true | PASS |
| Kruskal returns a spanning tree | true | true | PASS |
| Kruskal tree edge count | 4 | 4 | PASS |
| Kruskal total weight | 13 | 13 | PASS |
| Kruskal edge weights sum to reported total | 13 | 13 | PASS |
| Kruskal accepted edges connect all components | 1 | 1 | PASS |
| Kruskal correctly rejects cycle edge | 2 | 2 | PASS |
| Kruskal union-find joins accepted endpoints | 0 | 0 | PASS |
| Kruskal wrapper reports spanning tree | true | true | PASS |
| Kruskal wrapper total | 13 | 13 | PASS |
| Prim starts with selected vertex in tree | true | true | PASS |
| Prim marks incident edge as crossing | true | true | PASS |
| Prim recognizes cheapest crossing edge | true | true | PASS |
| Prim rejects a non-minimum crossing edge | true | true | PASS |
| Prim rejects invalid edge addition | true | true | PASS |
| Prim invalid choice preserves empty tree | 0 | 0 | PASS |
| Prim adds the lightest crossing edge | true | true | PASS |
| Prim grows to vertex one | true | true | PASS |
| Prim spans connected graph | true | true | PASS |
| Prim finishes connected graph | true | true | PASS |
| Prim tree edge count | 4 | 4 | PASS |
| Prim total weight | 13 | 13 | PASS |
| Prim edge weights sum to reported total | 13 | 13 | PASS |
| Prim wrapper reports spanning tree | true | true | PASS |
| Prim wrapper reports component count | 1 | 1 | PASS |
| Kruskal and Prim weights agree | 13 | 13 | PASS |
| Equal-weight Kruskal still creates tree | 2 | 2 | PASS |
| Equal-weight Prim still creates tree | 2 | 2 | PASS |
| Equal-weight MST totals agree | 2 | 2 | PASS |
| Disconnected Kruskal reports no spanning tree | true | true | PASS |
| Disconnected Kruskal returns a forest | 2 | 2 | PASS |
| Disconnected Kruskal component count | 2 | 2 | PASS |
| Disconnected Kruskal ignores self-loop | 3 | 3 | PASS |
| Disconnected Prim reports not spanning | true | true | PASS |
| Prim returns only start component tree | 1 | 1 | PASS |
| Prim start component weight | 2 | 2 | PASS |
| Prim reports graph component count | 2 | 2 | PASS |

## order

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Kahn starts with two zero-indegree vertices | 2 | 2 | PASS |
| Kahn initial ready list is ascending | 0 | 0 | PASS |
| Kahn identifies available vertex | true | true | PASS |
| Kahn rejects unavailable vertex | true | true | PASS |
| Kahn rejects unavailable take | true | true | PASS |
| Kahn invalid take leaves state unchanged | ready=[0, 1] order=[] indegree=[0, 0, 1, 2, 1, 3] removed=[0, 0, 0, 0, 0, 0] | ready=[0, 1] order=[] indegree=[0, 0, 1, 2, 1, 3] removed=[0, 0, 0, 0, 0, 0] | PASS |
| Kahn accepts any currently ready vertex | true | true | PASS |
| Kahn preserves FIFO order after chosen vertex | 0 | 0 | PASS |
| Kahn completes DAG | true | true | PASS |
| Kahn finished DAG is not stuck | true | true | PASS |
| Kahn outputs every vertex | 6 | 6 | PASS |
| Kahn output respects every directed edge | true | true | PASS |
| Kahn output respects every directed edge | true | true | PASS |
| Kahn output respects every directed edge | true | true | PASS |
| Kahn output respects every directed edge | true | true | PASS |
| Kahn output respects every directed edge | true | true | PASS |
| Kahn output respects every directed edge | true | true | PASS |
| Kahn output respects every directed edge | true | true | PASS |
| Kahn wrapper reports DAG | true | true | PASS |
| Kahn wrapper has no remaining vertices | 0 | 0 | PASS |
| Kahn removes available prefix before cycle | true | true | PASS |
| Kahn cyclic graph becomes stuck | true | true | PASS |
| Kahn stuck graph is finished | true | true | PASS |
| Kahn processes only zero-indegree prefix | 1 | 1 | PASS |
| Kahn produces a directed cycle certificate | true | true | PASS |
| Kahn wrapper reports cycle | true | true | PASS |
| Kahn wrapper reports remaining vertices | 4 | 4 | PASS |
| Kahn wrapper carries cycle certificate | true | true | PASS |
| Bipartite root starts colour zero | 0 | 0 | PASS |
| Bipartite machine starts without conflict | true | true | PASS |
| Bipartite advance exposes first neighbour | true | true | PASS |
| Bipartite pending kind is uncoloured | 1 | 1 | PASS |
| Bipartite pending vertex | 1 | 1 | PASS |
| Bipartite rejects wrong colour | true | true | PASS |
| Bipartite wrong colour leaves state unchanged | current=0 pending=1 kind=1 queue=[] colour=[0, -1, -1, -1, -1, -1] | current=0 pending=1 kind=1 queue=[] colour=[0, -1, -1, -1, -1, -1] | PASS |
| Bipartite accepts opposite colour | true | true | PASS |
| Bipartite assigns requested vertex | 1 | 1 | PASS |
| Bipartite machine finishes component | true | true | PASS |
| Bipartite machine finds no conflict | true | true | PASS |
| Bipartite wrapper handles all components | true | true | PASS |
| Bipartite wrapper colours isolated component | 0 | 0 | PASS |
| Bipartite colouring separates every edge | true | true | PASS |
| Bipartite colouring separates every edge | true | true | PASS |
| Bipartite colouring separates every edge | true | true | PASS |
| Bipartite colouring separates every edge | true | true | PASS |
| Bipartite colouring separates every edge | true | true | PASS |
| Odd-cycle machine identifies pending conflict | 3 | 3 | PASS |
| Odd-cycle machine reports conflict edge | true | true | PASS |
| Odd-cycle conflict must be declared explicitly | true | true | PASS |
| Odd-cycle declaration succeeds | true | true | PASS |
| Odd-cycle machine finishes after declaration | true | true | PASS |
| Odd-cycle certificate is an odd closed walk | true | true | PASS |
| Bipartite wrapper rejects odd cycle | true | true | PASS |
| Bipartite wrapper returns odd-cycle certificate | true | true | PASS |

## paths

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Dijkstra accepts non-negative graph | true | true | PASS |
| Dijkstra initial minimum | 0 | 0 | PASS |
| Dijkstra source is valid choice | true | true | PASS |
| Dijkstra rejects non-minimum choice | true | true | PASS |
| Dijkstra rejects invalid settle | true | true | PASS |
| Dijkstra invalid settle leaves state unchanged | dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] settled=[0, 0, 0, 0, 0, 0] order=[] heap=[(0,0,0)] | dist=[0, 1000000000, 1000000000, 1000000000, 1000000000, 1000000000] settled=[0, 0, 0, 0, 0, 0] order=[] heap=[(0,0,0)] | PASS |
| Dijkstra finishes with unreachable vertex | true | true | PASS |
| Dijkstra source distance | 0 | 0 | PASS |
| Dijkstra handles zero-weight edge | 0 | 0 | PASS |
| Dijkstra improves indirect route | 1 | 1 | PASS |
| Dijkstra shortest distance | 3 | 3 | PASS |
| Dijkstra final reachable distance | 6 | 6 | PASS |
| Dijkstra unreachable distance | 1000000000 | 1000000000 | PASS |
| Dijkstra parent edge for improved path | 2 | 2 | PASS |
| Dijkstra path length | 5 | 5 | PASS |
| Dijkstra path begins at source | 0 | 0 | PASS |
| Dijkstra path uses zero-cost intermediate | 2 | 2 | PASS |
| Dijkstra path ends at target | 4 | 4 | PASS |
| Dijkstra unreachable path is empty | true | true | PASS |
| Dijkstra wrapper succeeds | true | true | PASS |
| Dijkstra wrapper distance matches machine | 6 | 6 | PASS |
| Dijkstra rejects negative weights | true | true | PASS |
| Dijkstra exposes rejection reason | true | true | PASS |
| Dijkstra wrapper propagates negative-weight error | true | true | PASS |
| Bellman-Ford arc count | 5 | 5 | PASS |
| Bellman-Ford starts at pass one | 1 | 1 | PASS |
| Bellman-Ford preserves edge-id arc order | 0 | 0 | PASS |
| Bellman-Ford arc fields | 1 | 1 | PASS |
| Bellman-Ford first arc relaxes | true | true | PASS |
| Bellman-Ford rejects wrong decision | true | true | PASS |
| Bellman-Ford wrong decision leaves state unchanged | pass=1 next=0 arc=0:0->1(4) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0 | pass=1 next=0 arc=0:0->1(4) dist=[0, 1000000000, 1000000000, 1000000000, 1000000000] changes=0 negCycle=0 | PASS |
| Bellman-Ford finishes without negative cycle | true | true | PASS |
| Bellman-Ford reports no negative cycle | true | true | PASS |
| Bellman-Ford negative-edge distance | 2 | 2 | PASS |
| Bellman-Ford target distance | 5 | 5 | PASS |
| Bellman-Ford disconnected vertex | 1000000000 | 1000000000 | PASS |
| Bellman-Ford early-stop pass | 2 | 2 | PASS |
| Bellman-Ford wrapper reports no cycle | true | true | PASS |
| Bellman-Ford wrapper distance | 5 | 5 | PASS |
| Bellman-Ford ignores unreachable negative cycle | true | true | PASS |
| Bellman-Ford unreachable cycle pocket remains infinite | 1000000000 | 1000000000 | PASS |
| Bellman-Ford cycle test starts at pass one | 1 | 1 | PASS |
| Bellman-Ford fast-forward reaches detection pass | true | true | PASS |
| Bellman-Ford detects source-reachable negative cycle | true | true | PASS |
| Bellman-Ford returns a valid negative cycle | true | true | PASS |
| Bellman-Ford wrapper retains negative-cycle result | true | true | PASS |
| 300 random nonnegative graphs: Dijkstra equals Bellman-Ford | all 300 graphs matched | all 300 graphs matched | PASS |

## random

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| 1000 random nonnegative graphs: Dijkstra equals Bellman-Ford | true | true | PASS |
| 1000 random connected graphs: Kruskal equals Prim and brute force | true | true | PASS |
| 1000 random flow networks: Edmonds-Karp equals brute-force min cut | true | true | PASS |
| 1000 random undirected graphs: bridges match edge removal | true | true | PASS |
| 1000 random directed graphs: Kahn certificates validate | true | true | PASS |
| 1000 random undirected graphs: bipartite certificates validate | true | true | PASS |

## score

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Route heat capacity for cost 15 | 25 | 25 | PASS |
| Route heat capacity for cost 1 | 4 | 4 | PASS |
| Route heat capacity for cost 10 | 17 | 17 | PASS |
| Default heat capacity | 100 | 100 | PASS |
| Default mistake penalty | 20 | 20 | PASS |
| No events earns three non-route stars | 3 | 3 | PASS |
| One event earns two non-route stars | 2 | 2 | PASS |
| Two events earn two non-route stars | 2 | 2 | PASS |
| Three events earn one non-route star | 1 | 1 | PASS |
| Invalid result earns zero stars | 0 | 0 | PASS |
| Optimal event-free route earns three stars | 3 | 3 | PASS |
| Route threshold boundary earns two stars | 2 | 2 | PASS |
| Two route events earn one star | 1 | 1 | PASS |
| Route above threshold earns one star | 1 | 1 | PASS |
| Auto-run caps route stars at one | 1 | 1 | PASS |
| Route flag remains configured after reset | true | true | PASS |
| Route reference cost remains configured after reset | 20 | 20 | PASS |
| Auto-run caps a perfect non-route result at one star | 1 | 1 | PASS |
| Heat is not exhausted after four default mistakes | true | true | PASS |
| Heat is exhausted on the fifth default mistake | true | true | PASS |
| Exhausted score earns zero stars | 0 | 0 | PASS |
| Reset clears heat | 0 | 0 | PASS |
| Reset clears mistakes | 0 | 0 | PASS |
| Reset clears assists | 0 | 0 | PASS |
| Reset clears route cost | 0 | 0 | PASS |
| Reset clears auto-run flag | true | true | PASS |
| Reset retains heat capacity | 25 | 25 | PASS |
| Reset retains mistake penalty | 2 | 2 | PASS |
| Reset retains route mode | true | true | PASS |
| Reset retains reference cost | 15 | 15 | PASS |
| Animation starts stopped | 0 | 0 | PASS |
| Animation default interval in milliseconds | 450 | 450 | PASS |
| Stopped animation produces no ticks | 0 | 0 | PASS |
| Animation starts | true | true | PASS |
| Animation waits for the interval | 0 | 0 | PASS |
| Animation emits one due tick | 1 | 1 | PASS |
| Animation uses configured interval | 1 | 1 | PASS |
| Animation stops | true | true | PASS |
| Stopped animation ignores elapsed time | 0 | 0 | PASS |
| Missing progress file starts at level zero | 0 | 0 | PASS |
| Progress retains the maximum star count | 2 | 2 | PASS |
| Recorded level is complete | true | true | PASS |
| Unrecorded level is incomplete | true | true | PASS |
| Total stars are summed | 6 | 6 | PASS |
| Next level is first incomplete index | 2 | 2 | PASS |
| Saved progress reloads level zero | 2 | 2 | PASS |
| Saved progress reloads level one | 3 | 3 | PASS |
| Saved progress reloads total | 6 | 6 | PASS |
| Campaign next level stays at final index when complete | 9 | 9 | PASS |

## traversal

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| BFS starts at source | 0 | 0 | PASS |
| BFS source is discovered | true | true | PASS |
| BFS source distance | 0 | 0 | PASS |
| BFS rejects non-front choice | true | true | PASS |
| BFS invalid choice leaves state unchanged | queue=[0] order=[] dist=[0, 1000000000, 1000000000, 1000000000, 1000000000] | queue=[0] order=[] dist=[0, 1000000000, 1000000000, 1000000000, 1000000000] | PASS |
| BFS expands front | true | true | PASS |
| BFS queue front after expansion | 1 | 1 | PASS |
| BFS discovers two sorted neighbours | 2 | 2 | PASS |
| BFS neighbour order first | 1 | 1 | PASS |
| BFS neighbour order second | 2 | 2 | PASS |
| BFS finishes after queue drains | true | true | PASS |
| BFS visit order length | 5 | 5 | PASS |
| BFS deterministic order | 0 | 0 | PASS |
| BFS deterministic order | 1 | 1 | PASS |
| BFS deterministic order | 2 | 2 | PASS |
| BFS deterministic order | 3 | 3 | PASS |
| BFS deterministic order | 4 | 4 | PASS |
| BFS shortest hop distance | 2 | 2 | PASS |
| BFS parent follows first adjacency | 1 | 1 | PASS |
| BFS parent edge exists | 2 | 2 | PASS |
| BFS disconnected reachable count | 2 | 2 | PASS |
| BFS unreachable distance | 1000000000 | 1000000000 | PASS |
| BFS unreachable parent | -1 | -1 | PASS |
| BFS singleton order | 1 | 1 | PASS |
| BFS singleton distance | 0 | 0 | PASS |
| DFS stack starts at source | 0 | 0 | PASS |
| DFS allows adjacent unvisited vertex | true | true | PASS |
| DFS rejects non-neighbour | true | true | PASS |
| DFS rejects non-neighbour entry | true | true | PASS |
| DFS failed entry leaves stack unchanged | 1 | 1 | PASS |
| DFS finishes after backtracking | true | true | PASS |
| DFS discovery order length | 5 | 5 | PASS |
| DFS deterministic root | 0 | 0 | PASS |
| DFS chooses smallest neighbour | 1 | 1 | PASS |
| DFS depth-first child | 3 | 3 | PASS |
| DFS reaches a vertex through the next frontier | 2 | 2 | PASS |
| DFS continues after backtracking | 4 | 4 | PASS |
| DFS parent link | 1 | 1 | PASS |
| DFS root has finish time | true | true | PASS |
| DFS visits all source-reachable vertices | 5 | 5 | PASS |
| DFS does not cross components | 2 | 2 | PASS |
| DFS unreachable discovery time | -1 | -1 | PASS |
| DFS singleton order | 1 | 1 | PASS |
| DFS singleton is discovered and finished | true | true | PASS |
| Components counts isolated vertex | 3 | 3 | PASS |
| Components labels first component | 0 | 0 | PASS |
| Components labels first component member | 0 | 0 | PASS |
| Components labels second component | 1 | 1 | PASS |
| Components labels second component member | 1 | 1 | PASS |
| Components labels singleton | 2 | 2 | PASS |
| Tree has no cycle | true | true | PASS |
| No-cycle result has no edges | 0 | 0 | PASS |
| Triangle cycle found | true | true | PASS |
| Triangle certificate is a closed simple cycle | true | true | PASS |
| Triangle contains three distinct cycle edges | 3 | 3 | PASS |
| Parallel edges form an undirected length-two cycle | true | true | PASS |
| Parallel-edge certificate matches both edges | true | true | PASS |
| Undirected self-loop is a cycle | true | true | PASS |
| Self-loop certificate matches edge | true | true | PASS |

## validator

| Test | Expected | Actual | Result |
| --- | --- | --- | --- |
| Validator accepts correct BFS result | true | true | PASS |
| Validator rejects mutated BFS parent | true | true | PASS |
| Validator rejects duplicate BFS order entry | true | true | PASS |
| Validator accepts correct DFS result | true | true | PASS |
| Validator rejects a DFS parent without its tree edge | true | true | PASS |
| Validator rejects a DFS tree with a cross edge between siblings | true | true | PASS |
| Validator rejects a parent edge with the wrong digraph direction | true | true | PASS |
| Validator rejects wrong component partition | true | true | PASS |
| Validator accepts connected component labels | true | true | PASS |
| Validator rejects corrupted component labels | true | true | PASS |
| Traversal helper output is reachable | 4 | 4 | PASS |
| Validator accepts valid undirected cycle | true | true | PASS |
| Validator rejects one edge traversed twice | true | true | PASS |
| Validator rejects cycle with out-of-range vertex | true | true | PASS |
| Validator accepts shortest-path result | true | true | PASS |
| Validator rejects incorrect shortest distance | true | true | PASS |
| Validator accepts route and edge-weight sum | true | true | PASS |
| Validator rejects incorrect route cost | true | true | PASS |
| Validator accepts reachable negative-cycle certificate | true | true | PASS |
| Validator rejects unreachable negative-cycle source | true | true | PASS |
| Validator accepts minimum spanning tree | true | true | PASS |
| Validator rejects MST with missing edge | true | true | PASS |
| Validator rejects incorrect MST weight | true | true | PASS |
| Validator compares Kruskal and Prim | true | true | PASS |
| Validator accepts minimum spanning forest | true | true | PASS |
| Validator rejects non-minimum spanning forest | true | true | PASS |
| Validator rejects incomplete spanning forest | true | true | PASS |
| Validator accepts topological order | true | true | PASS |
| Validator rejects violated edge order | true | true | PASS |
| Validator rejects incomplete topological order | true | true | PASS |
| Validator accepts directed-cycle impossibility proof | true | true | PASS |
| Validator rejects out-of-range or nonexistent cycle edges | true | true | PASS |
| Validator accepts bipartite colouring | true | true | PASS |
| Validator rejects same-colour adjacent vertices | true | true | PASS |
| Validator accepts odd-cycle certificate | true | true | PASS |
| Validator rejects even closed walk as an odd cycle | true | true | PASS |
| Validator accepts bridge and articulation sets | true | true | PASS |
| Validator rejects incomplete bridge set | true | true | PASS |
| Validator rejects a fake bridge id | true | true | PASS |
| Flow test fixture max-flow | 5 | 5 | PASS |
| Validator accepts feasible maximum flow and min cut | true | true | PASS |
| Validator rejects a flow increased beyond capacity | true | true | PASS |
| Validator rejects flow violating conservation | true | true | PASS |
| Validator rejects incorrect min-cut partition | true | true | PASS |
| Expected lookup finds route cost | true | true | PASS |
| Expected route cost uses campaign data | 15 | 15 | PASS |
| Expected lookup finds the negative-cycle answer | true | true | PASS |
| Expected negative-cycle answer | 1 | 1 | PASS |
| Expected lookup finds level 3.1 MST | true | true | PASS |
| Expected level 3.1 MST weight | 42 | 42 | PASS |
| Expected lookup finds level 3.2 MST | true | true | PASS |
| Expected level 3.2 MST weight | 37 | 37 | PASS |
| Expected lookup finds the blocked-task count | true | true | PASS |
| Expected blocked-task count | 5 | 5 | PASS |
| Expected lookup finds the first bipartite answer | true | true | PASS |
| Expected first bipartite answer | 1 | 1 | PASS |
| Expected lookup finds the second bipartite answer | true | true | PASS |
| Expected second bipartite answer | 0 | 0 | PASS |
| Expected lookup finds max flow | true | true | PASS |
| Expected max-flow value | 14 | 14 | PASS |
| Unknown integer expectation is rejected | true | true | PASS |
| Unknown integer lookup preserves output | 14 | 14 | PASS |
| Expected lookup finds optimal route | true | true | PASS |
| Expected route vertices match DATA | [0, 1, 3, 5, 6] | [0, 1, 3, 5, 6] | PASS |
| Expected lookup finds level 2.2 distances | true | true | PASS |
| Expected distances match DATA | [0, 3, 1, 2, 0, -1, 1000000000, 1000000000] | [0, 3, 1, 2, 0, -1, 1000000000, 1000000000] | PASS |
| Expected lookup finds level 3.1 MST edges | true | true | PASS |
| Expected level 3.1 edge ids match DATA | [0, 2, 4, 8, 9, 11] | [0, 2, 4, 8, 9, 11] | PASS |
| Expected lookup finds level 3.2 MST edges | true | true | PASS |
| Expected level 3.2 edge ids match DATA | [0, 2, 3, 5, 6, 8] | [0, 2, 3, 5, 6, 8] | PASS |
| Expected lookup finds level 5.1 bridges | true | true | PASS |
| Expected bridge ids match DATA | [3, 4, 8] | [3, 4, 8] | PASS |
| Expected lookup finds level 5.1 articulation points | true | true | PASS |
| Expected articulation ids match DATA | [2, 3, 4, 6] | [2, 3, 4, 6] | PASS |
| Unknown list expectation is rejected | true | true | PASS |
| Unknown list lookup clears output | true | true | PASS |
| ValidationReport total | 2 | 2 | PASS |
| ValidationReport passed count | 1 | 1 | PASS |
| ValidationReport reports failure | true | true | PASS |
| ValidationReport text includes both statuses | true | true | PASS |
