// binaryMinHeap: insert, deleteRoot in order, the capacity, and heapSort into the given array.
// dHeap: the arrays Graphed shows after its inserts and extracts, min and max,
// two to four children, ties, and the heap property over random operations.
#include <cassert>
#include <initializer_list>
#include <random>
#include "trees/heapTree.h"

// the heap's array is exactly these keys
bool holds(dHeap<int>& heap, std::initializer_list<int> keys) {
	if (heap.size() != (long)keys.size())
		return false;
	long i = 0;
	for (int key : keys)
		if (heap.at(i++) != key)
			return false;
	return true;
}

bool isHeap(dHeap<int>& heap, int d, bool isMin) {
	for (long i = 1; i < heap.size(); i++)
		if (comesFirst(heap.at(i), heap.at((i - 1) / d), isMin))
			return false;
	return true;
}

void fill(dHeap<int>& heap, std::initializer_list<int> keys) {
	for (int key : keys)
		heap.insert(key);
}

void graphedCases() {
	// Graphed's min-heap preset, 9 4 7 1 8 3 5 heapified: 1 4 3 9 8 7 5
	dHeap<int> heap(20);
	fill(heap, { 1, 4, 3, 9, 8, 7, 5 });
	assert(holds(heap, { 1, 4, 3, 9, 8, 7, 5 }));	// in heap order already: nothing rises
	heap.insert(0);									// rises to the root
	assert(holds(heap, { 0, 1, 3, 4, 8, 7, 5, 9 }));
	heap.insert(10);								// stays
	assert(holds(heap, { 0, 1, 3, 4, 8, 7, 5, 9, 10 }));

	dHeap<int> taken(20);
	fill(taken, { 1, 4, 3, 9, 8, 7, 5 });
	assert(taken.extract() == 1 && taken.extract() == 3 && taken.extract() == 4);
	assert(holds(taken, { 5, 7, 8, 9 }));

	dHeap<int> two(4);
	fill(two, { 1, 2 });
	assert(two.extract() == 1 && two.extract() == 2 && two.isEmpty());

	// a max-heap with three children each: 5 9 2 7 heapified is 9 5 2 7
	dHeap<int> ternary(10, 3, false);
	fill(ternary, { 9, 5, 2, 7 });
	assert(holds(ternary, { 9, 5, 2, 7 }));
	ternary.insert(8);
	assert(holds(ternary, { 9, 8, 2, 7, 5 }));

	dHeap<int> empty(10);
	fill(empty, { 5, 3, 8, 1 });
	assert(holds(empty, { 1, 3, 8, 5 }));

	// ties: an equal key does not rise, and the first of equal children sinks the root
	dHeap<int> ties(10);
	fill(ties, { 1, 2, 3, 2, 2 });
	assert(holds(ties, { 1, 2, 3, 2, 2 }));
	dHeap<int> sink(10);
	fill(sink, { 1, 2, 2, 3, 3 });
	assert(sink.extract() == 1 && holds(sink, { 2, 3, 2, 3 }));
	assert(sink.extract() == 2 && holds(sink, { 2, 3, 3 }));
	dHeap<int> wide(10, 4, false);
	fill(wide, { 9, 5, 5, 5, 1, 5 });
	assert(holds(wide, { 9, 5, 5, 5, 1, 5 }));
	assert(wide.extract() == 9 && holds(wide, { 5, 5, 5, 5, 1 }));
}

void limits() {
	dHeap<int> heap(2);
	heap.insert(1);
	heap.insert(2);
	bool thrown = false;
	try { heap.insert(3); }
	catch (const std::runtime_error&) { thrown = true; }
	assert(thrown && heap.getRoot() == 1);
	heap.extract();
	heap.extract();
	thrown = false;
	try { heap.extract(); }
	catch (const std::runtime_error&) { thrown = true; }
	assert(thrown);
	thrown = false;
	try { dHeap<int> unary(5, 1); }
	catch (const std::invalid_argument&) { thrown = true; }
	assert(thrown);
}

// random inserts and extracts: the heap property after each, the roots in order
void randomRuns() {
	std::mt19937 random(2017);
	for (int d = 2; d <= 4; d++)
		for (int order = 0; order < 2; order++) {
			bool isMin = order == 0;
			dHeap<int> heap(64, d, isMin);
			int last = 0;
			bool taking = false;
			for (int step = 0; step < 2000; step++) {
				bool insert = heap.isEmpty() || (heap.size() < 64 && random() % 3 != 0);
				if (insert) {
					heap.insert((int)(random() % 50));
					taking = false;
				}
				else {
					int root = heap.extract();
					assert(!taking || !comesFirst(root, last, isMin));	// no root comes before the one taken just before
					last = root;
					taking = true;
				}
				assert(isHeap(heap, d, isMin));
			}
		}
}

int main() {
	graphedCases();
	limits();
	randomRuns();

	binaryMinHeap<int> heap(6);		// array[0] is unused: room for 5
	int keys[] = { 5, 3, 8, 1, 4, 9 };
	for (int key : keys)
		heap.insertInto(key);		// the sixth does not fit
	int expected[] = { 1, 3, 4, 5, 8 };
	for (int key : expected)
		assert(heap.deleteRoot() == key);
	assert(heap.isEmpty());

	bool thrown = false;
	try { heap.deleteRoot(); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);

	heap.insertInto(2);
	assert(heap.deleteRoot(0) == 2);	// the old signature still works

	int data[] = { 7, 2, 9, 2, 5, 0, 6 };
	heap.heapSort(data, 7);
	for (int i = 1; i < 7; i++)
		assert(data[i - 1] <= data[i]);
	assert(data[0] == 0 && data[6] == 9);
	return 0;
}
