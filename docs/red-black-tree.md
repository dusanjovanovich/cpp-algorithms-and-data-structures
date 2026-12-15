# Red-black trees

Code: [`include/trees/redBlackTree.h`](../include/trees/redBlackTree.h).

## The rules

Every node is red or black, and the tree keeps four rules:

1. the root is black,
2. a red node has no red child,
3. every path from a node down to an empty slot passes the same number of black nodes (the node's *black height*),
4. empty slots count as black.

## Why the height is O(log n)

Take the root's black height b. By rule 3, every root-to-leaf path has exactly b black nodes. By rule 2, red nodes can't be adjacent, so the longest path alternates black and red and has at most 2b nodes, while the shortest has at least b. A tree whose every path has at least b black nodes holds at least 2^b − 1 nodes (its black nodes alone form a complete tree of height b). So:

```
 n ≥ 2^b − 1   →   b ≤ log₂(n + 1)   →   h ≤ 2b ≤ 2 · log₂(n + 1)
```

That is a looser bound than AVL's 1.44 log₂ n, and the looseness is what makes updates cheap.

## A view through 2-3-4 trees

A black node together with its red children is one node of a B-tree of order 4 (a 2-3-4 tree). It holds 1, 2 or 3 keys:

```
 red-black                     the same as a 2-3-4 node

     4B
    /  \                       [2  4  6]
  2R    6R             ->     /  |  |  \
 / \    / \
```

Rule 3 is the B-tree's "all leaves on one level", and rule 2 says a 2-3-4 node has at most 3 keys. Inserting into a full node and splitting it is exactly the recolour case below. See [B-trees](b-tree.md).

## Insert

Insert the key as in a plain search tree, as a **red** leaf. Rule 3 still holds (a red node adds no black), and only rule 2 can break, if the parent is red too. `insertFixup` repairs it upwards. N is the new node, P its parent, G the grandparent and U the uncle (P's sibling):

```
 case 1: U is red -> recolour            case 2: U black, N an inner grandchild
         P and U black, G red;                   rotate P so N becomes outer,
         repeat from G                           go to case 3

       G(B)              G(R)                  G(B)                G(B)
      /    \            /    \                /    \              /    \
    P(R)   U(R)  ->   P(B)   U(B)           P(R)   U(B)  ->     N(R)   U(B)
    /                 /                        \                /
  N(R)              N(R)                       N(R)           P(R)

 case 3: U black, N an outer grandchild -> rotate G, swap the colours of P and G: done

       G(B)                P(B)
      /    \              /    \
    P(R)   U(B)   ->    N(R)   G(R)
    /                             \
  N(R)                            U(B)
```

Case 1 can repeat up the tree (O(log n) recolourings), but cases 2 and 3 end the fix-up. So an insert does **at most two rotations**. Last, the root is coloured black (which can only add one black to every path at once).

## Worked example: inserting 1 to 8

Sorted input, the worst case for a plain search tree:

```
 +1   1B
 +2   1B, 2R right                                    parent black: fine
 +3   red 3 under red 2, uncle empty (black), outer  -> case 3: rotateLeft(1)
            2B
           /  \
         1R    3R
 +4   red 4 under red 3, uncle 1 red                 -> case 1: 1, 3 black, 2 red; root black again
            2B
           /  \
         1B    3B
                 \
                  4R
 +5   red 5 under red 4, uncle empty                 -> case 3 at 3: rotateLeft(3)
            2B
           /  \
         1B    4B
              /  \
            3R    5R
 +6   uncle 3 red                                    -> case 1 at 4: 3, 5 black, 4 red
 +7   under red 6, uncle empty                       -> case 3 at 5: rotateLeft(5)
            2B
           /  \
         1B    4R
              /  \
            3B    6B
                 /  \
               5R    7R
 +8   uncle 5 red -> case 1 at 6: 5, 7 black, 6 red; now 6 red under 4 red, uncle 1 black,
      outer -> case 3 at 2: rotateLeft(2)

                 4B
              /      \
           2R          6R
          /  \        /  \
        1B    3B    5B    7B
                            \
                             8R
```

Eight sorted keys, height 4, and every path from the root has 2 black nodes before the empty slot.

## Delete

Delete as in a search tree. A node with two children takes its in-order successor's key, and the successor (which has at most one child) is removed instead. Removing a **red** node changes no black heights. Removing a **black** node leaves its place one black short. If the child that moves up is red, it turns black and everything is fixed. Otherwise the place carries an "extra black" that `removeFixup` pushes around until it can be absorbed. With X the short place and S its sibling:

| case | situation | action |
|---|---|---|
| 1 | S is red | rotate the parent toward X, swap colours of S and the parent. S's old child, black, is X's new sibling, so go on to case 2, 3 or 4 |
| 2 | S black, both of S's children black | colour S red. Now the parent is short: move X up, and if the parent was red it absorbs the black and the fix-up ends |
| 3 | S black, S's far child black, near child red | rotate S away from X and swap colours, which makes the far child red. Go on to case 4 |
| 4 | S black, S's far child red | rotate the parent toward X, give S the parent's colour, make the parent and the far child black. Done |

Only case 2 can repeat, and it moves up a level each time, so a delete does **at most three rotations** (case 1, then case 3, then case 4).

Continuing from the tree above, `remove(1)`:

```
 1 is a black leaf: its place is short. S = 3, black, with two black (empty) children -> case 2:
 3 turns red, X moves up to 2, which is red: it turns black, done

                 4B
              /      \
           2B          6R
             \        /  \
              3R    5B    7B
                            \
                             8R
```

Then `remove(2)`: 2 is black with a red child, 3, which moves up and turns black. No fix-up is needed:

```
                 4B
              /      \
           3B          6R
                      /  \
                    5B    7B
                            \
                             8R
```

## Costs

| | time | rotations |
|---|---|---|
| search | O(log n) | — |
| insert | O(log n) | at most 2 |
| delete | O(log n) | at most 3 |
| space | key + colour + three pointers (left, right, parent) per node | |

The parent pointers let the fix-ups walk upwards without recursion, at the cost of keeping them right in every rotation (`replace` and the two rotations in the code do that).
