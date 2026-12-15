# Segment trees

Code: [`include/segment-trees/segmentTree.h`](../include/segment-trees/segmentTree.h).

## The problem

Keep an array of n values and answer, many times and mixed in any order:

- **query(lo, hi)**: the sum, minimum or maximum of `values[lo..hi]`,
- **update(i, x)**: set `values[i] = x`.

| approach | query | update |
|---|---|---|
| plain array | O(n) | O(1) |
| prefix sums (`sum(lo..hi) = P[hi+1] − P[lo]`) | O(1) | O(n): every later prefix changes |
| **segment tree** | **O(log n)** | **O(log n)** |

Prefix sums also don't work for minimum and maximum, which can't be "subtracted". A segment tree only needs the operation to be associative.

## The structure

A binary tree over the array's positions: the root covers the whole array, each node covers a range and splits it at the middle between its two children, and the leaves are single positions. Each node stores the aggregate of its range. As in a heap, it lives in an array: node k's children are 2k and 2k + 1, and the root is node 1.

A **minimum** tree over `2 5 1 4 9 3` (from the code):

```
                    1: min 1 [0..5]
                 /                  \
        2: 1 [0..2]                3: 3 [3..5]
         /      \                   /      \
   4: 2 [0..1]  5: 1 [2..2]   6: 4 [3..4]  7: 3 [5..5]
    /     \                    /     \
 8: 2    9: 5               12: 4   13: 9
 [0..0]  [1..1]             [3..3]  [4..4]
```

**Invariant:** every inner node's value is `combine(left child, right child)`. The tree has 2n − 1 nodes and height ⌈log₂ n⌉ + 1.

## Why a query is O(log n)

A query range `[lo, hi]` meets each node in one of three ways:

```
 node range entirely outside [lo, hi]  ->  contributes nothing, stop
 node range entirely inside             ->  contributes its stored value, stop
 partly inside                          ->  ask both children
```

On any level, at most two nodes are "partly inside": the ones containing `lo` and `hi`. Every node between them is entirely inside, and its parent would have been entirely inside too, so the walk stopped above it. So each level costs O(1), and a query costs O(log n).

```
 query(1, 3) on the minimum tree: min of 5 1 4

 1 [0..5] partly  -> 2 [0..2] partly  -> 4 [0..1] partly -> 8 [0..0] outside
                                                         -> 9 [1..1] inside: 5
                                      -> 5 [2..2] inside: 1
                  -> 3 [3..5] partly  -> 6 [3..4] partly -> 12 [3..3] inside: 4
                                                         -> 13 [4..4] outside
                                      -> 7 [5..5] outside

 min(5, 1, 4) = 1
```

## Why an update is O(log n)

Changing `values[i]` changes only the nodes whose range contains i: one per level, the path from leaf i to the root. Set the leaf, then recompute each ancestor from its two children on the way back up.

```
 update(2, 7) on the minimum tree: leaf 5 [2..2] becomes 7

 node 2 [0..2] = min(node 4 = 2, node 5 = 7) = 2
 node 1 [0..5] = min(node 2 = 2, node 3 = 3) = 2         query(1, 3) is now min(5, 7, 4) = 4
```

## Space: why 4n

The tree has 2n − 1 nodes, but numbering them heap-style leaves gaps when n isn't a power of two. The deepest leaves can get numbers up to just under 4n (nodes 12 and 13 above, for n = 6, while 10 and 11 are unused). Allocating 4n slots is always enough. An iterative "bottom-up" segment tree avoids the gaps and uses exactly 2n.

## Extensions

- **Lazy propagation**: updating a whole range (add 5 to `values[lo..hi]`) in O(log n), by storing pending updates in inner nodes and pushing them down only when needed.
- **Other operations**: any associative combine, such as gcd, product, bitwise or, or "max subarray sum" with a richer node.
- **Fenwick tree** (binary indexed tree): a leaner structure for prefix sums with point updates, with n slots, but it is less general.
