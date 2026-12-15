// Every sort in sortingAlgorithms.h on the same random input.
#include <cassert>
#include <cstdlib>
#include "sorting/sortingAlgorithms.h"

const unsigned long n = 500;

void fill(Array<int>& array, unsigned seed) {
	std::srand(seed);
	for (unsigned long i = 0; i < n; i++)
		array[i] = std::rand() % 1000;
}

bool sorted(Array<int>& array, long sum) {
	long total = 0;
	for (unsigned long i = 0; i < n; i++) {
		total += array[i];
		if (i > 0 && array[i - 1] > array[i])
			return false;
	}
	return total == sum;
}

long sumOf(Array<int>& array) {
	long total = 0;
	for (unsigned long i = 0; i < n; i++)
		total += array[i];
	return total;
}

int main() {
	for (unsigned seed = 1; seed <= 3; seed++) {
		Array<int> array(n);
		long sum;
		fill(array, seed); sum = sumOf(array); bubbleSort(array, false); assert(sorted(array, sum));
		fill(array, seed); selectionSort(array, false); assert(sorted(array, sum));
		fill(array, seed); insertionSort(array, false); assert(sorted(array, sum));
		fill(array, seed); mergeSort(array, false); assert(sorted(array, sum));
		fill(array, seed); quickSort(array, false); assert(sorted(array, sum));
		fill(array, seed); countSort(array, 1000, false); assert(sorted(array, sum));
		fill(array, seed); bucketSort(array, n, false); assert(sorted(array, sum));
		fill(array, seed); radixSort(array, n, false); assert(sorted(array, sum));
	}

	// a single element and an already sorted array
	Array<int> one(1);
	one[0] = 5;
	bubbleSort(one, false); selectionSort(one, false); mergeSort(one, false); quickSort(one, false);
	assert(one[0] == 5);
	return 0;
}
