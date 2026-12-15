# B-trees

Code: [`include/trees/bTree.h`](../include/trees/bTree.h).

## Why wide nodes

Binary trees are tall: a million keys need at least 20 levels. When each node visit is a disk read (milliseconds) rather than a memory read (nanoseconds), 20 reads per search is too many. A B-tree puts many keys in each node, sized to one disk block, so the tree is short and wide. With 100 keys per node, three levels hold a million keys. Databases and file systems index their data with B-trees (and B+ trees) for this reason.

## The rules (order m)

1. A node holds at most m − 1 keys, in sorted order, and an inner node with k keys has k + 1 children.
2. `children[i]` holds exactly the keys between `keys[i−1]` and `keys[i]`.
3. Every node except the root holds at least ⌈m/2⌉ − 1 keys.
4. All leaves are on the same level.

```
 order 4: 1 to 3 keys per node, 2 to 4 children

               [30 | 60 | 90]
              /     |    |    \
      [10 20]  [40 50]  [70 80]  [100]
      < 30     30..60   60..90   > 90
```

Rule 4 is the remarkable one. The tree is perfectly balanced at all times, because it grows and shrinks only at the **root**.

## Height

With each non-root node holding at least t = ⌈m/2⌉ children, level d below the root has at least 2 · t^(d−1) nodes, so

```
 n ≥ 2 · t^(h−1) − 1     →     h ≤ 1 + log_t((n + 1) / 2)
```

That is O(log_m n). For m = 3 it looks like a balanced binary tree, and for m = 200 a billion keys fit in five levels.

## Search

At each node, find the first key not smaller than the target (`findIndex`, a linear scan). It is either the target itself, or the target can only be in the child just before it. Cost: O(m) per node × O(log_m n) levels.

## Insert: split on the way up

Insert into the right leaf. If the leaf now has m keys (one too many), **split** it: the middle key `keys[m/2]` moves up into the parent, and the keys on either side become two nodes. The parent may overflow in turn and split too. If the root splits, a new root holds the single middle key, and the tree gets one level taller.

Order 4 (at most 3 keys), inserting 10, 20, …, 100 (from the code):

```
 +10 +20 +30    [10 20 30]

 +40            [10 20 30 40] has 4 keys: split around keys[2] = 30

                     [30]
                    /    \
             [10 20]      [40]

 +50 +60        [30]([10 20], [40 50 60])

 +70            [40 50 60 70] splits around 60, which goes up

                   [30 | 60]
                  /    |    \
           [10 20] [40 50]  [70]

 +80 +90 +100   [70 80 90 100] splits around 90:

               [30 | 60 | 90]
              /     |    |    \
      [10 20]  [40 50]  [70 80]  [100]
```

With an even m, a full node has an even number of keys and no exact middle. Here the left half keeps the extra key (`[10 20]` and `[40]`).

## Delete: borrow or merge on the way up

Delete from a leaf directly. To delete a key from an inner node, replace it with its predecessor (the largest key in the child before it, which is always in a leaf) and delete that from the leaf instead. Afterwards, every node on the path that dropped below the minimum is fixed by its parent:

- **borrow from the left sibling** if it has a key to spare: the separator in the parent comes down into the short node, and the sibling's last key goes up to replace it (a rotation through the parent);
- otherwise **borrow from the right sibling**, the mirror image;
- otherwise **merge** with a sibling: the two nodes and the separator between them become one node. The parent loses a key and may fall short in turn.

If the root ends up with no keys, its only child becomes the root and the tree gets one level shorter. Order 4 (minimum 1 key), continuing from the tree above:

```
 -100   [100] is now empty. The left sibling [70 80] has a key to spare: borrow from the left.
        80 goes up, 90 comes down.

               [30 | 60 | 80]
              /     |    |    \
      [10 20]  [40 50]   [70]   [90]

 -10    [20] still has 1 key, the minimum: nothing to fix

 -20    [ ] is empty. It has no left sibling, and [40 50] can spare a key: borrow from the right.
        30 comes down, 40 goes up.

               [40 | 60 | 80]
              /     |    |    \
         [30]    [50]    [70]   [90]

 -50    [ ] is empty. The left sibling [30] has no spare key: merge [30] + 40 + [ ] into [30 40].

                  [60 | 80]
                 /    |    \
          [30 40]   [70]   [90]
```

## Costs

| | time | disk reads |
|---|---|---|
| search | O(m · log_m n) | O(log_m n) |
| insert | O(m · log_m n) | O(log_m n) |
| delete | O(m · log_m n) | O(log_m n) |
| space | at most m keys and m + 1 child pointers per node, each node at least half full | |

The m factor is the in-node scan. A binary search within the node would make it O(log m), and for disk-resident trees it doesn't matter, since reading the block dominates.

The node arrays have room for m keys and m + 1 children, one more than the rules allow, so an insert can overflow a node for a moment and split it afterwards.
