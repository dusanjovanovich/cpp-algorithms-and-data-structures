#pragma once
#include <iostream>
using namespace std;

class stackArray {
protected:
	double* array;
	int* stacks;
	long size;
	long topFirst;
	long topSecond;
public:
	stackArray() {
		array = nullptr;
		stacks = nullptr;
		size = 0;
		topFirst = topSecond = -1;
	}

	stackArray(long newSize) {
		size = newSize;
		array = new double[size];
		topFirst = topSecond = -1;

		stacks = new int[size];
		for (int i = 0; i < size; i++)
			stacks[i] = 0;		// 0 means free space, each stack can take it 1: first 2: second
	}

	~stackArray() {
		delete[] array;
		delete[] stacks;
	}

	bool isEmptyFirst() {
		return topFirst == -1;
	}

	bool isEmptySecond() {
		return topSecond == -1;
	}

	long numberOfElements() {
		if (topFirst > topSecond)
			return topFirst + 1;
		else
			return topSecond + 1;
	}

	void pushFirst(double element) {
		long position = topFirst;
		while (++position < size && stacks[position] != 0);
		if (position >= size)	// no free space above this stack's top
			return;

		topFirst = position;
		array[topFirst] = element;
		stacks[topFirst] = 1;
	}

	void pushSecond(double element) {
		long position = topSecond;
		while (++position < size && stacks[position] != 0);
		if (position >= size)	// no free space above this stack's top
			return;

		topSecond = position;
		array[topSecond] = element;
		stacks[topSecond] = 2;
	}

	double popFirst() {
		if (topFirst == -1)
			throw std::exception();

		double tmp = array[topFirst];
		stacks[topFirst] = 0;
		while (--topFirst >= 0 && stacks[topFirst] != 1);
		return tmp;
	}

	double popSecond() {
		if (topSecond == -1)
			throw std::exception();

		double tmp = array[topSecond];
		stacks[topSecond] = 0;
		while (--topSecond >= 0 && stacks[topSecond] != 2);
		return tmp;
	}

	double getTopFirst() {
		if (topFirst == -1)
			throw std::exception();
		else
			return array[topFirst];
	}

	double getTopSecond() {
		if (topSecond == -1)
			throw std::exception();
		else
			return array[topSecond];
	}
};