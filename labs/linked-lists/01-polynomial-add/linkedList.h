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

	void addToHead(int exp, double coef){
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

	void addPolynomials(linkedList* poly) {
		linkedList* list = new linkedList();
		Node* tmp = head;
		while (tmp != nullptr) {
			int exponent = tmp->returnExponent();
			Node* probe = poly->head;
			while (probe != nullptr && probe->returnExponent() != exponent)
				probe = probe->next;
			if (probe != nullptr)
				list->addToHead(tmp->exponent, tmp->returnCoefficient() + probe->returnCoefficient());
			else
				list->addToHead(tmp->exponent, tmp->returnCoefficient());
			tmp = tmp->next;
		}
		// members of the second polynomial with no pair in the first one
		Node* probe = poly->head;
		while (probe != nullptr) {
			tmp = head;
			while (tmp != nullptr && tmp->returnExponent() != probe->returnExponent())
				tmp = tmp->next;
			if (tmp == nullptr)
				list->addToHead(probe->exponent, probe->returnCoefficient());
			probe = probe->next;
		}
		list->showAll();
		delete list;
	}
};