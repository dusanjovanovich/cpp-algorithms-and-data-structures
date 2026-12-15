# Sorting

Code: [`include/sorting/sortingAlgorithms.h`](../include/sorting/sortingAlgorithms.h) (the same file as in [01](topics/arrays.md)), and `heapSort` in [05's `heapAlgorithms.h`](../include/trees/heapAlgorithms.h). The [09 topic page](topics/sorting.md) traces each sort on a small array. This page explains why they cost what they cost.

## Two families

**Comparison sorts** learn about the data only by comparing two items: bubble, selection, insertion, merge, quick and heap sort. **Distribution sorts** use the keys' values directly as array indexes: counting, bucket and radix sort. That is how the latter beat a bound that holds for every comparison sort.

## The n log n lower bound for comparison sorts

A comparison sort's run is a binary decision tree: each comparison has two outcomes, and each leaf is one final ordering. All n! orderings of the input must reach different leaves, and a binary tree with n! leaves has height at least log₂(n!) ≈ n log₂ n − 1.44 n. So every comparison sort needs Ω(n log n) comparisons in the worst case. Merge sort and heap sort meet that bound, and quick sort meets it on average.

## The quadratic sorts

Bubble, selection and insertion sort each grow a sorted part by one item per pass, and each pass can scan the whole unsorted part: n + (n−1) + … + 1 = n(n−1)/2 comparisons, O(n²).

```
 n         n²/2 comparisons     at ~10⁹ per second
 10³       5 · 10⁵              0.5 ms
 10⁵       5 · 10⁹              5 s
 10⁷       5 · 10¹³             14 hours
```

Insertion sort stands out among them. On nearly sorted input each item moves only a few places, so it runs in O(n + inversions), which is O(n) for sorted input. That is why fast library sorts switch to insertion sort for small or nearly sorted pieces. Selection sort makes the fewest swaps (n − 1), which matters when writes are expensive.

## Merge sort

Divide the array in halves, sort each recursively, then merge: repeatedly take the smaller front item of the two halves.

```
 levels of the recursion:   log₂ n
 work per level:            every item merged once: n
 total:                     O(n log n) in every case
```

It needs an O(n) buffer for merging, and it is **stable** (on a tie the left half's item goes first). That makes it the usual choice for sorting records by several keys, and for linked lists and external (disk) sorting.

## Quick sort

Pick a pivot, partition the array into "≤ pivot" and "≥ pivot", and sort both parts recursively. The partition is in place, so no buffer is needed. If the pivot splits evenly, the recursion is log₂ n deep and the total is O(n log n). If it always picks the smallest item (for example, the first item of sorted input), the parts are n − 1 and 0, and the total is O(n²).

The code picks the **middle** item as the pivot, so sorted and reverse-sorted input split evenly. It uses Hoare's partition (two indexes walking toward each other), which handles many equal keys well. And it recurses into the smaller part and loops on the larger, so the stack never grows beyond O(log n), even when the splits are bad. On average quick sort does about 1.39 n log₂ n comparisons, more than merge sort's n log₂ n, but its in-place inner loop is so tight that it is usually the fastest in practice.

## Heap sort

Build a heap in O(n), then extract the root n times at O(log n) each. That is O(n log n) in the worst case and in place, but not stable, and its scattered memory accesses make it slower than quick sort in practice. See [heaps](heaps.md).

## Distribution sorts

**Counting sort** (values in `0 … k`): count each value, turn the counts into prefix sums (`count[v]` = how many items are ≤ v) and place each item at its value's position. That is O(n + k) time and space. It is excellent when k is about n, and wasteful when k is much larger: the benchmark passes k = 100 n, so the last round needs a billion counters. A pass that places items back to front is stable. The code's pass runs front to back, which isn't, but for plain integers that is invisible.

**Radix sort**: sort by the last digit, then the one before it, …, then the first, each time with a **stable** counting sort over the 10 digit values. After the pass for digit i, the items are sorted by their last i digits. Stability is what preserves that from one pass to the next. d digits give O(d · (n + 10)), with only 10 counters per pass, so the range doesn't matter.

```
 why stability matters, sorting 21 and 12 by tens after the ones:

 by ones:        21 12          (1 < 2)
 by tens:        12 21          12 (tens 1) before 21 (tens 2)

 two items with the same tens digit keep the order the ones pass gave them: 13 11 -> by ones 11 13 -> by tens 11 13
```

**Bucket sort**: split the value range into n equal buckets, drop each item into its bucket, sort each bucket and concatenate. For uniformly spread values each bucket holds O(1) items, so the total is O(n). If all items fall into one bucket, it is the cost of the inner sort, here `std::sort`, O(n log n).

## Summary

| | time | extra space | stable | best for |
|---|---|---|---|---|
| insertion | O(n²), O(n) if nearly sorted | O(1) | yes | small or nearly sorted input |
| merge | O(n log n) | O(n) | yes | guaranteed time, stability, lists |
| quick | O(n log n) average | O(log n) | no | general in-memory sorting |
| heap | O(n log n) | O(1) | no | guaranteed time without extra memory |
| counting | O(n + k) | O(n + k) | can be | small integer ranges |
| radix | O(d · n) | O(n) | yes | fixed-width integers and strings |
| bucket | O(n) average | O(n) | depends on the inner sort | uniformly spread values |
