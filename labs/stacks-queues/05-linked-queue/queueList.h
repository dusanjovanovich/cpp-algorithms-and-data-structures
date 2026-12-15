#pragma once
#include <iostream>
#include "linkedList.h"
using namespace std;

class queueList {
protected:
	LList<double> array;
	Node<double>* head;
	Node<double>* tail;
public:
	queueList() {
		head = tail = nullptr;
	}

	virtual ~queueList() {
	}

	virtual bool isEmpty() {
		return head == nullptr;
	}

	virtual double getHead() {
		if (head == nullptr)
			throw std::exception();
		else
			return head->info;
	}

	virtual double getTail() {
		if (tail == nullptr)
			throw std::exception();
		else
			return tail->info;
	}

	// O(1): adds at the list's tail
	virtual void enqueue(double element) {
		array.addToTail(element);
		tail = array.getTail();
		head = array.getHead();		// the same node when the queue was empty
	}

	// O(1): removes the list's head
	virtual double dequeue() {
		if (head == nullptr)
			throw std::exception();

		double tmp = array.deleteFromHead();
		head = array.getHead();
		if (head == nullptr)
			tail = nullptr;

		return tmp;
	}
};