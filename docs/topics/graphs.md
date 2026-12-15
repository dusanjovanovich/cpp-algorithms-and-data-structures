# 06 · Graphs

Lab 6: directed graphs in two representations, adjacency lists and an adjacency matrix, with degree queries and strong connectivity. Added later, in the same style: [`graphAlgorithms.h`](../../include/graphs/graphAlgorithms.h), with BFS, DFS, topological sort, Dijkstra, Prim and Kruskal as free function templates over the list graph.

The library, [`include/graphs/`](../../include/graphs), holds the list graph and the algorithms, and [`examples/graphs/main.cpp`](../../examples/graphs/main.cpp) is the demo. Labs 0601–0606 carry a copy of `linkedGraph.h` with one method added. The matrix graph, `staticGraph.h`, exists only in labs 0607–0610:

```
include/graphs/          library: linkedGraph.h, graphAlgorithms.h
include/stacks-queues/   Queues.h, for the traversals
examples/graphs/main.cpp the demo
labs/graphs/
├── 01-max-in-degree … 06-adjacency-matrix/              linkedGraph.h copy + one method
└── 07-matrix-max-in-degree … 10-matrix-no-in-edges/     staticGraph.h (adjacency matrix) + one method
```

For the long-form explanations (why each algorithm is correct, more traces) see [docs/graph-algorithms.md](../graph-algorithms.md).

## Headers

| File | Where | Contents |
|---|---|---|
| [`linkedGraph.h`](../../include/graphs/linkedGraph.h) | library | `linkedNode<type, weight>`, `Edge<type, weight>`, `linkedGraph<type, weight>`: adjacency lists |
| [`graphAlgorithms.h`](../../include/graphs/graphAlgorithms.h) | library | `bfs`, `dfs`, `topologicalSort`, `dijkstra`, `prim`, `kruskal`, plus their helpers `indexNodes`, `priorityQueue<weight>` and `disjointSet` |
| [`Queues.h`](../../include/stacks-queues/Queues.h) | library | `Stack<type>`, `Queue<type>` for the traversals |
| `staticGraph.h` | Lab-0607 … 0610 | `staticGraph<type, weight>`: up to `length` nodes in an array and a `length × length` 0/1 matrix |

## Two representations

```
 graph            adjacency list              adjacency matrix

 A ---> B         A: B -> C                      A  B  C  D
 |      |         B: D                        A [0  1  1  0]
 v      v         C: D                        B [0  0  0  1]
 C ---> D         D: -                        C [0  0  0  1]
                                              D [0  0  0  0]

 space            O(V + E)                    O(V²)
 is there u->v?   walk u's list: O(deg u)     one cell: O(1)
 all of u's       O(deg u)                    a whole row: O(V)
 neighbours
```

Lists suit sparse graphs and the traversals. A matrix suits dense graphs and "is there an edge" questions. In-degree is a column sum in the matrix, but needs a scan of every list in the list graph.

## `linkedGraph<type, weight>`

The nodes form a linked list (`start`, `next`), and each node has its own linked list of outgoing edges (`adj`, `link`). An edge points straight at its destination node and carries a weight. Both lists keep the order things were added in.

```
 start
   |
   v
 +----+    +----+    +----+    +----+
 | A  |--->| B  |--->| C  |--->| D  |---> /     node list (next)
 +----+    +----+    +----+    +----+
   | adj     | adj     | adj
   v         v         v
 [->B]     [->D]     [->D]                       edge lists (link)
   |
 [->C]
```

| Member | What it does | Time |
|---|---|---|
| `addNode(x)` | appends a node | O(V) |
| `addEdge(u, v, w = weight())` | appends the edge u→v. False if either node is missing | O(V + deg u) |
| `findNode(x)`, `findEdge(u, v)` | the node / edge, or `nullptr` | O(V), O(V + deg u) |
| `deleteEdge(u, v)` | unlinks one edge | O(V + deg u) |
| `deleteNode(x)` | frees its edges, then every edge pointing at it | O(V + E) |
| `breadthTraversal(x)`, `depthTraversal(x)` | print the nodes reachable from x, with a queue / a stack, and return how many | O(V + E) |
| `topologicalTraversal()` | Kahn's algorithm, prints the order, returns its length | O(V + E) |
| `firstNode()`, `numberOfNodes()` | for code outside the class, such as `graphAlgorithms.h` | O(1) |
| `showAll()` | every node with its edges | O(V + E) |

The destructor frees every node and edge, and copying is deleted.

`depthTraversal` marks a node when it is **pushed**, so it doesn't give the same order as a recursive DFS. The demo graph shows the difference (below). The recursive DFS order is what `dfs` in `graphAlgorithms.h` gives.

## Graph algorithms: `graphAlgorithms.h`

The algorithms are function templates outside the class and use only its public interface. This follows the repository's design rule: the operations that define the structure (add, find, delete) are members, and the algorithms that use it are free functions. Neighbours are visited in edge-list order. Each node's `status` field is the algorithms' scratch space, a mark for the traversals and an array index for the weighted ones (`indexNodes`).

| Function | Algorithm | Result | Time |
|---|---|---|---|
| `bfs(g, start, order[])` | breadth-first search | the nodes reachable from `start`, nearest first. Returns the count | O(V + E) |
| `dfs(g, start, order[])` | recursive depth-first search | the same nodes in the order they are first visited (preorder) | O(V + E), recursion depth up to V |
| `topologicalSort(g, order[])` | Kahn's algorithm | a topological order. A count below `numberOfNodes()` means a cycle | O(V + E) |
| `dijkstra(g, start, order[], distance[], previous[])` | Dijkstra, binary-heap priority queue | the reachable nodes in order of distance, each with its distance and the node before it on a shortest path | O((V + E) log V) |
| `prim(g, start, tree)` | Prim | the minimum spanning tree of `start`'s component, built into `tree`. Returns its weight | O((V + E) log V) + O(V²) to build `tree` |
| `kruskal(g, tree)` | Kruskal, union-find | a minimum spanning forest in `tree`, and its weight | O(E log E) for the sort, + O(V²) to build `tree` |

The helpers:

- **`priorityQueue<weight>`** is an indexed binary min-heap over node indices. `push` on an index that is already queued lowers its priority (decrease-key), and `position[]` finds it in O(1). Equal priorities leave first in, first out, which makes the outputs deterministic.
- **`disjointSet`** is a union-find forest with union by rank and path compression, the same idea as [07](disjoint-sets.md).

Prim and Kruskal take an undirected graph stored as a directed one: add every edge in both directions, `addEdge(a, b, w)` and `addEdge(b, a, w)`. Edge weights for Dijkstra must be zero or more.

Two costs come from how the result is built rather than from the algorithms. `tree.addNode` and `tree.addEdge` walk `tree`'s lists, which is O(V²) over a whole spanning tree. Kruskal sorts its edges with a stable merge sort, O(E log E), which keeps equal weights in a fixed order.

### The demo's unweighted graph

```
 33 ---> 22             in-degree   33:0  22:1  28:2  29:2  11:1  98:0  82:0
  | \      |
  |  \     v
  |   `--> 28 ---> 11
  |                 |
  v                 |
  29 <--------------'           98     82    (no edges)
```

```
 bfs from 33         queue: 33 | 22 28 29 | 28 29 | 29 11 | 11 |     order: 33 22 28 29 11
 dfs from 33         33 -> 22 -> 28 -> 11 -> 29, then back up          order: 33 22 28 11 29
 depthTraversal(33)  marks on push: pops 29, 28, 11, 22                order: 33 29 28 11 22

 topologicalSort (Kahn): queue every node with in-degree 0, take them in turn,
 and remove each one's edges; a node whose in-degree drops to 0 joins the queue

 queue          take    in-degrees after                    order so far
 33 98 82       33      22:0 28:1 29:1      -> queue 22      33
 98 82 22       98, 82                                       33 98 82
 22             22      28:0                -> queue 28      33 98 82 22
 28             28      11:0                -> queue 11      ... 28
 11             11      29:0                -> queue 29      ... 11
 29             29                                           33 98 82 22 28 11 29
```

### The demo's weighted graph

Undirected, every edge added both ways:

```
           4
     A ---------- B
      \          / \
     2 \      5 /   \ 10
        \      /     \
           C          D --------- F
            \        /      11
           3 \      / 4
               E --'
```

**Dijkstra from A** always settles the unsettled node with the smallest distance so far, then relaxes its edges: if going through it is shorter, a neighbour's distance and previous node are updated. With non-negative weights, a settled distance can never get shorter later.

```
 settle     A      B      C      D       E      F
 start      0      ∞      ∞      ∞       ∞      ∞
 A (0)      0      4/A    2/A    ∞       ∞      ∞
 C (2)             4/A           ∞       5/C    ∞        B via C: 7, not better
 B (4)                           14/B    5/C    ∞
 E (5)                           9/E            ∞        D via E: 9 < 14
 D (9)                                          20/D
 F (20)

 result: A=0 C=2 B=4 E=5 D=9 F=20      path to F: A -> C -> E -> D -> F
```

**Prim from A** grows one tree and always adds the lightest edge from the tree to a node outside it. Its priority queue holds, for each waiting node, the lightest edge seen so far.

```
 take        edge     why                                    tree weight
 A           -        start                                   0
 C           A-C 2    lightest of A-B 4, A-C 2                2
 E           C-E 3    lightest of A-B 4, C-E 3 (B-C 5 > 4)    5
 B           A-B 4    A-B 4 and E-D 4 tie: B was queued first 9
 D           E-D 4    (B-D 10 is heavier)                      13
 F           D-F 11                                            24
```

**Kruskal** sorts all edges by weight and keeps each edge that joins two different trees of the forest. Union-find answers "same tree?" in nearly O(1).

```
 edge     weight   sets before                     keep?
 A-C      2        {A} {B} {C} {D} {E} {F}          yes
 C-E      3        {A,C} ...                        yes
 A-B      4        {A,C,E} {B} ...                  yes
 D-E      4        {A,B,C,E} {D} {F}                yes
 B-C      5        {A,B,C,D,E} {F}                  no: B and C in one tree already
 B-D      10                                        no
 D-F      11                                        yes       total 2+3+4+4+11 = 24
```

Both give the same tree here: A-C, C-E, A-B, E-D, D-F.

```cpp
#include "graphs/graphAlgorithms.h"

linkedGraph<char, int> g;
for (char c : { 'A', 'B', 'C' })
	g.addNode(c);
g.addEdge('A', 'B', 4); g.addEdge('B', 'A', 4);
g.addEdge('A', 'C', 1); g.addEdge('C', 'A', 1);
g.addEdge('C', 'B', 2); g.addEdge('B', 'C', 2);

char order[3], previous[3];
int distance[3];
long n = dijkstra(g, 'A', order, distance, previous);   // A=0 C=1 B=3 (B reached through C)

linkedGraph<char, int> tree;
int weight = kruskal(g, tree);                          // 3: A-C and C-B
```

## `staticGraph<type, weight>` (Lab-0607 to Lab-0610)

`staticGraph(length)` keeps up to `length` node values in an array and a `length × length` matrix of 0/1 cells, so `adjMatrix[i][j] = 1` means an edge from node i to node j. Deleting a node moves the last node into its place (row, column and value), so the nodes stay packed in `0 … nodeNumber − 1`.

| Member | What it does | Time |
|---|---|---|
| `addNode(x)` | stores x at the next index. False when full | O(1) |
| `addEdge(u, v)`, `deleteEdge(u, v)` | sets / clears one cell, after finding both indexes | O(V) |
| `deleteNode(x)` | the last node takes its place | O(V) |
| `findNodeIndex(x)`, `findNodeByIndex(i)`, `areNodesConnected(u, v)` | lookups | O(V), O(1), O(V) |
| `showAll()`, `showMatrix()` | print | O(V²) |

Space: O(length²) for the matrix.

## Tasks

| Folder | Representation | Task | Method added | Own headers |
|---|---|---|---|---|
| [Lab-0601](../../labs/graphs/01-max-in-degree) | list | Node with the highest in-degree | `inputValue`, `nodeInput`: counts the edges into each node over all lists, O(V · (V + E)) | `linkedGraph.h` |
| [Lab-0602](../../labs/graphs/02-max-out-degree) | list | Node with the highest out-degree | `outputValue`, `nodeInput`: the length of each edge list, O(V + E) | `linkedGraph.h` |
| [Lab-0603](../../labs/graphs/03-no-out-edges) | list | Nodes with out-degree 0 | `nodeOutputZero` | `linkedGraph.h` |
| [Lab-0604](../../labs/graphs/04-no-in-edges) | list | Nodes with in-degree 0 | `nodeInputZero` | `linkedGraph.h` |
| [Lab-0605](../../labs/graphs/05-strong-connectivity) | list | Is the graph strongly connected? | `hardLinked`: a depth traversal from every node must reach all V nodes, O(V · (V + E)) | `linkedGraph.h` |
| [Lab-0606](../../labs/graphs/06-adjacency-matrix) | list | Build and print the adjacency matrix from the lists | `findNodeIndex`, `findNodeByIndex`, `areNodesConnected`, `showMatrix` | `linkedGraph.h` |
| [Lab-0607](../../labs/graphs/07-matrix-max-in-degree) | matrix | Node with the highest in-degree | `nodeInput`: the largest column sum, O(V²) | `staticGraph.h` |
| [Lab-0608](../../labs/graphs/08-matrix-max-out-degree) | matrix | Node with the highest out-degree | `nodeOutput`: the largest row sum | `staticGraph.h` |
| [Lab-0609](../../labs/graphs/09-matrix-no-out-edges) | matrix | Nodes with out-degree 0 | `nodeOutputZero`: empty rows | `staticGraph.h` |
| [Lab-0610](../../labs/graphs/10-matrix-no-in-edges) | matrix | Nodes with in-degree 0 | `nodeInputZero`: empty columns | `staticGraph.h` |

**Own headers** are the copies in the lab's folder. Each differs from the library's (the task's code is in it), so the lab includes it from its folder, and everything else from [`include/`](../../include). Labs 01 to 06 use the library's `stacks-queues/Queues.h`.

Every lab's `main` builds a small graph (most use the base demo's seven nodes), prints it and runs the method. Lab-0605 checks two graphs: the demo graph, which is not strongly connected (nothing leads back from 82), and a 4-node one with edges both ways along `1-2-3-4`, which is.

The tasks are summarized from the course's lab handout (in Serbian).

## Quirks

- The algorithms use each node's `status` field as scratch space, so two of them can't run on one graph at the same time (they don't anyway: everything is single-threaded).

## Building and running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/example-graphs    # traversals, topological order, Dijkstra, Prim, Kruskal
ctest --preset default -R '^test_(linkedGraph|staticGraph|graphAlgorithms)$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
