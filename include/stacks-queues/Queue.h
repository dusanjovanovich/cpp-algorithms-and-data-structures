#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename type>
class Queue {
protected:
	type* array;
	long size;
	long head;
	long tail;
	long numOfElements;
public:
	Queue(long newSize) {
		size = newSize;
		array = new type[size];
		head = tail = -1;
		numOfElements = 0;
	}
	~Queue() {
		delete[] array;
	}

	bool isEmpty() {
		return numOfElements == 0;
	}

	long numberOfElements() {
		return numOfElements;
	}

	type getHead() {
		if (numOfElements == 0)
			throw std::runtime_error("Queue is empty.");
		return array[head];
	}

	void enqueue(type element) {
		if (numOfElements == size)
			throw std::runtime_error("Queue is full.");
		if (++tail == size)	// increase tail by mod N
			tail = 0;
		array[tail] = element;
		if (numOfElements == 0)	// add to empty queue edge case
			head = tail;
		numOfElements++;
	}

	type dequeue() {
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
};