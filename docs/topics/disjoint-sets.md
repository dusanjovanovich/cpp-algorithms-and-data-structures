# 07 · Disjoint sets

Union-find (disjoint-set union) used to find the connected components of a graph, timed on random graphs from 10 to 1,000,000 nodes. A disjoint-set structure keeps a partition of elements into sets and answers two questions fast: which set is `x` in (`Find`), and join the sets of `x` and `y` (`Union`). Each set is a tree whose root is the set's *representative*.

The library, [`include/disjoint-sets/`](../../include/disjoint-sets), holds three implementations and the graph they work on:

| File | Contents |
|---|---|
| [`disjointTree.h`](../../include/disjoint-sets/disjointTree.h) | `disjointUnion`: `parent[]` and `rank[]` arrays indexed by node value, union by rank, recursive path compression, element deletion |
| [`disjointList.h`](../../include/disjoint-sets/disjointList.h) | `disjointUnion` with the same interface: the elements are linked `Node`s with a `parent` pointer, found by a linear search |
| [`disjointSets.h`](../../include/disjoint-sets/disjointSets.h) | `disjointSet`: the compact version over `0 … size-1`, iterative path compression. `FindComponents` prints the components directly |
| [`graphImplementation.h`](../../include/disjoint-sets/graphImplementation.h) | `Graph<t, w>`: adjacency lists (`insertNode`, `insertEdge`, `deleteNode`, `returnRandomElement`), with an index of node pointers that makes a random node and an edge between two nodes in hand O(1) |

`disjointTree.h` and `disjointList.h` define the same class name with the same calls, so the program, [`examples/disjoint-sets/main.cpp`](../../examples/disjoint-sets/main.cpp), switches between them with one `#include` at the top. It ships with `disjointTree.h`, which the large rounds need: with `disjointList.h` every `Find` is linear. The headers carry `// @section` markers (`uf-find`, `uf-union`, …), see the [root README](../../README.md#section-markers).

The long-form explanation, with the amortized bound, is in [docs/disjoint-sets.md](../disjoint-sets.md).

## How it works

```
 makeSet: every element its own set        Union(x, y): hang one root under the other

  (1) (2) (3) (4)                            Find(x) = 2      Find(y) = 6
                                                (2)             (6)
                                               / | \           /   \
                                             (1)(3)(4)       (5)   (7)

 Find(x): follow parent pointers to the root; path compression then points every node on the
 way straight at the root, so the next Find of any of them takes one step

        (r)                     (r)
         |                    / | \
        (a)        ->       (a)(b)(c)
         |
        (b)
         |
        (c)  <- Find(c)
```

**Union by rank.** Each root keeps a *rank*, an upper bound on its tree's height. Union hangs the root of lower rank under the root of higher rank, so trees stay shallow. On a tie, `disjointTree.h` (and `disjointSets.h` and `disjointList.h`) hangs the **first** root under the second and raises the second one's rank: `Union(x, y)` with equal ranks makes `Find(y)`'s root the representative, as in Graphed.

Together, the two rules make any sequence of m operations on n elements cost O(m · α(n)). α is the inverse Ackermann function, which is at most 4 for any n that fits in memory, so each operation is effectively constant time.

## The example in `main`

Ten nodes, edges `1-2 1-3 2-3 2-4 5-6 6-7 8-9`. `insertNode` and `insertEdge` push at the head of their lists, so `FindComponents` meets the edges in the order `8-9, 6-7, 5-6, 2-4, 2-3, 1-3, 1-2`. With `disjointTree.h`:

```
 Union    roots and ranks                    effect
 8-9      8 (0), 9 (0)   tie                 8 under 9, rank 9 = 1
 6-7      6 (0), 7 (0)   tie                 6 under 7, rank 7 = 1
 5-6      5 (0), Find(6) = 7 (1)             5 under 7
 2-4      2 (0), 4 (0)   tie                 2 under 4, rank 4 = 1
 2-3      Find(2) = 4 (1), 3 (0)             3 under 4
 1-3      1 (0), Find(3) = 4 (1)             1 under 4
 1-2      Find(1) = Find(2) = 4              same set: nothing

 the forest                                  components
      4           7        9       10        {1,2,3,4} {5,6,7} {8,9} {10}
    / | \        / \       |
   2  3  1      6   5      8
```

The graph's edges are directed, but union-find ignores the direction, so the components are those of the undirected graph.

## API and costs

`disjointUnion` (`disjointTree.h`):

| Member | What it does | Time |
|---|---|---|
| `disjointUnion(n, &graph)` | arrays spanning the largest node value, `present[]` marks which values are nodes | O(V + max value) |
| `disjointUnion(n)` | elements `0 … n-1` | O(n) |
| `makeSet()` | every element its own set, rank 0 | O(size) |
| `Find(x)` | the representative, with path compression. -2 for a value out of range | O(α(n)) amortized |
| `Union(x, y)` | union by rank. Ignores values out of range | O(α(n)) amortized |
| `bruteUnion(x, y)` | always hangs x's root under y's (no rank rule), for comparison | O(α(n))…O(n) |
| `FindComponents(n)` | `Union` over the first n edges of the graph | O(E · α(n)) |
| `displayUnified()` | prints every component | O(k · size) for k components |
| `deleteElements()` | deletes 20% random elements, re-parenting their children (a deleted root's first child becomes the representative) | O(V · size) |
| `deleteDegradation()` | deletes 20% random elements by splitting their sets apart | O(V · size) |

Space: O(largest node value), not O(V), since values are used as array indexes.

`disjointList.h` has the same calls, but its `findNode(value)` is a linear search over all nodes, which `Find` calls several times per step. So `Find` and `Union` cost O(n) each, and `FindComponents` O(E · n). It shows what the array indexing in `disjointTree.h` buys.

```cpp
#include "disjoint-sets/disjointTree.h"

disjointUnion sets(10);       // elements 0..9
sets.Union(1, 2);
sets.Union(3, 4);
sets.Union(2, 4);
bool same = sets.Find(1) == sets.Find(3);   // true
```

## What the program does

1. Builds the 10-node graph above, runs `FindComponents` and prints the components.
2. Builds random graphs with 10, 100, …, 1,000,000 nodes (values drawn from 1 to 10,000, so repeats are allowed) and as many random edges. For each one it prints the graph, finds and prints the components, deletes 20% of the elements and prints the components again. The random edge ends come from the graph's index of node pointers (`returnRandomNode`) and are linked directly, so a graph is built in O(V). Each round's times go to standard error.

The times from one run (`disjointTree.h`, the `default` preset, Release, Apple M3 Pro):

| Nodes | build the graph | `FindComponents` | `deleteElements` |
|---|---|---|---|
| 10,000 | 0.001 s | 0.0007 s | 0.009 s |
| 100,000 | 0.005 s | 0.004 s | 0.34 s |
| 1,000,000 | 0.07 s | 0.05 s | 3.9 s |

The whole program, with every graph printed (to `/dev/null`), takes about 6 seconds. Deletion dominates: each deleted element scans the arrays for its children, O(largest value) per element.

## Quirks

- The program prints every graph in full, a million lines in the last round: send the output to a file or `/dev/null`. Switched to `disjointList.h`, every `Find` is linear, and the rounds past 10,000 nodes take a very long time.
- Equal-rank ties hang the first root under the second (see above), the rule Graphed uses. Before, the code did the opposite.

## Running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/example-disjoint-sets > /dev/null   # the times per round go to stderr
ctest --preset default -R '^test_(disjointTree|disjointList|disjointSets|graphImplementation)$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
