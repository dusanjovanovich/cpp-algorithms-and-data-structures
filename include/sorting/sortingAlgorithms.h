#pragma once
#include "arrays/arrayImplementation.h"
#include <algorithm>
#include <cstring>
#include <vector>

template <typename type>
/// <summary>
/// Bubble sort :: O(n^2)
/// </summary>
/// <param name="array">Array</param>
/// <param name="condition">Show sorted array</param>
void bubbleSort(Array<type>& array, bool condition) {
	unsigned long i, j;
	unsigned long dimension = array.getLength();
	type temp;

	for (i = 0; i + 1 < dimension; ++i)
		for (j = dimension - 1; j > i; --j)
			if (array[j] < array[j - 1]) {
				temp = array[j];
				array[j] = array[j - 1];
				array[j - 1] = temp;
			}

	if (condition)
		array.printArray();
}

/// <summary>
/// Selection sort :: O(n^2)
/// </summary>
/// <param name="array">Array</param>
/// <param name="condition">Show sorted array</param>
template <typename type>
void selectionSort(Array<type>& array, bool condition) {
	unsigned long i, j;
	unsigned long dimension = array.getLength();
	unsigned long least;
	type temp;

	for (i = 0; i + 1 < dimension; ++i){
		for (j = i + 1, least = i; j < dimension; ++j)
			if (array[j] < array[least])
				least = j;
		temp = array[least];
		array[least] = array[i];
		array[i] = temp;
		}

	if (condition)
		array.printArray();
}

/// <summary>
/// Insertion sort :: O(n^2)
/// </summary>
/// <param name="array">Array</param>
/// <param name="condition">Show sorted array</param>
template <typename type>
void insertionSort(Array<type>& array, bool condition) {
	unsigned long i, j;
	unsigned long dimension = array.getLength();
	type extracted;

	for (i = 1; i < dimension; i++) {
		extracted = array[i];
		for (j = i; j > 0 && extracted < array[j - 1]; --j)
			array[j] = array[j - 1];
		array[j] =  extracted;
	}

	if (condition)
		array.printArray();
}

/// <summary>
/// Merge sort :: O(nlogn)
/// </summary>
/// <param name="array">Array</param>
/// <param name="condition">Show sorted array</param>
template <typename type>
void mergeSortStep(Array<type>& array, type* temp, unsigned long low, unsigned long high) {
	if (high - low < 2)
		return;
	unsigned long middle = low + (high - low) / 2;
	mergeSortStep(array, temp, low, middle);
	mergeSortStep(array, temp, middle, high);

	unsigned long i = low, j = middle, k = low;
	while (i < middle && j < high)
		if (array[j] < array[i])
			temp[k++] = array[j++];
		else
			temp[k++] = array[i++];
	while (i < middle)
		temp[k++] = array[i++];
	while (j < high)
		temp[k++] = array[j++];
	for (k = low; k < high; k++)
		array[k] = temp[k];
}

template <typename type>
void mergeSort(Array<type>& array, bool condition) {
	unsigned long dimension = array.getLength();
	type* temp = new type[dimension];
	mergeSortStep(array, temp, 0, dimension);
	delete[] temp;

	if (condition)
		array.printArray();
}

/// <summary>
/// Quick sort :: O(nlogn)
/// </summary>
/// <param name="array">Array</param>
/// <param name="condition">Show sorted array</param>
template <typename type>
void quickSortStep(Array<type>& array, long low, long high) {
	while (low < high) {
		type pivot = array[low + (high - low) / 2];
		long i = low, j = high;
		while (i <= j) {
			while (array[i] < pivot)
				i++;
			while (pivot < array[j])
				j--;
			if (i <= j) {
				type temp = array[i];
				array[i] = array[j];
				array[j] = temp;
				i++;
				j--;
			}
		}
		// recursion on the smaller part keeps the stack depth at O(logn)
		if (j - low < high - i) {
			quickSortStep(array, low, j);
			low = i;
		}
		else {
			quickSortStep(array, i, high);
			high = j;
		}
	}
}

template <typename type>
void quickSort(Array<type>& array, bool condition) {
	quickSortStep(array, 0, (long)array.getLength() - 1);

	if (condition)
		array.printArray();
}

/// <summary>
/// Count sort :: O(n+range)
/// </summary>
/// <param name="array">Array</param>
/// <param name="condition">Show sorted array</param>
template <typename type>
void countSort(Array<type>& array, unsigned long range, bool condition) {
	unsigned long dimension = array.getLength();
	unsigned long* count = new unsigned long[range + 1];
	memset(count, 0, sizeof(unsigned long)*(range+1));
	type* output = new type[dimension];
	memset(output, 0, sizeof(type)*dimension);
	unsigned long i;

	for (i = 0; i < dimension; ++i)
		++count[array[i]];
	for (i = 1; i <= range; ++i)
		count[i] += count[i - 1];

	for (i = 0; i < dimension; ++i) {
		output[count[array[i]] - 1] = array[i];
		--count[array[i]];
	}

	for (i = 0; i < dimension; ++i)
		array[i] = output[i];
	delete[] count;
	delete[] output;

	if (condition)
		array.printArray();
}

/// <summary>
/// Bucket sort :: O(~n)
/// </summary>
/// <param name="array">Array</param>
/// <param name="condition">Show sorted array</param>
template <typename type>
void bucketSort(Array<type>& array, unsigned long length, bool condition) {
	unsigned long i, j, k;
	if (length == 0)
		return;
	type minValue = array[0];
	type maxValue = array[0];

	for (i = 1; i < length; i++) {
		if (array[i] > maxValue)
			maxValue = array[i];
		if (array[i] < minValue)
			minValue = array[i];
	}

	// one bucket per element, each covering an equal part of the value range
	unsigned long long range = (unsigned long long)(maxValue - minValue) + 1;
	std::vector<type>* bucket = new std::vector<type>[length];
	for (i = 0; i < length; i++)
		bucket[(unsigned long long)(array[i] - minValue) * length / range].push_back(array[i]);
	k = 0;
	for (i = 0; i < length; i++){
		std::sort(bucket[i].begin(), bucket[i].end());
		unsigned long bucketSize = bucket[i].size();
		for (j = 0; j < bucketSize; j++){
			array[k] = bucket[i][j];
			k++;
		}
	}
	delete[] bucket;

	if (condition)
		array.printArray();
}

/// <summary>
/// Radix sort :: O(d(n+10))
/// </summary>
/// <param name="array">Array</param>
/// <param name="condition">Show sorted array</param>

inline int getMax(int array[], int length){
	int max = array[0];
	for (int i = 1; i < length; i++)
		if (array[i] > max)
			max = array[i];
	return max;
}

inline void countSort(int array[], int n, int exp){
	int* output = new int[n];
	int i, count[10] = { 0 };

	for (i = 0; i < n; i++)
		count[(array[i] / exp) % 10]++;
	for (i = 1; i < 10; i++)
		count[i] += count[i - 1];

	for (i = n - 1; i >= 0; i--){
		output[count[(array[i] / exp) % 10] - 1] = array[i];
		count[(array[i] / exp) % 10]--;
	}

	for (i = 0; i < n; i++)
		array[i] = output[i];
	delete[] output;
}

template <typename type>
void radixSort(Array<type>& array, unsigned long length, bool condition) {
	int* data = new int[length];
	for (unsigned int i = 0; i < length; i++)
		data[i] = array[i];

	int m = getMax(data, length);

	for (long long exp = 1; m / exp > 0; exp *= 10)
		countSort(data, length, (int)exp);

	for (unsigned int i = 0; i < length; i++)
		array[i] = data[i];
	delete[] data;

	if (condition)
		array.printArray();
}