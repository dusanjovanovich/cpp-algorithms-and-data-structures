# 08 · Minimum spanning trees

Prim's and Kruskal's algorithms in C-style code (structs, `malloc`, an explicit min-heap), each run on a small hand-made graph and then timed on random graphs from 10 to 1,000,000 vertices.

A **spanning tree** of a connected, undirected, weighted graph is a set of V − 1 edges that connects all V vertices without a cycle. A **minimum** spanning tree (MST) is one with the smallest total weight. Both algorithms rely on the *cut property*: for any split of the vertices into two groups, the lightest edge crossing the split belongs to some MST. Prim applies it to the cut between its tree and the rest. Kruskal applies it to the cut around one of its trees.

| File | Contents |
|---|---|
| [`primAlgorithm.h`](../../include/spanning-trees/primAlgorithm.h) | `Graph` (an array of adjacency lists, every edge stored both ways), `MinHeap` with `pos[]` for decrease-key, `mstConstructPrim` |
| [`kruskalAlgorithm.h`](../../include/spanning-trees/kruskalAlgorithm.h) | `GraphK` (a plain edge list), `subset` union-find with union by rank and path compression, `mstConstructKruskal` |
| [`examples/spanning-trees/main.cpp`](../../examples/spanning-trees/main.cpp) | the two examples and the benchmark |

The same two algorithms, written as templates over [06](graphs.md)'s `linkedGraph`, are in [`graphAlgorithms.h`](../../include/graphs/graphAlgorithms.h). The long-form explanation is in [docs/minimum-spanning-trees.md](../minimum-spanning-trees.md).

## Prim: grow one tree

Start with vertex 0 and give every other vertex a key of ∞, the lightest known edge to it from the tree. Repeatedly extract the vertex with the smallest key, add it to the tree with its parent edge, and lower the keys of its neighbours that are still outside (`decreaseKey`).

The example graph in `main` (8 vertices):

```
            14
      0 ----------- 1 ----6---- 3
      |           / |           |
    3 |       10 /  | 5         | 4
      |         /   |           |
      2 -------'    5 ----------'
      |           / |
    8 |        2 /  | 9
      |         /   |
      4 -------'    6
      |
   15 |
      7
```

```
 extract (key)   keys lowered                       tree edge
 0 (0)           1: 14/0   2: 3/0                    -
 2 (3)           1: 10/2   4: 8/2                    0-2   3
 4 (8)           5: 2/4    7: 15/4                   2-4   8
 5 (2)           1: 5/5    3: 4/5    6: 9/5          4-5   2
 3 (4)           (1 via 3 is 6, not < 5)             5-3   4
 1 (5)                                               5-1   5
 6 (9)                                               5-6   9
 7 (15)                                              4-7  15     total 46
```

The program prints the tree as `child <-- parent`: `1 <-- 5, 2 <-- 0, 3 <-- 5, 4 <-- 2, 5 <-- 4, 6 <-- 5, 7 <-- 4`.

## Kruskal: merge a forest

Sort all edges by weight. Take them lightest first and keep an edge if its two ends are in different trees, which union-find answers with `find`. Stop after V − 1 edges.

The example graph in `main` is a different one (7 vertices, 11 edges):

```
 edge   weight   find(src) != find(dst)?       forest after
 4-6     1       yes                           {4,6}
 1-3     2       yes                           {1,3} {4,6}
 4-5     5       yes                           {1,3} {4,5,6}
 0-1     8       yes                           {0,1,3} {4,5,6}
 5-6     9       no: both in {4,5,6}
 2-4    13       yes                           {0,1,3} {2,4,5,6}
 1-2    14       yes                           {0,1,2,3,4,5,6}    6 = V-1 edges: stop
 2-5 17, 3-5 19, 0-2 21, 2-3 25                not looked at              total 43
```

## API and costs

| Function | What it does | Time | Space |
|---|---|---|---|
| `createGraph(V)`, `addEdge(g, u, v, w)`, `destroyGraph(g)` | adjacency lists. `addEdge` stores u→v and v→u at the list heads | O(V), O(1), O(V + E) | O(V + E) |
| `mstConstructPrim(g, print)` | Prim from vertex 0 with a binary min-heap and decrease-key | O((V + E) log V) | O(V) |
| `createGraphK(V, E)`, `destroyGraphK(g)` | an edge list of E zeroed edges, filled by the caller | O(E) | O(E) |
| `mstConstructKruskal(g, edgeNumber, print)` | Kruskal over the first `edgeNumber` edges after sorting | O(E log E) | O(V) |
| `find(subsets, i)`, `Union(subsets, x, y)` | union-find, path compression + union by rank | O(α(V)) amortized | |
| `edgeExistsInGraph(u, v, g)` | linear search of the edge list (unused by the benchmark) | O(E) | |

Prim suits dense graphs better, since it never sorts the E edges. Kruskal suits sparse graphs and graphs that arrive as edge lists. With E ≈ V log V or fewer, Kruskal's sort is cheap and its union-find is nearly free.

```cpp
#include "spanning-trees/primAlgorithm.h"

struct Graph* graph = createGraph(4);
addEdge(graph, 0, 1, 1);
addEdge(graph, 1, 2, 2);
addEdge(graph, 0, 2, 4);
addEdge(graph, 2, 3, 3);
mstConstructPrim(graph, true);    // 1 <-- 0, 2 <-- 1, 3 <-- 2
destroyGraph(graph);
```

## What the program does

1. Runs Prim on the 8-vertex graph and Kruskal on the 7-vertex graph above and prints both trees.
2. For n = 10, 100, …, 1,000,000 vertices, it builds a random graph with 5n edges for Prim and a separate random edge list with 2n edges for Kruskal, then prints how long each algorithm takes. Random weights and endpoints are drawn from `0 … n−1`. Prim's graph may contain loops and parallel edges, and either graph may be disconnected, in which case the result is a spanning forest.

Since the two algorithms get different graphs with different edge counts, the timings compare the implementations on their own inputs, not on one shared input.

## Quirks

- The 1,000,000-vertex round needs about 250 MB, most of it for the 10 million adjacency-list nodes. The whole run takes a few seconds.

## Running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/example-spanning-trees    # Release, for meaningful timings
ctest --preset default -R '^test_(primAlgorithm|kruskalAlgorithm)$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
