#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename type>
class Deque {
protected:
	type* array;
	long size;
	long head;
	long tail;
	long numOfElements;
public:
	Deque(long newSize) {
		size = newSize;
		array = new type[size];
		head = tail = -1;
		numOfElements = 0;
	}
	~Deque() {
		delete[] array;
	}

	void enqueueHead(type element) {
		if (numOfElements == size)
			throw std::runtime_error("Queue is full.");
		if (numOfElements == 0)
			head = tail = 0;
		else if (head-- == 0) // decrease head by mod N
			head = size - 1;
		array[head] = element;
		++numOfElements;
	}

	type dequeueHead() {
		if (numOfElements == 0)
			throw std::runtime_error("Queue is empty.");
		type tmp = array[head];
		if (++head == size)	// increase head by mod N
			head = 0;
		numOfElements--;
		if (numOfElements == 0)	// remove from one-element queue edge case
			head = tail = -1;
		return tmp;
	}

	void enqueueTail(type element) {
		if (numOfElements == size)
			throw std::runtime_error("Queue is full.");
		if (++tail == size)	// increase tail by mod N
			tail = 0;
		array[tail] = element;
		if (numOfElements == 0)	// add to empty queue edge case
			head = tail;
		numOfElements++;
	}

	type dequeueTail() {
		if (numOfElements == 0)
			throw std::runtime_error("Queue is empty.");
		type tmp = array[tail];
		if (tail-- == 0) // decrease tail by mod N
			tail = size - 1;
		--numOfElements;
		if (numOfElements == 0)	// remove from one-element queue edge case
			head = tail = -1;
		return tmp;
	}
};
