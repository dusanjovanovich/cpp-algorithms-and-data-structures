#pragma once
#include <iostream>
using namespace std;

class stackArray {
protected:
	char* array;
	long size;
	long top;
public:
	stackArray() {
		array = nullptr;
		size = 0;
		top = -1;
	}

	stackArray(long newSize) {
		size = newSize;
		array = new char[size];
		top = -1;
	}

	~stackArray() {
		delete[] array;
	}

	bool isEmpty() {
		return top == -1;
	}

	long numberOfElements() {
		return top + 1;
	}

	void push(char element) {
		if (top == size - 1)
			return;
		else
			array[++top] = element;
	}

	char pop() {
		if (top == -1)
			throw std::exception();
		else {
			char result = array[top--];
			return result;
		}

	}

	char getTop() {
		if (top == -1)
			throw std::exception();
		else
			return array[top];
	}

	int priority(char operation) {
		if (operation == '^')
			return 3;
		if (operation == '*' || operation == '/')
			return 2;
		if (operation == '+' || operation == '-')
			return 1;
		return 0;	// '('
	}

	// Writes the postfix form into output, returns its length.
	// reversed: scanning a reversed expression for the prefix form, so equal priorities stay on the stack
	int convert(const char* equation, int length, char* output, bool reversed) {
		int i = 0, written = 0;
		while (i < length) {
			if (equation[i] >= 'a' && equation[i] <= 'z')
				output[written++] = equation[i];
			else {
				if (equation[i] == '(')
					push(equation[i]);
				else if (equation[i] == ')') {
					while (top != -1 && getTop() != '(')
						output[written++] = pop();
					if (top != -1)
						pop();
				}
				else if (priority(equation[i]) > 0) {
					int current = priority(equation[i]);
					while (top != -1 && getTop() != '(') {
						int onStack = priority(getTop());
						bool rightAssociative = equation[i] == '^';
						if (onStack > current || (onStack == current && rightAssociative == reversed))
							output[written++] = pop();
						else
							break;
					}
					push(equation[i]);
				}
			}
			i++;
		}
		while(!isEmpty())
			output[written++] = pop();
		return written;
	}

	void infixToPostfix(const char* equation, int length) {
		char* output = new char[length];
		int written = convert(equation, length, output, false);
		cout << endl;
		for (int i = 0; i < written; i++)
			cout << output[i] << " ";
		cout << endl;
		delete[] output;
	}

	void infixToPrefix(const char* reverse, int length) {

		char* equation = new char[length];
		int i = 0, j = length - 1;
		while (i < length) {
			equation[i] = reverse[j];
			if (equation[i] == '(')
				equation[i] = ')';
			else if (equation[i] == ')')
				equation[i] = '(';
			i++;
			j--;
		}

		char* output = new char[length];
		int written = convert(equation, length, output, true);
		cout << endl;
		for (i = written - 1; i >= 0; i--)	// the postfix form of the reversed expression, read backwards
			cout << output[i] << " ";
		cout << endl;

		delete[] output;
		delete[] equation;
	}
};