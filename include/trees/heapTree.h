// @section includes
#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

// @section min-heap
// a binary min-heap kept from 1: the children of i are 2i and 2i + 1
template <typename type>
class binaryMinHeap {
protected:
	type* array;
	long length;
	long numberOfElements;
public:
	binaryMinHeap(long newLength) {
		length = newLength;
		numberOfElements = 0;
		array = new type[length];
	}

	binaryMinHeap(const binaryMinHeap<type>&) = delete;	// owns its array: no shallow copies
	binaryMinHeap<type>& operator=(const binaryMinHeap<type>&) = delete;

	~binaryMinHeap() {
		delete[] array;
	}

	bool isEmpty() {
		return numberOfElements == 0;
	}

	// elements live in array[1] to array[length - 1]: a heap of length holds length - 1 elements
	void insertInto(type element) {
		if (numberOfElements == length - 1)
			return;
		numberOfElements++;
		int i = numberOfElements;
		while (i > 1 && array[i / 2] > element) {
			array[i] = array[i / 2];
			i = i / 2;
		}
		array[i] = element;
	}

	// the parameter is not used, kept for callers of the old signature
	type deleteRoot(type element) {
		return deleteRoot();
	}

	type deleteRoot() {
		if (numberOfElements == 0)
			throw std::exception();

		type result = array[1];
		type last = array[numberOfElements];
		numberOfElements--;
		long i = 1;

		while (i * 2 <= numberOfElements) {
			long child = 2 * i;
			if (child + 1 <= numberOfElements && array[child + 1] < array[child])
				child = child + 1;
			if (last <= array[child])
				break;
			array[i] = array[child];
			i = child;
		}

		array[i] = last;
		return result;
	}

	// sorts data in ascending order
	void heapSort(type* data, long length) {
		binaryMinHeap<type> heap(length + 1);

		for (long i = 0; i < length; i++)
			heap.insertInto(data[i]);

		long i = 0;
		while (!heap.isEmpty())
			data[i++] = heap.deleteRoot();
	}
};

// @section sift
// A d-ary heap kept from 0: the children of i are d * i + 1 to d * i + d,
// its parent is (i - 1) / d. A min-heap puts the smallest key first,
// a max-heap the largest.

// whether a comes before b in the heap's order
template <typename type>
bool comesFirst(type a, type b, bool isMin) {
	return isMin ? a < b : a > b;
}

template <typename type>
void swapItems(type* array, long i, long j) {
	type tmp = array[i];
	array[i] = array[j];
	array[j] = tmp;
}

// the item at i swaps with its parent while it comes before it
template <typename type>
void siftUp(type* array, long i, int d, bool isMin) {
	while (i > 0) {
		long parent = (i - 1) / d;
		if (!comesFirst(array[i], array[parent], isMin))
			break;
		swapItems(array, i, parent);
		i = parent;
	}
}

// the item at i swaps with the child that comes first (the first of equal ones)
// while that child comes before it; the heap is array[0] to array[size - 1]
template <typename type>
void siftDown(type* array, long size, long i, int d, bool isMin) {
	while (true) {
		long best = i;
		for (long child = d * i + 1; child <= d * i + d && child < size; child++)
			if (comesFirst(array[child], array[best], isMin))
				best = child;
		if (best == i)
			break;
		swapItems(array, i, best);
		i = best;
	}
}

// @section class
template <typename type>
class dHeap {
protected:
	type* array;
	long length;			// room for length items
	long numberOfElements;
	int d;					// children per node
	bool isMin;				// a min-heap, or a max-heap
public:
	dHeap(long newLength, int newD = 2, bool newIsMin = true) {
		if (newLength < 1 || newD < 2)
			throw std::invalid_argument("A heap needs room and at least two children per node.");
		length = newLength;
		d = newD;
		isMin = newIsMin;
		numberOfElements = 0;
		array = new type[length];
	}

	dHeap(const dHeap<type>&) = delete;	// owns its array: no shallow copies
	dHeap<type>& operator=(const dHeap<type>&) = delete;

	~dHeap() {
		delete[] array;
	}

	// @section heap-insert
	// the key goes at the end of the array, then rises past every parent it comes before
	void insert(type element) {
		if (numberOfElements == length)
			throw std::runtime_error("Heap is full.");
		array[numberOfElements] = element;
		siftUp(array, numberOfElements, d, isMin);
		numberOfElements++;
	}

	// @section heap-extract
	// the root comes first: the last item takes its place and sinks
	type extract() {
		if (numberOfElements == 0)
			throw std::runtime_error("Heap is empty.");
		type root = array[0];
		numberOfElements--;
		array[0] = array[numberOfElements];
		siftDown(array, numberOfElements, 0, d, isMin);
		return root;
	}

	// @section helpers
	bool isEmpty() {
		return numberOfElements == 0;
	}

	long size() {
		return numberOfElements;
	}

	type getRoot() {
		if (numberOfElements == 0)
			throw std::runtime_error("Heap is empty.");
		return array[0];
	}

	// the item at index i of the array
	type at(long i) {
		if (i < 0 || i >= numberOfElements)
			throw std::out_of_range("No item at that index.");
		return array[i];
	}

	void print() {
		for (long i = 0; i < numberOfElements; i++)
			cout << array[i] << " ";
		cout << endl;
	}
};
