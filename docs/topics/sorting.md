# 09 · Sorting algorithms

A benchmark of eight sorting algorithms on randomly filled arrays of 10 to 10 million integers. They all live in [`sortingAlgorithms.h`](../../include/sorting/sortingAlgorithms.h) as free function templates over the `Array<type>` class from [`arrayImplementation.h`](../../include/arrays/arrayImplementation.h), following the repository's design rule: the structure is a class, and the algorithms that use it are free functions next to it.

In the course, 01 and 09 each carried a copy of both headers, and the copies were identical; the repository keeps one, in [`include/arrays/`](../../include/arrays) and [`include/sorting/`](../../include/sorting). The benchmark is [`examples/sorting/main.cpp`](../../examples/sorting/main.cpp). `Array<type>` is documented in [01's topic page](arrays.md). The long-form explanations are in [docs/sorting.md](../sorting.md).

## The algorithms

| Function | Idea | Best | Average | Worst | Extra space | Stable |
|---|---|---|---|---|---|---|
| `bubbleSort(a, print)` | swap neighbours out of order, the smallest bubbles to the front each pass | O(n²) | O(n²) | O(n²) | O(1) | yes |
| `selectionSort(a, print)` | swap the minimum of the rest into place | O(n²) | O(n²) | O(n²) | O(1) | no |
| `insertionSort(a, print)` | shift larger items right, drop the next item into the gap | O(n) | O(n²) | O(n²) | O(1) | yes |
| `mergeSort(a, print)` | sort both halves, merge them through one buffer | O(n log n) | O(n log n) | O(n log n) | O(n) | yes |
| `quickSort(a, print)` | Hoare partition around the middle item, recurse | O(n log n) | O(n log n) | O(n²) | O(log n) stack | no |
| `countSort(a, range, print)` | count each value, prefix sums give each value's final position | O(n + k) | O(n + k) | O(n + k) | O(n + k) | no, as written |
| `bucketSort(a, n, print)` | n buckets over the value range, `std::sort` each | O(n) | O(n) for uniform data | O(n log n) | O(n) | no |
| `radixSort(a, n, print)` | a stable counting sort per decimal digit, least significant first | O(d·(n + 10)) | O(d·(n + 10)) | O(d·(n + 10)) | O(n) | yes |

k is the value range (`range + 1`), and d the number of decimal digits of the largest value. `print = true` prints the array after sorting. Every sort is ascending.

```cpp
#include "sorting/sortingAlgorithms.h"

Array<int> a(6);
int values[] = { 5, 2, 9, 1, 6, 3 };
for (int i = 0; i < 6; i++)
	a[i] = values[i];

mergeSort(a, false);          // 1 2 3 5 6 9
countSort(a, 9, false);       // values must lie in 0..range
radixSort(a, 6, true);        // non-negative ints only; prints the result
```

## Traces

All on `5 2 9 1 6 3` unless noted.

**Bubble sort** walks from the end to the front, so each pass carries the smallest remaining item to the front of the unsorted part:

```
 pass 0:  5 2 9 1 6 3  ->  1 5 2 9 3 6      1 travelled from index 3 to 0
 pass 1:                   1 2 5 3 9 6
 pass 2:                   1 2 3 5 6 9
 pass 3, 4: no swaps (the implementation still runs them: no early exit)
```

**Selection sort** swaps the minimum of the rest into place, one position per pass:

```
 i=0: min 1  -> 1 2 9 5 6 3
 i=1: min 2  -> 1 2 9 5 6 3
 i=2: min 3  -> 1 2 3 5 6 9
 i=3, i=4: already in place
```

**Insertion sort** keeps a sorted prefix and inserts the next item into it:

```
 [5] 2 9 1 6 3
 [2 5] 9 1 6 3
 [2 5 9] 1 6 3
 [1 2 5 9] 6 3        1 shifts past 9, 5, 2
 [1 2 5 6 9] 3
 [1 2 3 5 6 9]
```

**Merge sort** splits at `low + (high − low) / 2` down to single items, then merges back up. A merge takes from the left half on ties, which keeps it stable:

```
          5 2 9 1 6 3
         /           \
     5 2 9           1 6 3
     /   \           /   \
    5    2 9        1    6 3
         / \             / \
        2   9           6   3
         \ /             \ /
    5    2 9        1    3 6
     \   /           \   /
     2 5 9           1 3 6
         \           /
          1 2 3 5 6 9
```

**Quick sort** picks the middle item as the pivot and moves two indexes toward each other, swapping pairs that are on the wrong side. It then recurses into the smaller part and loops on the larger one, which keeps the stack depth at O(log n) even in the worst case:

```
 pivot a[2] = 9:    5 2 [9] 1 6 3     i stops at 9, j stops at 3: swap
                    5 2 3 1 6 9       i runs to index 5, j stays at 4: crossed
 parts: 5 2 3 1 6 | 9                 recurse on the smaller part (9), loop on the rest
 pivot a[2] = 3:    5 2 [3] 1 6       swap 5 and 1, then 3 with itself
                    1 2 3 5 6         parts: 1 2 | 5 6 ...
```

**Counting sort** on `3 1 4 1 5 2`, range 5:

```
 value:          0  1  2  3  4  5
 count:          0  2  1  1  1  1
 prefix sums:    0  2  3  4  5  6       count[v] = how many items are <= v

 place each item at count[v] - 1, then decrement count[v]:
 3 -> 3   1 -> 1   4 -> 4   1 -> 0   5 -> 5   2 -> 2       output: 1 1 2 3 4 5
```

The placing pass runs front to back, so the second of two equal items lands before the first. For plain integers that is invisible. A stable version runs the pass back to front, as the radix sort's digit pass does.

**Bucket sort** makes n buckets over `[min, max]`, puts item x into bucket `(x − min) · n / (max − min + 1)`, sorts each bucket and concatenates them:

```
 n = 6, min 1, max 9:   5 -> 2   2 -> 0   9 -> 5   1 -> 0   6 -> 3   3 -> 1

 bucket:  0      1    2    3    4    5
         [2,1]  [3]  [5]  [6]  []   [9]
         [1,2]                                 -> 1 2 3 5 6 9
```

**Radix sort** on `170 45 75 90 802 24 2 66`, one stable counting pass per decimal digit:

```
 by ones:      170  90 802   2  24  45  75  66
 by tens:      802   2  24  45  66 170  75  90
 by hundreds:    2  24  45  66  75  90 170 802
```

Each pass must be stable. When the hundreds pass meets 75 and 90 (both 0 there), it keeps the order the tens pass gave them.

## What the program does

[`examples/sorting/main.cpp`](../../examples/sorting/main.cpp) starts with 10 elements and multiplies the size by ten every round, up to 10 million. Each round draws values from `0 … 100·n`, refills the array before every algorithm and prints the time each one takes:

```
 n = 10        bubble selection insertion  merge quick count bucket radix
 n = 100       bubble selection insertion  merge quick count bucket radix
 n = 1000      ...
 n = 10000     ...
 n = 100000                                merge quick count bucket radix    (the O(n²) sorts are skipped)
 ...
 n = 10^7                                  merge quick count bucket radix
```

The three O(n²) sorts run only up to 10,000 elements (`if (arrayLength >= 100000) goto nlogn;`). Each tenfold step makes them about a hundred times slower, so at 10 million elements every one of them would take many hours.

## Quirks

- **Counting sort allocates its whole value range.** It needs `range + 1` counters, and the benchmark passes `range = 100·n`. At n = 10 million that is a billion counters, 8 GB with 64-bit `unsigned long` on macOS and Linux (4 GB on Windows, where `unsigned long` is 32 bits), plus the output array. On a machine with less memory, the last round swaps or fails. Counting sort pays off only when the range is close to n.
- `radixSort` and the radix `countSort(int[], n, exp)` helper work on a copy as `int`. Negative values would index the digit counts with a negative digit, so the data must be non-negative.
- `bucketSort` and `radixSort` take the length as a parameter instead of reading `getLength()`. Pass the array's length.

## Running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/example-sorting    # the default preset is Release, for realistic timings
ctest --preset default -R '^test_(sortingAlgorithms|arrayImplementation)$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
