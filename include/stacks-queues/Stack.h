#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename type>
class Stack {
protected:
	type* array;
	long size;
	long top;
public:
	Stack(long newSize) {
		size = newSize;
		array = new type[size];
		top = -1;
	}
	~Stack() {
		delete[] array;
	}

	bool isEmpty() {
		return top == -1;
	}

	long numberOfElements() {
		return top + 1;
	}

	void push(type element) {
		if (top == size - 1)
			throw std::runtime_error("Stack is full.");
		array[++top] = element;
	}

	type pop() {
		if (top == -1)
			throw std::runtime_error("Stack is empty.");
		type tmp = array[top--];
		return tmp;
	}

	type getTop(){
		if (top == -1)
			throw std::runtime_error("Stack is empty.");
		return array[top];
	}
};