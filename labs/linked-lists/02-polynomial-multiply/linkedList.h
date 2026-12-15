#pragma once
#include <iostream>
#include <cmath>
#include <stdexcept>
using namespace std;

class Node {
public:
	int exponent;
	double coefficient;
	Node* next;
public:
	Node() {
		next = nullptr;
	}

	Node(int exp, double coef) {
		exponent = exp;
		coefficient = coef;
		next = nullptr;
	}

	Node(int exp, double coef, Node* successor) {
		exponent = exp;
		coefficient = coef;
		next = successor;
	}

	~Node() {
		next = nullptr;
	}

	double returnCoefficient() {
		return coefficient;
	}

	int returnExponent() {
		return exponent;
	}

	void changeNode(int exp, double coef) {
		exponent = exp;
		coefficient = coef;
	}

	void enlargeNode(int exp, double coef) {
		if (exponent == exp)
			coefficient += coef;
	}

	Node* getNext() {
		return next;
	}

	void show() {
		if (coefficient == 0)
			return;
		if (coefficient > 0)
			cout << " + " << coefficient << "x^" << exponent << " ";
		else
			cout << " - " << fabs(coefficient) << "x^" << exponent << " ";
	}
};

class linkedList {
protected:
	Node* head;
	Node* tail;
public:
	linkedList() {
		head = tail = nullptr;
	}

	~linkedList() {
		while (!isEmpty())
			deleteFromHead();
	}

	bool isEmpty() {
		return head == nullptr;
	}

	Node deleteFromHead() {
		if (isEmpty())
			throw std::runtime_error("Empty");
		Node element = *head;
		Node* tmp = head;
		if (head == tail)
			head = tail = nullptr;
		else
			head = head->getNext();
		delete tmp;
		return element;
	}

	void addToHead(int exp, double coef) {
		if (coef == 0)	// non-zero polynomial members
			return;
		head = new Node(exp, coef, head);
		if (tail == nullptr)
			tail = head;
	}

	void addToTail(int exp, double coef) {
		if (coef == 0)	// non-zero polynomial members
			return;
		if (tail == nullptr)
			head = tail = new Node(exp, coef, nullptr);
		else {
			tail->next = new Node(exp, coef, nullptr);
			tail = tail->next;
		}
	}

	void showAll() {
		Node* tmp = head;
		while (tmp != nullptr) {
			tmp->show();
			tmp = tmp->next;
		}
		cout << endl;
	}

	void multiplyPolynomials(linkedList* poly) {
		linkedList* list = new linkedList();
		Node* tmp = head;
		while (tmp != nullptr) {
			
			Node* probe = poly->head;
			while (probe != nullptr) {
				double multiplication = probe->coefficient * tmp->coefficient;
				int exponential = probe->exponent + tmp->exponent;

				Node* check = list->head;
				while (check != nullptr && check->exponent != exponential)
					check = check->next;

				if (check == nullptr)
					list->addToHead(exponential, multiplication);
				else
					check->enlargeNode(exponential, multiplication);

				probe = probe->next;
			}

			tmp = tmp->next;
		}
		list->showAll();
		delete list;
	}
};