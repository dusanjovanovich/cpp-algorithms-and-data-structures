#pragma once

#include "linkedList.h"

#pragma once
#include <iostream>
using namespace std;

// The top of the stack is the head of the list, so push and pop are O(1).
class stackList {
protected:
	LList<double> array;
	Node<double>* top;
	long count;
public:
	stackList() {
		top = nullptr;
		count = 0;
	}

	~stackList() {
	}

	bool isEmpty() {
		return top == nullptr;
	}

	long numberOfElements() {
		return count;
	}

	void push(double element) {
		array.addToHead(element);
		top = array.getHead();
		count++;
	}

	double pop() {
		if (top == nullptr)
			throw std::exception();
		double popped = array.deleteFromHead();
		top = array.getHead();
		count--;
		return popped;
	}

	double getTop() {
		if (top == nullptr)
			throw std::exception();
		else
			return top->nodeValue();
	}
};