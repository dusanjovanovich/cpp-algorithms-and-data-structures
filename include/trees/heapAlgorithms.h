// @section includes
#pragma once
#include "trees/heapTree.h"

// Algorithms on a plain array, with the sift steps of heapTree.h: the array
// becomes a d-ary heap in place, min or max.

// @section heapify
// every parent, from the last one back to the root, sinks into place:
// the subtrees under it are heaps already
template <typename type>
void heapify(type* array, long n, int d, bool isMin) {
	if (n < 2)
		return;
	for (long i = (n - 2) / d; i >= 0; i--)
		siftDown(array, n, i, d, isMin);
}

// @section heap-sort
// the root, which comes first, swaps with the heap's last item, which
// leaves the heap; the sorted part grows from the end, so a min-heap leaves
// the array largest first and a max-heap smallest first
template <typename type>
void heapSort(type* array, long n, int d, bool isMin) {
	heapify(array, n, d, isMin);
	for (long size = n; size > 1; size--) {
		swapItems(array, 0, size - 1);
		siftDown(array, size - 1, 0, d, isMin);
	}
}
