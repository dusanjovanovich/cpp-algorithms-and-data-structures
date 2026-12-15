# Heaps

Code: [`include/trees/heapTree.h`](../include/trees/heapTree.h) (`binaryMinHeap`, `dHeap`, `siftUp`, `siftDown`) and [`heapAlgorithms.h`](../include/trees/heapAlgorithms.h) (`heapify`, `heapSort`). Also inside [06's](topics/graphs.md) `priorityQueue` and [08's](topics/spanning-trees.md) `MinHeap`.

## The invariant

A heap is a **complete** tree (every level full except possibly the last, which fills from the left) with the **heap order**:

> every parent comes before its children: ≤ them in a min-heap, ≥ them in a max-heap.

The order is weaker than a search tree's: it says nothing about left versus right, only about parent versus child. That is just enough to keep the first item at the root, and cheap enough to restore in O(log n) after a change. A heap is the standard way to implement a *priority queue*: insert anything, take out the most urgent.

Because the tree is complete, it needs no pointers. Its nodes are stored level by level in an array:

```
 0-based (dHeap), d children per node:   children of i: d·i + 1 … d·i + d    parent: (i − 1) / d
 1-based (binaryMinHeap), d = 2:         children of i: 2i, 2i + 1           parent: i / 2

 binary max-heap [6 5 4 1 2 3]:

          6              index: 0 1 2 3 4 5
        /   \                   6 5 4 1 2 3
       5     4
      / \   /                   children of 1 (the 5): 3 and 4 (the 1 and the 2)
     1   2 3
```

## The two moves

**Sift up**: an item that may come before its parent swaps with it, repeatedly. That is O(height).

**Sift down**: an item that may come after one of its children swaps with the child that comes first, repeatedly. That is O(d · height), since each level compares d children.

Insert appends the item at the end of the array (the next free spot keeps the tree complete) and sifts it up. Extract takes the root, moves the last item into the root's place and sifts it down.

## Worked example: a binary max-heap

From the code (`dHeap<int>(10, 2, false)`):

```
 insert  array          what moved
 3       3
 1       3 1
 6       6 1 3          6 at index 2, parent 0 (3): swap
 5       6 5 3 1        5 at index 3, parent 1 (1): swap; parent 0 (6): stop
 2       6 5 3 1 2
 4       6 5 4 1 2 3    4 at index 5, parent 2 (3): swap

 extract -> 6   the last item, 3, moves to the root:  3 5 4 1 2
                3 sinks: children 5, 4 -> swap with 5:  5 3 4 1 2
                3: children 1, 2 -> stays
                                                      5 3 4 1 2
 extract -> 5   4 3 2 1
 extract -> 4   3 1 2
 extract -> 3   2 1
 extract -> 2   1
 extract -> 1
```

The items come out 6 5 4 3 2 1: draining a heap sorts.

## Heapify in O(n)

Inserting n items one by one costs O(n log n). `heapify` does better by working bottom up: sift down every parent, from the last one, `(n − 2) / d`, back to the root. When a node sinks, both of its subtrees are heaps already (they were handled first), so one sift-down makes its subtree a heap.

Why O(n)? A node at height k sinks at most k levels. In a binary heap, about n/2 nodes are leaves (height 0, no work), n/4 have height 1, n/8 height 2, and so on:

```
 total work ≤ Σ  (n / 2^(k+1)) · k  =  n · Σ k / 2^(k+1)  =  n · 1  =  O(n)
             k≥0
```

Most of the nodes are near the bottom, where sifting is cheap.

## Heap sort

`heapSort(array, n, d, isMin)` heapifies the array, then repeatedly swaps the root (the first item in heap order) with the last item of the heap, shrinks the heap by one, and sifts the new root down. The sorted part grows from the end:

```
 max-heap 6 5 4 1 2 3 | (sorted part empty)
 swap 6 to the end:   3 5 4 1 2 | 6        sift 3 down: 5 3 4 1 2 | 6
 swap 5 to the end:   2 3 4 1 | 5 6        sift: 4 3 2 1 | 5 6
 …                                          1 2 3 4 5 6
```

A max-heap gives ascending order, and a min-heap descending. The sort is O(n log n) in the worst case, in place (O(1) extra space), and not stable.

## Why d-ary?

A larger d makes the tree shallower, log_d n levels instead of log₂ n. Insert and decrease-key only sift up (one comparison per level) and get cheaper. Extract sifts down (d comparisons per level) and gets dearer:

| d | levels for n = 10⁶ | sift up | sift down |
|---|---|---|---|
| 2 | 20 | 20 comparisons | 40 |
| 4 | 10 | 10 | 40 |
| 8 | 7 | 7 | 56 |

Dijkstra on a dense graph performs up to E decrease-keys but only V extracts, so a 4- or 8-ary heap pays off there. The wider nodes are also more cache-friendly, since a node's children are adjacent in the array.

## Costs

| operation | binary heap | d-ary heap |
|---|---|---|
| peek at the root | O(1) | O(1) |
| insert | O(log n) | O(log_d n) |
| extract | O(log n) | O(d · log_d n) |
| heapify | O(n) | O(n) |
| heap sort | O(n log n) | O(n · d · log_d n) |
| search for an arbitrary item | O(n) | O(n) |

The last line is why [06's `priorityQueue`](../include/graphs/graphAlgorithms.h) keeps a `position[]` array. Decrease-key has to find the item first, and with `position[]` that is O(1).
