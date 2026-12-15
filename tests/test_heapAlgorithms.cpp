// heapify and heapSort: the arrays Graphed shows for its cases and presets, min and max,
// two to four children, ties, and random arrays against the heap property and a plain sort.
#include <cassert>
#include <algorithm>
#include <initializer_list>
#include <random>
#include <vector>
#include "trees/heapAlgorithms.h"

typedef void (*arrayAlgorithm)(int*, long, int, bool);

// runs the algorithm on a copy of input and compares it with expected
bool gives(arrayAlgorithm algorithm, std::initializer_list<int> input, int d, bool isMin, std::initializer_list<int> expected) {
	std::vector<int> array(input);
	algorithm(array.data(), (long)array.size(), d, isMin);
	return array == std::vector<int>(expected);
}

bool isHeap(const std::vector<int>& array, int d, bool isMin) {
	for (size_t i = 1; i < array.size(); i++)
		if (comesFirst(array[i], array[(i - 1) / d], isMin))
			return false;
	return true;
}

void graphedCases() {
	// presets: min-heap, max-heap, shuffled, ternary
	assert(gives(heapify, { 9, 4, 7, 1, 8, 3, 5 }, 2, true, { 1, 4, 3, 9, 8, 7, 5 }));
	assert(gives(heapify, { 9, 4, 7, 1, 8, 3, 5 }, 2, false, { 9, 8, 7, 1, 4, 3, 5 }));
	assert(gives(heapify, { 6, 2, 9, 1, 7, 3, 8 }, 2, true, { 1, 2, 3, 6, 7, 9, 8 }));
	assert(gives(heapify, { 12, 5, 9, 3, 14, 7, 1, 10 }, 3, true, { 1, 5, 9, 3, 14, 7, 12, 10 }));
	// a max-heap with four children each, and one with three
	assert(gives(heapify, { 1, 2, 3, 4, 5, 6, 7, 8, 9 }, 4, false, { 9, 8, 3, 4, 5, 6, 7, 1, 2 }));
	assert(gives(heapify, { 5, 9, 2, 7 }, 3, false, { 9, 5, 2, 7 }));
	// ties: the first of equal children wins, an equal child does not swap
	assert(gives(heapify, { 5, 1, 1 }, 2, true, { 1, 5, 1 }));
	assert(gives(heapify, { 1, 4, 4, 4, 2 }, 3, false, { 4, 2, 4, 4, 1 }));
	assert(gives(heapify, { 3, 2, 2, 9, 9 }, 2, true, { 2, 3, 2, 9, 9 }));
	assert(gives(heapify, { 7 }, 2, true, { 7 }));
	assert(gives(heapify, {}, 3, true, {}));

	// a min-heap leaves the array largest first, a max-heap smallest first
	assert(gives(heapSort, { 6, 2, 9, 1, 7 }, 2, true, { 9, 7, 6, 2, 1 }));
	assert(gives(heapSort, { 3, 1, 2 }, 2, false, { 1, 2, 3 }));
	assert(gives(heapSort, { 12, 5, 9, 3, 14, 7, 1, 10 }, 3, true, { 14, 12, 10, 9, 7, 5, 3, 1 }));
	assert(gives(heapSort, { 1, 2, 3, 4, 5, 6, 7, 8, 9 }, 4, false, { 1, 2, 3, 4, 5, 6, 7, 8, 9 }));
	assert(gives(heapSort, { 4 }, 2, true, { 4 }));
}

void randomRuns() {
	std::mt19937 random(2017);
	for (int run = 0; run < 300; run++) {
		int d = 2 + run % 3;
		bool isMin = run % 2 == 0;
		std::vector<int> array(random() % 40);
		for (int& key : array)
			key = (int)(random() % 30);

		std::vector<int> heap = array;
		heapify(heap.data(), (long)heap.size(), d, isMin);
		assert(isHeap(heap, d, isMin));
		assert(std::is_permutation(heap.begin(), heap.end(), array.begin()));

		std::vector<int> sorted = array;
		heapSort(sorted.data(), (long)sorted.size(), d, isMin);
		std::vector<int> expected = array;
		if (isMin)
			std::sort(expected.begin(), expected.end(), [](int a, int b) { return a > b; });
		else
			std::sort(expected.begin(), expected.end());
		assert(sorted == expected);
	}
}

int main() {
	graphedCases();
	randomRuns();
	return 0;
}
