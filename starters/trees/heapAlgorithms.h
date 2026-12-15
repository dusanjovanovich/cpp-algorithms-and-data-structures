// @section includes
// STARTER: a copy of the library header with some parts left for you to write.
// Each "TODO <section>" says what to write; the library header in include/ is a
// solution. Build and run the check with: make check-starter-trees
#pragma once
#include "trees/heapTree.h"

// Algorithms on a plain array, with the sift steps of heapTree.h: the array
// becomes a d-ary heap in place, min or max.

// @section heapify
// every parent, from the last one back to the root, sinks into place:
// the subtrees under it are heaps already
template <typename type>
void heapify(type* array, long n, int d, bool isMin) {
	// TODO heapify: make array[0..n-1] a d-ary heap in place, min or max.
	// Hint: siftDown(array, n, i, d, isMin) every parent, from the last one, (n - 2) / d,
	// back to the root: the subtrees under it are heaps already. O(n) in all.
	(void)array;
	(void)n;
	(void)d;
	(void)isMin;
}

// @section heap-sort
// the root, which comes first, swaps with the heap's last item, which
// leaves the heap; the sorted part grows from the end, so a min-heap leaves
// the array largest first and a max-heap smallest first
template <typename type>
void heapSort(type* array, long n, int d, bool isMin) {
	// TODO heap-sort: sort the array in place: heapify it, then again and again swap the root
	// with the heap's last item, which leaves the heap, and sink the new root. A min-heap
	// leaves the array largest first, a max-heap smallest first.
	// Hint: swapItems(array, 0, size - 1), then siftDown(array, size - 1, 0, d, isMin).
	(void)array;
	(void)n;
	(void)d;
	(void)isMin;
}
