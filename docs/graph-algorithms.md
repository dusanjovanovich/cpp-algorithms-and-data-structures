# Graph algorithms

Code: [`include/graphs/graphAlgorithms.h`](../include/graphs/graphAlgorithms.h) over [`linkedGraph.h`](../include/graphs/linkedGraph.h). Minimum spanning trees have [their own page](minimum-spanning-trees.md).

All examples on this page were run through the code. Neighbours are visited in the order their edges were added.

## The example graph

Directed and weighted, as adjacency lists (weights in parentheses, in the order the edges were added):

```
 S: -> A (7) -> B (2)
 A: -> C (1)
 B: -> A (3) -> C (8) -> D (5)
 C: -> D (2) -> E (6)
 D: -> E (4)
 E:

 built in the tests' notation: graphOf(g, "S-A:7 S-B:2 B-A:3 A-C:1 B-C:8 B-D:5 C-D:2 D-E:4 C-E:6", true)
```

The shortest way from S to A is not the direct edge: S -> B -> A costs 2 + 3 = 5 < 7.

## Breadth-first search

BFS explores in rings: first the start, then everything one edge away, then everything two edges away. A queue does it: take the oldest node and queue its unseen neighbours. A node is marked when it is **queued**, not when it is taken, so it is never queued twice.

```
 queue           take    queue its unseen neighbours
 S               S       A B
 A B             A       C
 B C             B       D          (A and C seen already)
 C D             C       E          (D seen)
 D E             D       -
 E               E       -

 order: S A B C D E        rings: {S} {A, B} {C, D} {E}
```

In an unweighted graph, BFS reaches every node by a path with the fewest edges, and it does so in O(V + E): each node is queued once, and each edge is looked at once.

## Depth-first search

DFS follows one path as far as it goes, then backs up to the last node with an unexplored edge. `dfs` is recursive, so the call stack plays the role of the queue:

```
 visit S
   visit A                (S's first edge)
     visit C
       visit D
         visit E
       (C -> E: seen)
   (back at S) visit B    (S's second edge; B's edges all lead to seen nodes)

 order: S A C D E B
```

Also O(V + E). DFS is the basis of cycle detection, strongly connected components and the alternative topological sort (reverse finishing order). Lab-0605 runs a depth traversal from every node to test strong connectivity, which costs O(V · (V + E)).

## Topological sort (Kahn's algorithm)

A topological order lists the nodes of a directed graph so that every edge points forward. It exists exactly when the graph has no cycle (a DAG). Kahn's algorithm keeps the in-degree of every node and repeatedly takes a node with no incoming edges left, then "removes" its outgoing edges:

```
 course prerequisites: U -> D, D -> A, U -> S, S -> A, A -> G

         U
        / \
       v   v           in-degree:  U 0   D 1   A 2   S 1   G 1
       D   S
        \ /
         v
         A
         |
         v
         G

 queue   take   decrement                 order
 U       U      D: 0 (queue), S: 0 (queue)  U
 D S     D      A: 1                        U D
 S       S      A: 0 (queue)                U D S
 A       A      G: 0 (queue)                U D S A
 G       G                                  U D S A G
```

If there is a cycle, its nodes never reach in-degree 0, so the order comes out short. `topologicalSort` returns the length, and a value below `numberOfNodes()` means a cycle. For `A -> B -> C -> A, C -> D`, no node starts at in-degree 0 and the order is empty. O(V + E).

## Dijkstra's shortest paths

Dijkstra finds the shortest distance from a start to every reachable node when all weights are ≥ 0. It keeps a tentative distance for each node and a priority queue ordered by it. Repeatedly:

1. take the node u with the smallest tentative distance and **settle** it: that distance is final;
2. **relax** each edge u → v: if `dist[u] + w(u, v) < dist[v]`, lower `dist[v]` and remember u as v's previous node.

On the example from S:

```
 settle   S    A      B     C      D      E
 start    0    ∞      ∞     ∞      ∞      ∞
 S (0)         7/S    2/S
 B (2)         5/B          10/B   7/B                A: 2 + 3 = 5 < 7
 A (5)                      6/A                       C: 5 + 1 = 6 < 10
 C (6)                             (8 > 7)  12/C
 D (7)                                      11/D      E: 7 + 4 = 11 < 12
 E (11)

 result: S=0  B=2  A=5  C=6  D=7  E=11
 path to E, by previous nodes: E <- D <- B <- S        (2 + 5 + 4 = 11)
```

**Why settling is safe.** When u has the smallest tentative distance, any other route to u would leave the settled region through some unsettled node x with `dist[x] ≥ dist[u]`, and the rest of that route adds weights ≥ 0. So nothing can beat `dist[u]` later. That argument fails with negative weights, which is why they're excluded (Bellman-Ford handles them).

**Cost.** Each node is pushed and popped once, and each edge may lower a priority (decrease-key) once. With a binary heap that is O((V + E) log V). `priorityQueue` in the code keeps a `position[]` array so that decrease-key finds its item in O(1), and breaks ties first in, first out so the output is deterministic.

## Representation matters

| | adjacency list | adjacency matrix |
|---|---|---|
| BFS / DFS / Kahn | O(V + E) | O(V²): finding a node's neighbours scans a row |
| Dijkstra | O((V + E) log V) | O(V²) with a simple array instead of a heap, which wins on dense graphs |
| space | O(V + E) | O(V²) |

`linkedGraph` is a list graph, so all the algorithms above get the O(V + E) versions.
