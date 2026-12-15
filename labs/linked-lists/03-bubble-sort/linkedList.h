#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

class Node {
public:
	double data;
	bool swapped;
	Node* next;
public:
	Node() {
		next = nullptr;
	}

	Node(double newData) {
		data = newData;
		next = nullptr;
		swapped = false;
	}

	Node(double newData, Node* successor) {
		data = newData;
		next = successor;
		swapped = false;
	}

	~Node() {
		next = nullptr;
	}

	double returnInfo() {
		return data;
	}

	void changeNode(double newData) {
		data = newData;
	}

	Node* getNext() {
		return next;
	}

	void show() {
		cout << data << " | ";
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

	void addToHead(double data) {
		head = new Node(data, head);
		if (tail == nullptr)
			tail = head;
	}

	void addToTail(double data) {
		if (tail == nullptr)
			head = tail = new Node(data, nullptr);
		else {
			tail->next = new Node(data, nullptr);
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

	void bubbleSort() {
		if (isEmpty())
			return;
		bool swapped = true;

		while (swapped) {
			swapped = false;
			Node* predecessor = nullptr;
			Node* tmp = head;
			Node* successor = head->next;

			while (successor != nullptr) {
				if (tmp->returnInfo() > successor->returnInfo()) {
					swapNodes(predecessor, tmp, successor);	// successor now stands before tmp
					predecessor = successor;
					swapped = true;
				}
				else {
					predecessor = tmp;
					tmp = successor;
				}
				successor = tmp->next;
			}

			showAll();	// debug after bubble-pass
			cout << "head: " << head->data << "  " << "tail: " << tail->data << endl;
		}
	}

	void swapNodes(Node* predecessor, Node* current, Node* successor) {
		Node tmp = *successor;

		if (predecessor != nullptr)
			predecessor->next = successor;
		else
			head = successor;

		if(successor->next != nullptr)
			successor->next = current;
		else {
			successor->next = current;
			tail = current;
		}

		current->next = tmp.next;
	}
};