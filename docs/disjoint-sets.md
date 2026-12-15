# Disjoint sets (union-find)

Code: [07 disjoint sets](topics/disjoint-sets.md) (`disjointTree.h`, `disjointList.h`, `disjointSets.h`), and the `disjointSet` inside [06's `graphAlgorithms.h`](../include/graphs/graphAlgorithms.h) that Kruskal uses.

## The problem

Keep a collection of elements split into non-overlapping sets, under two operations:

- `Find(x)`: which set is x in? It answers with a *representative*, one element of the set, so `Find(x) == Find(y)` means x and y are together.
- `Union(x, y)`: merge the sets of x and y.

Typical uses are connected components (07), "would this edge close a cycle?" (Kruskal), equivalence of names in a compiler, and image segmentation.

## Forests

Each set is a tree in which every element points to its parent, and the root is the representative. There are no child pointers, because nothing ever walks down.

```
 parent[]: 0 1 2 3 4 5 6 7          every element its own root (makeSet)
           0 1 2 3 4 5 6 7

 Union(x, y): find both roots, make one the parent of the other
```

Done naively, unions can build a chain, and `Find` becomes O(n). Two rules prevent that.

## Union by rank

Each root keeps a *rank*, an upper bound on its tree's height. Hang the root of **lower** rank under the higher one, so the height doesn't grow. Only when the ranks are equal does the new tree get taller, and then its rank goes up by one. A tree of rank r therefore has at least 2^r elements, and ranks (and heights) never exceed log₂ n.

On a tie, the code hangs the **first** root under the **second**, whose rank goes up by one: `Union(x, y)` with equal ranks makes `Find(y)` the representative. Graphed's union-find breaks ties the same way.

## Path compression

During `Find(x)`, once the root is known, point every node on the way straight at it. The next `Find` of any of them takes one step. `disjointTree.h` does this recursively (`parent[x] = Find(parent[x])`), and `disjointSets.h` with a second loop.

## Worked example

Eight elements, then `Union(0,1) Union(2,3) Union(0,2) Union(4,5) Union(6,7) Union(4,6) Union(0,4)`:

```
 Union(0,1)  tie: 0 under 1, rank 1 = 1          Union(4,5), Union(6,7): the same, roots 5 and 7
 Union(2,3)  tie: 2 under 3, rank 3 = 1          Union(4,6)  roots 5, 7, tie (1, 1): 5 under 7, rank 7 = 2
 Union(0,2)  roots 1, 3, tie (1, 1):             Union(0,4)  roots 3, 7, tie (2, 2): 3 under 7, rank 7 = 3
             1 under 3, rank 3 = 2

 Union(0,4)'s own Finds compress on the way: 0 (under 1) now points at 3, and 4 (under 5) at 7

                7  (rank 3)
          /   /   \   \
         3   4     5   6
       / | \
      0  1  2

 Find(1): 1 -> 3 -> 7. Compress: 1 now points at 7 directly (3 already does)

                 7
       /   /   / | \
      1   3   4  5  6
         / \
        0   2
```

## How fast

With both rules, any sequence of m operations on n elements takes O(m · α(n)) time (Tarjan, 1975). α is the inverse Ackermann function. It grows so slowly that α(n) ≤ 4 for any n below 2^65536, far more than the number of atoms in the universe. In practice every operation is constant time. Either rule alone gives O(log n) per operation.

## The three versions in 07

| | `disjointTree.h` | `disjointList.h` | `disjointSets.h` |
|---|---|---|---|
| storage | `parent[]` and `rank[]` indexed by value, `present[]` marks graph nodes | a `Node` array with parent pointers | `parent[]`, `rank[]` over `0 … size−1` |
| finding an element | O(1): its value is its index | O(n): linear search by value | O(1) |
| Find / Union | O(α(n)) amortized | O(n) | O(α(n)) amortized |
| deleting elements | `deleteElements`, `deleteDegradation` | `deleteElements`, `deleteDegradation` | no |

The list version shows why the array version is the standard one: the union-find logic is identical, but looking an element up by value costs a scan.

Deleting from union-find is not a standard operation, since the trees have no child pointers. `deleteElements` re-parents a deleted node's children by scanning every element, which is O(n) per deletion.
