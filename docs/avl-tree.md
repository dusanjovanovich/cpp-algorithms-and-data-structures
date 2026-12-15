# AVL trees

Code: [`include/trees/avlTree.h`](../include/trees/avlTree.h). Named after Adelson-Velsky and Landis (1962), the first self-balancing search tree.

## The invariant

A search tree where, at every node, the heights of the two subtrees differ by at most one:

```
 balance(node) = height(right) − height(left)  ∈  { −1, 0, +1 }
```

Every `avlNode` stores its height (a leaf has 1, an empty subtree 0), so a balance is two lookups and a subtraction.

## Why the height is O(log n)

Ask the opposite question: what is the *fewest* nodes an AVL tree of height h can have? Call it N(h). The sparsest such tree has one subtree of height h − 1 and the other of height h − 2 (as unequal as the rule allows), each as sparse as possible:

```
 N(h) = N(h−1) + N(h−2) + 1,     N(1) = 1, N(2) = 2

 h:    1  2  3  4   5   6   7   8   9  10
 N(h): 1  2  4  7  12  20  33  54  88 143      (Fibonacci numbers minus one)
```

N grows like the Fibonacci numbers, φʰ with φ ≈ 1.618. So n ≥ N(h) gives h ≤ 1.44 · log₂(n + 2). A million keys fit in at most 28 levels, against 20 for a perfect tree. Search is the plain BST search and costs O(log n).

## Rotations

A rotation rearranges three nodes and their subtrees while keeping the in-order sequence, so the search-tree rule survives. It changes which node is on top, and that changes heights:

```
 rotateRight(z)                         rotateLeft(z)

         z                y               z                      y
        / \             /   \            / \                   /   \
       y   T4   ->     x     z          T1  y        ->       z     x
      / \             / \   / \            / \               / \   / \
     x   T3          T1 T2 T3 T4          T2  x             T1 T2 T3 T4
    / \                                      / \
   T1  T2                                   T3  T4

 in order before and after: T1 x T2 y T3 z T4          T1 z T2 y T3 x T4
```

Each rotation is O(1): three pointers change, and two heights are recomputed.

## Rebalancing after an insert or a delete

`insert` and `remove` are recursive. On the way back up, every node on the path calls `rebalance`, which updates the node's height and, if its balance reached ±2, applies one of four fixes. The case is named after where the extra height is:

| balance | taller child leans | case | fix |
|---|---|---|---|
| −2 | left (or even) | left-left | `rotateRight(node)` |
| −2 | right | left-right | `rotateLeft(node->left)`, then `rotateRight(node)` |
| +2 | right (or even) | right-right | `rotateLeft(node)` |
| +2 | left | right-left | `rotateRight(node->right)`, then `rotateLeft(node)` |

The double rotation is needed when the extra height is on the inner grandchild. A single rotation would just move the imbalance to the other side.

After an insert, one fix (single or double) restores the height the subtree had before, so nothing above needs to change. After a delete, a fix can leave the subtree one level shorter, and the node above may then need a fix of its own. A delete can therefore rotate on every level, O(log n) rotations, though each is O(1).

## Worked example

Insert 50, 20, 80, 10, 30, 25 (heights in parentheses):

```
 +50, +20, +80                +10                          +30

     50(2)                        50(3)                       50(3)
    /    \                       /    \                      /    \
  20(1)  80(1)                 20(2)  80(1)                20(2)  80(1)
                              /                           /   \
                            10(1)                       10(1) 30(1)
                                                       balance(50) = 1 − 2 = −1: fine

 +25: goes under 30's left        balance(50) = 1 − 3 = −2, and the left child 20 leans right
                                  (its right side 30 is taller): left-right case
       50(4)
      /    \                      step 1: rotateLeft(20)        step 2: rotateRight(50)
    20(3)  80(1)
   /   \                               50                              30(3)
 10(1) 30(2)                          /  \                           /      \
       /                            30    80                      20(2)     50(2)
     25(1)                         /                              /   \        \
                                 20                            10(1) 25(1)    80(1)
                                /  \
                              10    25
```

The final tree has height 3. A plain search tree would have height 4 here, and a chain for sorted input. Inserting 1 to 7 in order (see the [05 topic page](topics/trees.md#avl-tree-avltreetype)) ends as a perfect tree of height 3.

## Costs

| | time | why |
|---|---|---|
| search | O(log n) | height ≤ 1.44 log₂ n |
| insert | O(log n) | the path down, then O(1) work per node up, with at most one (double) rotation |
| delete | O(log n) | the path down, then O(1) work per node up, possibly a rotation on every level |
| space | one node + one `int` height per key | the recursion uses O(log n) stack |

## AVL or red-black?

AVL trees are more strictly balanced (1.44 log n against 2 log n), so searches are slightly faster. Red-black trees rotate less on updates (at most two on insert, three on delete), so they are usually chosen when inserts and deletes are frequent. See [red-black trees](red-black-tree.md).
