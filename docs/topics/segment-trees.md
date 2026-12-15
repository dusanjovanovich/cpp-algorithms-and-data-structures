# 12 · Segment trees

A segment tree in [`segmentTree.h`](../../include/segment-trees/segmentTree.h) answers range questions over an array: the sum, the minimum or the maximum of `values[lo..hi]`, chosen when the tree is made. It also takes changes to single values, and both operations run in O(log n). A plain array answers a range sum in O(n), and a prefix-sum array answers it in O(1) but needs O(n) per change. The segment tree is the balance between the two.

| File | Contents |
|---|---|
| [`segmentTree.h`](../../include/segment-trees/segmentTree.h) | `enum aggregate { SUM, MIN, MAX }`, `segmentTree<type>` |
| [`examples/segment-trees/main.cpp`](../../examples/segment-trees/main.cpp) | the demo |

The header carries `// @section` markers (`segtree-build`, `segtree-query`, `segtree-update`, …). The long-form explanation is in [docs/segment-tree.md](../segment-tree.md).

## Structure

The tree lives in an array, like a heap. Node `k` covers `values[lo..hi]`. Unless it is a leaf, its halves are node `2k` over `lo..mid` and node `2k + 1` over `mid + 1..hi`, with `mid = (lo + hi) / 2`. The root is node 1, over the whole array.

```
 values: 5 8 6 3 2 7         sums
 index:  0 1 2 3 4 5
                  1: 31 [0..5]
               /               \
       2: 19 [0..2]          3: 12 [3..5]
        /        \             /        \
   4: 13 [0..1]  5: 6     6: 5 [3..4]   7: 7
    /     \                 /     \
  8: 5   9: 8           12: 3   13: 2
```

**Why 4n slots.** The tree has 2n − 1 nodes, but with this numbering they don't sit in `1 … 2n−1`: when n isn't a power of two, the deepest leaves get numbers up to almost 4n (nodes 12 and 13 here, for n = 6). `4n` is always enough, and slots that no node uses (10 and 11 here) stay unset.

## Operations

**Build.** The constructor copies the values and builds every node from its two halves, bottom up. A leaf holds its value. O(n).

**`query(lo, hi)`** starts at the root. A node entirely outside the range gives nothing, a node entirely inside it gives its value whole, and a node partly inside asks both halves and combines what they give. On every level, at most two nodes are partly inside (the ones holding the ends of the range), so a query visits O(log n) nodes.

```
 query(1, 4) on the sums

 node  covers   vs 1..4        action
 1     0..5     partly         ask 2 and 3
 2     0..2     partly         ask 4 and 5
 4     0..1     partly         ask 8 and 9
 8     0..0     outside        nothing
 9     1..1     inside         8
 5     2..2     inside         6
 3     3..5     partly         ask 6 and 7
 6     3..4     inside         5
 7     5..5     outside        nothing

 8 + 6 + 5 = 19          three whole nodes instead of four values
```

**`update(index, value)`** sets the leaf, then recomputes each node on the way back up to the root, one per level. O(log n).

```
 update(3, 10): leaf 12 = 10, then
 6  [3..4] = 10 + 2  = 12
 3  [3..5] = 12 + 7  = 19
 1  [0..5] = 19 + 19 = 38         query(1, 4) now gives 8 + 6 + 12 = 26
```

The same structure works for any associative `combine`, here `+`, `min` and `max`. The query skips halves that give nothing, so it never needs an identity value (such as 0 for sums or +∞ for minimums).

## API and costs

| Member | What it does | Time |
|---|---|---|
| `segmentTree(values, n, kind = SUM)` | copies the values, builds the tree. Throws `std::invalid_argument` for n < 1 | O(n) |
| `query(lo, hi)` | the sum / minimum / maximum of `values[lo..hi]`. Throws `std::out_of_range` for a bad range | O(log n) |
| `update(index, value)` | sets one value | O(log n) |
| `value(i)`, `size()` | a stored value, n | O(1) |
| `node(k)` | node k's value, for tests and teaching | O(1) |
| `print()` | every node with its range, indented by depth | O(n) |

Space: `4n` tree slots plus a copy of the n values. Copying is deleted, and the destructor frees both arrays.

```cpp
#include "segment-trees/segmentTree.h"

int values[] = { 5, 8, 6, 3, 2, 7 };
segmentTree<int> sums(values, 6);          // SUM by default
int s = sums.query(1, 4);                  // 19
sums.update(3, 10);
s = sums.query(1, 4);                      // 26

int other[] = { 4, 9, 1, 7, 3 };
segmentTree<int> lows(other, 5, MIN);
int low = lows.query(3, 4);                // 3
```

## What the program does

[`examples/segment-trees/main.cpp`](../../examples/segment-trees/main.cpp) builds the sum tree above and prints it, answers `query(1, 4)` = 19 and `query(0, 5)` = 31, sets `values[3]` to 10, then prints the tree and asks again (26). Last, it builds a minimum and a maximum tree over `4 9 1 7 3`: the minimum of `3..4` is 3 and the maximum of `0..2` is 9.

## Running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/example-segment-trees
ctest --preset default -R '^test_segmentTree$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
