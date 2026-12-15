# Explainers

One longer explanation per structure: how it works, the invariant that keeps it correct, why its costs are what they are, and a worked example from start to finish. Every example here was run through the repository's own headers, so the shapes and numbers are the ones the code produces.

The [topic pages](topics) are the reference (files, API, costs, labs). These pages are the long story.

| Explainer | Structures | Code |
|---|---|---|
| [Linked lists](linked-lists.md) | singly and doubly linked lists, static lists, skip lists | [02](topics/linked-lists.md) |
| [Stacks and queues](stacks-queues.md) | array and linked stacks, circular queues, deques, expression evaluation | [03](topics/stacks-queues.md) |
| [Hash tables](hash-tables.md) | chaining, coalesced chaining, open addressing | [04](topics/hash-tables.md) |
| [Binary search trees](binary-search-tree.md) | search, insert, the three deletions, traversals | [05](topics/trees.md) |
| [AVL trees](avl-tree.md) | height balance, rotations | [05](topics/trees.md) |
| [Red-black trees](red-black-tree.md) | colour rules, insert and delete fix-ups | [05](topics/trees.md) |
| [B-trees](b-tree.md) | wide nodes, splits, borrows and merges | [05](topics/trees.md) |
| [Heaps](heaps.md) | binary and d-ary heaps, heapify, heap sort | [05](topics/trees.md) |
| [Graph algorithms](graph-algorithms.md) | BFS, DFS, topological sort, Dijkstra | [06](topics/graphs.md) |
| [Minimum spanning trees](minimum-spanning-trees.md) | the cut property, Prim, Kruskal | [06](topics/graphs.md), [08](topics/spanning-trees.md) |
| [Disjoint sets](disjoint-sets.md) | union by rank, path compression | [07](topics/disjoint-sets.md) |
| [Sorting](sorting.md) | the eight sorts, lower bounds, stability | [09](topics/sorting.md) |
| [Compression](compression.md) | Shannon-Fano, Huffman, LZW | [10](topics/compression.md) |
| [Tries](trie.md) | prefix trees | [11](topics/tries.md) |
| [Segment trees](segment-tree.md) | range queries, point updates | [12](topics/segment-trees.md) |

Notation: n is the number of elements, h a tree's height, V and E a graph's vertices and edges. log means log₂ unless a base is written.
