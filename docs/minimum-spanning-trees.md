# Minimum spanning trees

Code: [`include/graphs/graphAlgorithms.h`](../include/graphs/graphAlgorithms.h) (`prim`, `kruskal` over `linkedGraph`) and [08 minimum spanning trees](topics/spanning-trees.md) (the C-style versions with the benchmark).

## The problem

Given a connected, undirected graph with edge weights, choose edges that connect every vertex at the least total weight. The answer has no cycle (dropping an edge of a cycle keeps everything connected and saves weight), so it is a tree with V − 1 edges: a *minimum spanning tree*. Typical uses are cheapest wiring, pipe or road networks, clustering, and approximations for harder problems such as the travelling salesman.

## The cut property

Split the vertices into any two groups (a *cut*). The lightest edge crossing the cut belongs to a minimum spanning tree.

*Why:* take an MST that doesn't contain that lightest crossing edge e. Adding e creates a cycle, and the cycle must cross the cut a second time through another edge f. Removing f leaves a spanning tree again, and since `w(e) ≤ w(f)` it weighs no more. So some MST contains e.

Both algorithms are greedy applications of this property, with different cuts.

## The example graph

From the code (undirected, every edge stored both ways):

```
           3           1
      A ------- B ------- C
       \        |       / | \
      1 \     3 |    1 /  |  \ 4
         \      |     /   |   \
           ---- D ---'    |5   F
                 \        |   /
                6 \       |  / 2
                   `----- E -'

 edges: A-B 3, A-D 1, B-D 3, B-C 1, C-D 1, C-E 5, D-E 6, E-F 2, C-F 4
```

## Prim: grow one tree

Start from one vertex. The cut is "the tree so far" against "everything else". Repeatedly add the lightest edge leaving the tree. A priority queue holds, for each outside vertex, the lightest edge from the tree to it, and lowers it when a better one appears (decrease-key).

```
 from A      take        candidates after taking it (vertex: lightest edge to it)
 A           -           B: 3 (A)   D: 1 (A)
 D (1)       A-D 1       B: 3 (A)   C: 1 (D)   E: 6 (D)
 C (1)       D-C 1       B: 1 (C)   E: 5 (C)   F: 4 (C)       B improves from 3 to 1
 B (1)       C-B 1       E: 5       F: 4
 F (4)       C-F 4       E: 2 (F)                             E improves from 5 to 2
 E (2)       F-E 2

 total: 1 + 1 + 1 + 4 + 2 = 9
```

Cost: O((V + E) log V) with a binary heap. Every vertex is extracted once, and every edge may cause one decrease-key.

## Kruskal: merge a forest

Start with every vertex as its own tree. Take the edges lightest first, and keep an edge when its ends are in **different** trees, which merges the two. The cut is "one of the two trees" against the rest, and the edge is the lightest crossing it, since every lighter edge was already decided. [Union-find](disjoint-sets.md) answers "same tree?" and does the merging, both in nearly O(1).

```
 sorted   edge    trees before                         keep?
 1        A-D     {A} {B} {C} {D} {E} {F}               yes   {A,D}
 1        B-C                                           yes   {B,C}
 1        C-D     {A,D} {B,C}                           yes   {A,B,C,D}
 2        E-F                                           yes   {E,F}
 3        A-B     A and B both in {A,B,C,D}             no
 3        B-D                                           no
 4        C-F     {A,B,C,D} {E,F}                       yes   {A,B,C,D,E,F}: V − 1 = 5 edges
 5, 6     C-E, D-E                                      no

 total: 1 + 1 + 1 + 2 + 4 = 9
```

Both give weight 9 and here the same edges. When weights tie, a graph can have several minimum spanning trees, and the two algorithms may pick different ones of equal weight.

Cost: O(E log E) to sort plus O(E · α(V)) for union-find. `graphAlgorithms.h` sorts with a stable merge sort, so equal weights keep a fixed order. 08's version uses `qsort`, also O(E log E).

## Which one

| | Prim | Kruskal |
|---|---|---|
| idea | grow one tree | merge a forest |
| needs | adjacency lists and a priority queue | an edge list and union-find |
| time | O((V + E) log V) | O(E log E) |
| better for | dense graphs (E close to V²) | sparse graphs, edges given as a list |
| disconnected graph | spans the start's component only | gives a spanning forest |

08's benchmark times the two on random graphs from 10 to 1,000,000 vertices, but on separate inputs (5n edges for Prim, 2n for Kruskal). Its topic page explains the setup.
