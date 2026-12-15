#pragma once
#include <iostream>
#include "linkedList.h"
using namespace std;

class dequeueList {
protected:
	LList<double> array;
	Node<double>* head;
	Node<double>* tail;
public:
	dequeueList() {
		head = tail = nullptr;
	}

	~dequeueList() {
	}

	bool isEmpty() {
		return head == nullptr;
	}

	double getHead() {
		if (head == nullptr)
			throw std::exception();
		else
			return head->info;
	}

	double getTail() {
		if (tail == nullptr)
			throw std::exception();
		else
			return tail->info;
	}

	void enqueue(double element) {
		array.addToTail(element);
		tail = array.getTail();
		head = array.getHead();		// the same node when the deque was empty
	}

	void enqueueHead(double element) {
		array.addToHead(element);
		head = array.getHead();
		tail = array.getTail();
	}

	double dequeue() {
		if (head == nullptr)
			throw std::exception();

		double tmp = array.deleteFromHead();
		head = array.getHead();
		tail = array.getTail();

		return tmp;
	}

	double dequeueTail() {
		if (tail == nullptr)
			throw std::exception();

		double tmp = array.deleteFromTail();	// O(n): walks to the tail's predecessor
		tail = array.getTail();
		head = array.getHead();

		return tmp;
	}
};