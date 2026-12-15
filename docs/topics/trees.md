# 05 · Trees and heaps

Lab 5 covers binary search trees in two forms (pointer-based and array-based), tree metrics and transformations, and binary heaps. Added later, in the same style: d-ary heaps with heapify and heap sort, AVL, red-black and B-trees, and traversals as free functions.

The library, [`include/trees/`](../../include/trees), holds every structure, and [`examples/trees/main.cpp`](../../examples/trees/main.cpp) is the demo. Each lab carries a copy of `binaryTree.h` or `staticTree.h` (or its own `heapTree.h`) with that task's method added:

```
include/trees/             library: binaryTree.h, staticTree.h, heapTree.h, heapAlgorithms.h,
                                    treeAlgorithms.h, avlTree.h, redBlackTree.h, bTree.h
include/stacks-queues/     Queues.h, the stack and queue the traversals use
examples/trees/main.cpp    the demo
labs/trees/
├── 01-distinct-keys, 03-tree-height, … 15-widest-level/           odd labs: a binaryTree.h copy + one method
├── 02-distinct-keys-static, 04-tree-height-static, … 16-…/       even labs: a staticTree.h copy + one method
└── 17-merge-heaps, 20-max-to-min-heap/                           array max-heaps (their own heapTree.h)
```

For the long-form explanations (invariants, proofs of the height bounds, more worked examples) see [docs/](..): [binary search trees](../binary-search-tree.md), [AVL](../avl-tree.md), [red-black](../red-black-tree.md), [B-trees](../b-tree.md) and [heaps](../heaps.md).

## Headers

| File | Contents |
|---|---|
| [`binaryTree.h`](../../include/trees/binaryTree.h) | `Node<type>`, `binaryTree<type>`: an unbalanced search tree with three deletions, recursive and iterative traversals |
| [`staticTree.h`](../../include/trees/staticTree.h) | `staticTree<type>`: a search tree stored in an array, children of `i` at `2i+1` and `2i+2` |
| [`heapTree.h`](../../include/trees/heapTree.h) | `binaryMinHeap<type>` (from index 1), and `dHeap<type>`: a d-ary min or max heap (from index 0) with the free `siftUp` and `siftDown` it is built on |
| [`heapAlgorithms.h`](../../include/trees/heapAlgorithms.h) | `heapify` and `heapSort` on a plain array, any d, min or max |
| [`treeAlgorithms.h`](../../include/trees/treeAlgorithms.h) | `preOrder`, `inOrder`, `postOrder`, `levelOrder`, `search` as free function templates over any of the pointer trees |
| [`avlTree.h`](../../include/trees/avlTree.h) | `avlNode<type>`, `avlTree<type>`: height-balanced search tree |
| [`redBlackTree.h`](../../include/trees/redBlackTree.h) | `rbNode<type>`, `redBlackTree<type>`: colour-balanced search tree with parent links |
| [`bTree.h`](../../include/trees/bTree.h) | `bTreeNode<type>`, `bTree<type>`: B-tree of any order m ≥ 3 |
| [`Queues.h`](../../include/stacks-queues/Queues.h) | `Stack<type>` and `Queue<type>` (as in [03](stacks-queues.md)), used by the iterative and level-order traversals |

All trees own their nodes. Copying is deleted, and the destructor frees everything.

## Complexity at a glance

n keys, h the height. For the unbalanced trees, h is about log₂ n for random inserts and n for sorted ones.

| Structure | search | insert | delete | extra space |
|---|---|---|---|---|
| `binaryTree` | O(h) | O(h) | O(h) | one node per key |
| `staticTree` | O(h) | O(h), but needs an array of about 2^h slots | O(n): subtrees are moved | `length` slots, whatever n is |
| `avlTree` | O(log n) | O(log n) | O(log n) | node + height |
| `redBlackTree` | O(log n) | O(log n), ≤ 2 rotations | O(log n), ≤ 3 rotations | node + colour + parent |
| `bTree` (order m) | O(m · log_m n) | O(m · log_m n) | O(m · log_m n) | m keys + m+1 children per node |
| `binaryMinHeap` | min O(1) | O(log n) | min O(log n) | fixed array |
| `dHeap` (d children) | root O(1) | O(log_d n) | root O(d · log_d n) | fixed array |

Traversals are O(n). The recursive ones use O(h) stack, and level order uses an O(n) queue.

## Binary search tree: `binaryTree<type>`

Every key in a node's left subtree is ≤ the node, and every key in its right subtree is greater. The keys below are the example used throughout this section:

```
 insert 50 30 70 20 40 60 80 35 45 65

               50
            /      \
          30        70
         /  \      /  \
       20    40  60    80
            /  \   \
          35   45   65
```

| Member | What it does | Time |
|---|---|---|
| `insert(x)` | walks down (right if the node is smaller, else left) and hangs a new leaf | O(h) |
| `search(x)` / `search(node, x)` | the node holding `x`, or `nullptr` | O(h) |
| `isInTree(x)`, `isEmpty()`, `returnRoot()`, `returnSize()` | queries | O(h) / O(1) |
| `deleteByCopying(x)` | delete: a node with two children takes its **in-order predecessor's** key | O(h) |
| `deleteByCopyingSuccessor(x)` | delete: a node with two children takes its **in-order successor's** key | O(h) |
| `deleteByMerging(x)` | delete: the right subtree is hung under the rightmost node of the left subtree | O(h) |
| `preOrder`, `inOrder`, `postOrder(node, indent)` | recursive, print with indentation by depth | O(n) |
| `breadthFirst()` | level by level with a `Queue` | O(n) |
| `iterativePreorder`, `iterativeInorder`, `iterativePostorder()` | the same orders with an explicit `Stack` | O(n) |
| `balanceTree(data, first, last)` | inserts a sorted array middle first, giving a balanced tree | O(n log n) |

The three deletions all handle a node with zero or one child the same way: the child, if any, takes the node's place. They differ only for two children. Deleting 50 from the tree above:

```
 by copying, predecessor          by copying, successor           by merging
 (largest key on the left)        (smallest key on the right)     (right subtree under 45)

          45                               60                          30
       /      \                         /      \                      /  \
     30        70                     30        70                  20    40
    /  \      /  \                   /  \      /  \                      /  \
  20    40  60    80               20    40  65    80                  35    45
       /      \                         /  \                                  \
     35        65                     35    45                                 70
                                                                              /  \
 45 moved up, its left              60 moved up, its right                  60    80
 child (none) took its place        child 65 took its place                   \
                                                                               65
```

Copying keeps the height. Merging can make the tree taller, as here, where the height grows from 4 to 6.

A duplicate key goes to the **left**: `insert` goes right only when the node is smaller, so an equal key goes left. Inserting `5 3 5 5`: the second 5 goes left of the root, then right of 3. The third goes left of the root, right of 3, then left of the second 5:

```
     5
    /
   3
    \
     5
    /
   5
```

The AVL and red-black trees keep unique keys instead: inserting a key that is already there changes nothing.

## Traversals as free functions: `treeAlgorithms.h`

`preOrder(tree, keys)`, `inOrder`, `postOrder` and `levelOrder` write the keys into `keys[]` in visiting order and return how many they wrote. `search(tree, key)` walks down a search tree. They take any tree with `returnRoot()` and `returnSize()` whose nodes have `key`, `left` and `right`, so the same code serves `binaryTree`, `avlTree` and `redBlackTree`. They are kept out of the classes the way the STL keeps its algorithms apart from its containers. On the tree above:

```
 preorder   (node, left, right):  50 30 20 40 35 45 70 60 65 80
 inorder    (left, node, right):  20 30 35 40 45 50 60 65 70 80     ascending, as in any search tree
 postorder  (left, right, node):  20 35 45 40 30 65 60 80 70 50
 level order (queue):             50 30 70 20 40 60 80 35 45 65
```

```cpp
#include "trees/avlTree.h"
#include "trees/treeAlgorithms.h"

avlTree<int> tree;
for (int key : { 33, 11, 40, 66, 8 })
	tree.insert(key);
int keys[5];
long n = inOrder(tree, keys);     // 5 keys: 8 11 33 40 66
bool has = search(tree, 40);      // true
tree.remove(11);
```

## Array-based search tree: `staticTree<type>`

The same search-tree rules, but node `i` keeps its children at `2i + 1` and `2i + 2` of a fixed array, and a `used[]` array marks which slots hold a key. That is what lets 0 be a key.

```
 staticTree<int> t(15);  insert 50 30 70 20 60

 index:  0    1    2    3    4    5    6   ...
       +----+----+----+----+----+----+----+
 key:  | 50 | 30 | 70 | 20 |    | 60 |    |
       +----+----+----+----+----+----+----+
 used:   T    T    T    T    F    T    F
         ^ root  children of 1: 3, 4   children of 2: 5, 6
```

| Member | What it does | Time |
|---|---|---|
| `insert(x)` | walks down the indexes. Returns `false` and stores nothing if the array is full or the slot it reaches is past the array | O(h) |
| `search(x)` | the index of `x`, or -1 | O(h) |
| `deleteByCopying(x)` | predecessor copy, like `binaryTree`. Moving a subtree up means moving every node of it to new indexes (`addLinks`) | O(n + length) |
| `preOrder`, `inOrder`, `postOrder(index)`, `breadthFirst()` | print | O(n) |
| `getLeft(i)`, `getRight(i)` | `2i + 1`, `2i + 2` | O(1) |

The layout costs little for a full tree, but a chain of h nodes needs about 2^h slots: inserting 1, 2, …, 7 in order needs index 126.

## Heaps

A heap is a complete tree in an array, where every parent comes before its children: smaller in a min-heap, larger in a max-heap. The root is always the first item in that order. Insert puts the new item at the end and **sifts it up** past every parent it beats. Extract moves the last item to the root and **sifts it down** to the child that comes first.

```
 binary min-heap from 0 (dHeap, d = 2)       index: 0  1  2  3  4  5  6  7
            1                                      +--+--+--+--+--+--+--+--+
         /     \                                   | 1| 3| 2| 4| 8| 7| 6| 9|
        3       2                                  +--+--+--+--+--+--+--+--+
      /   \    /  \                               children of i: 2i+1, 2i+2
     4     8  7    6                              parent of i:   (i-1)/2
    /
   9
```

**`binaryMinHeap<type>`** is the original lab heap. It starts at index 1 (children `2i` and `2i + 1`), so a heap made with length L holds L − 1 items. It has `insertInto`, `deleteRoot`, and a `heapSort(data, n)` that sorts ascending through a second heap.

**`dHeap<type>(capacity, d = 2, isMin = true)`** keeps the items from index 0 with d children per node: the children of `i` are `d·i + 1 … d·i + d`, its parent `(i − 1) / d`. A larger d gives a shallower tree (log_d n levels), so insert is cheaper, but each sift-down step compares d children, so extract costs more. That suits workloads with many inserts and decrease-keys, like Dijkstra on dense graphs.

| Member | What it does | Time |
|---|---|---|
| `insert(x)` | append, `siftUp`. Throws when full | O(log_d n) |
| `extract()` | return the root, move the last item up, `siftDown`. Throws when empty | O(d · log_d n) |
| `getRoot()`, `at(i)`, `size()`, `isEmpty()`, `print()` | queries | O(1) / O(n) |

A 3-ary min-heap taking `9 4 7 1 8 2 6 3` one at a time:

```
 +9  [9]
 +4  [4 9]                  4 beats its parent 9: swap
 +7  [4 9 7]
 +1  [1 9 7 4]              1 at index 3, parent (3-1)/3 = 0: swap with 4
 +8  [1 8 7 4 9]            8 at index 4, parent 1 (9): swap
 +2  [1 2 7 4 9 8]          2 at index 5, parent 1 (8): swap; parent 0 (1): stop
 +6  [1 2 7 4 9 8 6]
 +3  [1 2 3 4 9 8 6 7]      3 at index 7, parent 2 (7): swap

             1
         /   |   \
        2    3    4               extract() -> 1, then 7 moves to the root and sinks:
      / | \  |                     [2 6 3 4 9 8 7]
     9  8  6 7
```

### `heapify` and `heapSort` (`heapAlgorithms.h`)

`heapify(array, n, d, isMin)` turns any array into a heap in place. It sifts down every parent, from the last one, `(n − 2) / d`, back to the root. When a parent sinks, both of its subtrees are heaps already. Most nodes are near the bottom and sink only a little, so the total is O(n), not O(n log n).

```
 heapify {9 4 7 1 8 2 6 3}, binary min-heap, last parent (8-2)/2 = 3

 i = 3:  1 vs child 3                 stays            9 4 7 1 8 2 6 3
 i = 2:  7 vs 2, 6   -> swap with 2                    9 4 2 1 8 7 6 3
 i = 1:  4 vs 1, 8   -> swap with 1, then vs 3 -> swap 9 1 2 3 8 7 6 4
 i = 0:  9 vs 1, 2   -> 1; vs 3, 8 -> 3; vs 4 -> 4     1 3 2 4 8 7 6 9
```

`heapSort(array, n, d, isMin)` heapifies, then swaps the root with the last item of the shrinking heap and sifts the new root down. The sorted part grows from the end, so a **min-heap leaves the array in descending order** and a max-heap in ascending order. Time O(n · d · log_d n), no extra space.

```
 heapSort {9 4 7 1 8 2 6 3}, d = 2:   min-heap -> 9 8 7 6 4 3 2 1     max-heap -> 1 2 3 4 6 7 8 9
```

```cpp
#include "trees/heapAlgorithms.h"

int a[] = { 9, 4, 7, 1, 8, 2, 6, 3 };
heapSort(a, 8, 2, false);         // max-heap: 1 2 3 4 6 7 8 9

dHeap<int> heap(16, 4, true);     // a 4-ary min-heap with room for 16
heap.insert(5); heap.insert(2); heap.insert(8);
int smallest = heap.extract();    // 2
```

## AVL tree: `avlTree<type>`

A search tree where the heights of every node's two subtrees differ by at most one. Every node stores its height (a leaf has 1). After an insert or a delete, each node on the way back up gets its height updated and, if its balance `height(right) − height(left)` reached ±2, it is rotated. The tree height stays below 1.44 · log₂(n + 2), so every operation is O(log n).

Four cases, named after where the taller grandchild is:

```
 left-left: rotateRight(z)               right-right: rotateLeft(z)

        z                y                  z                       y
       / \             /   \               / \                    /   \
      y   T4          x     z             T1  y                  z     x
     / \      ->     / \   / \               / \       ->       / \   / \
    x   T3          T1 T2 T3 T4             T2  x              T1 T2 T3 T4
   / \                                         / \
  T1  T2                                      T3  T4

 left-right: rotateLeft(y), then rotateRight(z)

        z                 z                  x
       / \               / \               /   \
      y   T4            x   T4            y     z
     / \       ->      / \       ->      / \   / \
    T1  x             y   T3            T1 T2 T3 T4
       / \           / \
      T2  T3        T1  T2

 right-left is the mirror image: rotateRight(y), then rotateLeft(z)
```

Inserting 10 20 30 (right-right), 30 20 10 (left-left), 30 10 20 (left-right) or 10 30 20 (right-left) all end in the same tree:

```
      20
     /  \
   10    30
```

Inserting 1 to 7 in order, which would make a plain search tree a chain of 7 nodes, gives a perfect tree. Then remove 1 and 3, then 2:

```
 1..7                      remove 1, 3               remove 2: 4 is right-heavy by 2,
                                                     its right child 6 is balanced -> rotateLeft(4)
          4(h3)                  4(h3)                      6(h3)
        /       \              /       \                   /     \
     2(h2)      6(h2)       2(h1)      6(h2)            4(h2)    7(h1)
     /  \       /  \                   /  \                \
   1(h1) 3(h1) 5(h1) 7(h1)           5(h1) 7(h1)            5(h1)
```

| Member | What it does | Time |
|---|---|---|
| `insert(x)` | recursive insert, `rebalance` on the way up. False if `x` was there | O(log n) |
| `remove(x)` | recursive delete. A node with two children takes its in-order successor's key. False if `x` wasn't there | O(log n) |
| `isInTree(x)` | iterative search | O(log n) |
| `returnRoot()`, `returnSize()`, `isEmpty()` | for `treeAlgorithms.h` and callers | O(1) |

## Red-black tree: `redBlackTree<type>`

A search tree whose nodes are red or black, kept to four rules:

1. the root is black,
2. a red node has no red child,
3. every path from a node down to an empty slot passes the same number of black nodes,
4. an empty slot counts as black.

Rules 2 and 3 together keep the longest path at most twice the shortest, so the height is at most 2 · log₂(n + 1). The red-black tree allows more imbalance than AVL (inserting 1 to 10 gives height 5 here, 4 in the AVL tree), but it fixes an insert with at most two rotations and a delete with at most three. That is why it is the usual choice for library maps.

**Insert** adds a red node like a search-tree insert, which can only break rule 2. While the node's parent is red:

```
 red uncle: recolour, move the problem up        black uncle, outer grandchild: rotate the grandparent
 two levels                                      (an inner grandchild first rotates into an outer one)

       G(B)                  G(R) <- new node          G(B)                    P(B)
      /    \                /    \                    /    \                  /    \
    P(R)   U(R)    ->     P(B)   U(B)               P(R)   U(B)     ->      N(R)   G(R)
    /                     /                         /                               \
  N(R)                  N(R)                      N(R)                              U(B)
```

Inserting 10 20 30 15 25 5 1 (B black, R red):

```
 +10   10B
 +20   10B             20R hangs right
 +30   20B             red 30 under red 20, uncle empty (black): rotateLeft(10)
      /   \
    10R   30R
 +15   20B             red 15 under red 10, uncle 30 red: recolour 10, 30 black, 20 red,
      /   \            then the root turns black again
    10B   30B
      \
      15R
 +25, +5               red leaves under black parents: nothing to fix
 +1    20B             red 1 under red 5, uncle 15 red: recolour 5, 15 black, 10 red
      /   \
    10R   30B
   /  \   /
  5B 15B 25R
  /
 1R
```

**Delete** removes a node like a search-tree delete (two children: copy the successor's key and remove the successor). If the removed node was black, the paths through its place are one black short. A red child just turns black. Otherwise, `removeFixup` makes up the black from the sibling's side, with four cases:

```
 sibling red          -> rotate it up, recolour: the new sibling is black (go on to another case)
 sibling black,
   both nephews black -> sibling turns red: the parent is now short instead (move up)
   far nephew black,
   near nephew red    -> rotate the sibling: the red nephew becomes the far one
   far nephew red     -> rotate the parent, sibling takes the parent's colour,
                         parent and far nephew black: done
```

From the tree above, removing 30, then 1, then 5:

```
 -30: 30B had one red child, 25R,    -1: a red leaf goes,        -5: a black leaf goes; sibling 15B
      which takes its place and          nothing to fix               has black nephews, so it turns red,
      turns black                                                     and the red parent 10 turns black
       20B                                20B                          20B
      /   \                              /   \                        /   \
    10R   25B                          10R   25B                    10B   25B
   /  \                               /  \                            \
  5B  15B                            5B  15B                          15R
  /
 1R
```

| Member | What it does | Time |
|---|---|---|
| `insert(x)` | search-tree insert of a red node, then `insertFixup`. False if `x` was there | O(log n) |
| `remove(x)` | search-tree delete, then `removeFixup` if a black node went. False if `x` wasn't there | O(log n) |
| `isInTree(x)` | search | O(log n) |
| `returnRoot()`, `returnSize()`, `isEmpty()` | for `treeAlgorithms.h` and callers | O(1) |

The demo in `examples/trees/main.cpp` inserts `33 11 40 66 8 1 22 18 100 72` into both balanced trees. Here both give the same level order, `33 8 66 1 18 40 100 11 22 72`.

## B-tree: `bTree<type>`

A B-tree of order m keeps up to m − 1 sorted keys and m children in each node. `children[i]` holds the keys between `keys[i-1]` and `keys[i]`. Every node but the root keeps at least ⌈m/2⌉ − 1 keys, and all leaves are on one level. Because a node is wide, the tree is very shallow: one node is meant to be one disk block, so a search reads only a few blocks.

**Insert** puts the key into its leaf. A node that now has m keys splits around its middle key `keys[m/2]`, which moves up into the parent. For an even m, the left half keeps the extra key. When the root splits, a new root grows above it, and this is the only way the tree gets taller. Order 3, inserting 1 to 7:

```
 +1 +2   [1,2]
 +3      [1,2,3] is full: split around 2       [2]
                                              /   \
                                            [1]   [3]
 +4      [3,4]                                 [2]
                                              /   \
                                            [1]   [3,4]
 +5      [3,4,5] splits, 4 goes up            [2,4]
                                             /  |  \
                                           [1] [3] [5]
 +6, +7  [5,6,7] splits, 6 goes up into [2,4,6], which splits too, 4 goes up:

             [4]
           /     \
        [2]       [6]
       /   \     /   \
     [1]   [3] [5]   [7]
```

Order 5, keys 1 to 12: `[3,6,9]` over `[1,2] [4,5] [7,8] [10,11,12]`.

**Delete** takes a key out of its leaf. An inner key is replaced by its predecessor (the largest key under the child before it), which is then deleted from the leaf. On the way back up, every child left with too few keys is fixed. It **borrows** from its left sibling, else its right sibling, through the separator key in the parent. If neither sibling has a key to spare, it **merges** with a sibling and the separator comes down. A root left with no keys gives its place to its only child, and that is the only way the tree gets shorter.

```
 borrow (order 3): delete 10                   merge (order 3): delete 1 from the 1..7 tree

      [20,40]               [25,40]                  [4]                      [4,6]
     /   |   \     ->      /   |   \               /     \                  /   |   \
  [10] [25,30] [50]     [20] [30] [50]          [2]       [6]     ->    [2,3]  [5]  [7]
                                               /   \     /   \
 [ ] is short; its right sibling has a       [1]   [3] [5]   [7]
 spare key: 20 comes down, 25 goes up
                                               the empty leaf can't borrow from [3] (no spare key):
                                               it merges with it and 2 comes down: [2,3];
                                               the node that held 2 is now empty and merges
                                               with [6], 4 comes down; the empty root goes
```

| Member | What it does | Time |
|---|---|---|
| `bTree(m = 3)` | an empty tree of order m. Throws `std::invalid_argument` for m < 3 | O(1) |
| `insert(x)` | false if `x` is there already | O(m · log_m n) |
| `deleteKey(x)` | false if `x` isn't there | O(m · log_m n) |
| `search(x)`, `isInTree(x)` | the node holding `x` (or `nullptr`), or a bool | O(m · log_m n) |
| `print()` | the tree as `[keys](children)`, e.g. `[4]([2]([1],[3]),[6]([5],[7]))` | O(n) |
| `size()`, `order()`, `isEmpty()`, `returnRoot()` | queries | O(1) |

Within a node, the key is found with a linear scan (`findIndex`), which is fine for small m. A binary search would make it O(log m) per node.

```cpp
#include "trees/bTree.h"

bTree<int> tree(3);
for (int key = 1; key <= 7; key++)
	tree.insert(key);
tree.print();          // [4]([2]([1],[3]),[6]([5],[7]))
tree.deleteKey(1);
tree.print();          // [4,6]([2,3],[5],[7])
```

## Tasks

Odd tasks use the dynamic tree (`binaryTree`), even tasks the static one (`staticTree`).

| Folder | Task | Method added | Own headers |
|---|---|---|---|
| [Lab-0501](../../labs/trees/01-distinct-keys), [Lab-0502](../../labs/trees/02-distinct-keys-static) | Count the distinct keys (repeated keys counted once) | `differentNodes`, `numberOfSame` (+ `nodesTotal` in 0502) | `binaryTree.h`, `staticTree.h` |
| [Lab-0503](../../labs/trees/03-tree-height), [Lab-0504](../../labs/trees/04-tree-height-static) | Tree height | `depthOfTree` | `binaryTree.h`, `staticTree.h` |
| [Lab-0505](../../labs/trees/05-tree-moment), [Lab-0506](../../labs/trees/06-tree-moment-static) | Tree moment (number of nodes) | `momentOfTree` | `binaryTree.h`, `staticTree.h` |
| [Lab-0507](../../labs/trees/07-tree-leaves), [Lab-0508](../../labs/trees/08-tree-leaves-static) | Tree weight (number of leaves) | `leavesOfTree` / `numberOfLeaves` | `binaryTree.h`, `staticTree.h` |
| [Lab-0509](../../labs/trees/09-delete-leaves), [Lab-0510](../../labs/trees/10-delete-leaves-static) | Delete all leaves | `deleteAllLeaves` | `binaryTree.h`, `staticTree.h` |
| [Lab-0511](../../labs/trees/11-mirror-tree), [Lab-0512](../../labs/trees/12-mirror-tree-static) | Build a mirror image of the tree (left and right swapped at every node) | `mirrorTree` (+ `swapChildren` in 0512) | `binaryTree.h`, `staticTree.h` |
| [Lab-0513](../../labs/trees/13-merge-trees), [Lab-0514](../../labs/trees/14-merge-trees-static) | Merge two search trees into one search tree | `mergeTree`: both trees in order into one sorted array, rebuilt with `balanceTree` | `binaryTree.h`, `staticTree.h` |
| [Lab-0515](../../labs/trees/15-widest-level), [Lab-0516](../../labs/trees/16-widest-level-static) | The level with the most nodes | `mostNodesLevel`, walking level by level | `binaryTree.h`, `Queues.h`, `staticTree.h` |
| [Lab-0517](../../labs/trees/17-merge-heaps) | Merge two max-heaps | `binaryMaxHeap::mergeHeap`: drains both heaps, interleaves the items into a new heap | `heapTree.h` |
| [Lab-0520](../../labs/trees/20-max-to-min-heap) | Convert a max-heap into a min-heap | `binaryMaxHeap::convertHeap`: drains it into a `binaryMinHeap` | `heapTree.h` |

**Own headers** are the copies in the lab's folder. Each differs from the library's (the task's code is in it), so the lab includes it from its folder, and everything else from [`include/`](../../include). Labs 15 and 16 also keep their own `Queues.h`, whose queue of node pointers returns `nullptr` when empty and has a `getTail`; the other tree labs use the library's `stacks-queues/Queues.h`.

Each `main` builds a tree (Lab-0501 inserts 15 keys, of which 11 are distinct), prints it in order with indentation, runs the method and prints the result. Lab-0517 and Lab-0520 use array heaps from index 1 with `insertInto`, `deleteRoot` and an in-order `traverseHeap`. The handout's tasks 18 and 19 (static heap merge, dynamic heap conversion) have no folder of their own.

The tasks are summarized from the course's lab handout (in Serbian).

## Quirks

- `binaryTree::insert` puts a duplicate key on the **left** (see above), and `staticTree::insert` does the same. `avlTree`, `redBlackTree` and `bTree` ignore duplicates.
- `staticTree::insert` returns `false` and stores nothing when the array is full or the key's slot would be past its end.

## Building and running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/example-trees     # static tree demo, then AVL and red-black level orders
ctest --preset default -R '^test_(binaryTree|staticTree|heapTree|heapAlgorithms|treeAlgorithms|avlTree|redBlackTree|bTree)$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
