# Binary search trees

Code: [05 trees and heaps](topics/trees.md): `binaryTree.h`, `staticTree.h`, `treeAlgorithms.h`.

## The invariant

A binary search tree keeps one rule at every node:

> every key in the left subtree ≤ the node's key < every key in the right subtree

(`binaryTree.h` sends equal keys left, hence the ≤.) The rule means a single comparison at each node tells you which half to continue in, exactly like binary search on a sorted array, but with O(h) inserts and deletes instead of O(n) shifts.

```
               50
            /      \
          30        70             in order: 20 30 35 40 45 50 60 65 70 80
         /  \      /  \            (left, node, right gives the keys sorted)
       20    40  60    80
            /  \   \
          35   45   65
```

## Search and insert

Search walks down from the root: left when the key is smaller, right when it is larger, stop at the key or at an empty slot. Insert does the same walk and hangs a new leaf in the empty slot where the search ended, so the invariant holds by construction.

```
 insert 42:  50: 42 < 50, left  ->  30: 42 > 30, right  ->  40: 42 > 40, right  ->  45: 42 < 45, left: empty

                       40
                      /  \
                    35    45
                         /
                       42          new leaf
```

Both cost O(h). The height h depends entirely on the order of the inserts:

```
 insert 1 2 3 4 5           insert 3 1 4 2 5 (or any "balanced-looking" order)

 1                               3
  \                            /   \
   2                          1     4
    \                          \     \
     3        h = 5             2     5        h = 3
      \
       4
        \
         5
```

With a random insertion order, a node's expected depth is about 1.39 · log₂ n (28 for a million keys) and the height about 2.99 · log₂ n (60). A sorted order gives a chain, h = n. Balanced trees ([AVL](avl-tree.md), [red-black](red-black-tree.md), [B-trees](b-tree.md)) exist to rule out the chain.

`binaryTree::balanceTree(data, first, last)` builds a balanced tree from a sorted array by inserting the middle first, then the middles of both halves, recursively.

## Delete: three cases

1. **A leaf** is simply removed.
2. **A node with one child** is replaced by that child. Everything in the child's subtree was already on the correct side of the node's parent, so the invariant holds.
3. **A node with two children** can't just be removed. Two approaches:

**Delete by copying.** Find a key that can take the node's place without breaking the rule: the largest key of the left subtree (the in-order *predecessor*) or the smallest of the right subtree (the *successor*). Copy it into the node, then delete it from its subtree. That second delete is easy: the predecessor has no right child and the successor has no left child (otherwise they wouldn't be the largest or smallest), so it falls under case 1 or 2.

```
 delete 50 (two children)

 predecessor = rightmost of the left subtree: 30 -> 40 -> 45
 successor   = leftmost of the right subtree: 70 -> 60 (no left child)

 deleteByCopying (predecessor)         deleteByCopyingSuccessor
          45                                    60
        /    \                                /    \
      30      70                            30      70
     /  \    /  \                          /  \    /  \
   20   40  60   80                      20   40  65   80
        /     \                               /  \
      35       65                           35    45
```

**Delete by merging** (`deleteByMerging`) hangs the right subtree under the rightmost node of the left subtree and lets the left subtree take the node's place. It is correct too, since everything on the right is larger than everything on the left. But it can make the tree much taller, as the [05 topic page](topics/trees.md#binary-search-tree-binarytreetype) shows.

Always deleting by predecessor slowly skews a tree to the right over many deletions. Alternating between the two copying variants avoids that. The AVL and red-black trees use the successor and rebalance afterwards anyway.

## Traversals

```
 preorder   node, left, right     50 30 20 40 35 45 70 60 65 80     copies a tree, writes it as an expression in prefix
 inorder    left, node, right     20 30 35 40 45 50 60 65 70 80     sorted order
 postorder  left, right, node     20 35 45 40 30 65 60 80 70 50     frees a tree (children before parent)
 level      by depth, with a queue 50 30 70 20 40 60 80 35 45 65   shortest-path-like, prints by level
```

The recursive traversals use O(h) stack. `binaryTree` also has iterative versions with an explicit `Stack`: preorder pushes the right child before the left so that the left is popped first. `treeAlgorithms.h` has the four orders as free function templates that work on `binaryTree`, `avlTree` and `redBlackTree` alike.

## The array layout

`staticTree.h` stores the same tree in an array, with node i's children at `2i + 1` and `2i + 2`. No pointers are needed, but the array must have a slot for every position the tree *could* use down to its height: 2^h − 1 slots. A complete tree fills them all, which is why heaps use this layout. A chain of 20 keys would need a million slots. Moving a subtree in the array (as a delete has to) means copying every node of it to new indexes, which is O(n) instead of the O(1) pointer change in `binaryTree`.
