#pragma once

#include <iostream>
#include <stdexcept>
using namespace std;

template <typename type>
class DLList;

template <typename type>
class Node {
	friend class DLList<type>;
protected:
	type info;
	Node<type>* next;
	Node<type>* prev;
public:
	Node() {
		prev = nullptr;
		next = nullptr;
	}
	Node(type element) {
		info = element;
		prev = nullptr;
		next = nullptr;
	}
	Node(type element, Node<type>* newPrev, Node<type>* newNext) {
		info = element;
		prev = newPrev;
		next = newNext;
	}
	~Node() {
	}

	type nodeValue() {
		return info;
	}

	bool isEqual(type element) {
		return info == element;
	}
};

template <typename type>
class DLList {
protected:
	Node<type>* head;
	Node<type>* tail;
public:
	DLList() {
		head = tail = nullptr;
	}
	~DLList() {
		while (head != nullptr) {
			Node<type>* tmp = head;
			head = head->next;
			delete tmp;
		}
	}

	bool isEmpty() {
		return head == nullptr;
	}

	Node<type>* returnHead() {
		return head;
	}

	void addToHead(type element) {
		if (!isEmpty()) {
			head = new Node<type>(element, nullptr, head);
			head->next->prev = head;
		}
		else
			head = tail = new Node<type>(element);
	}

	void addToTail(type element) {
		if (!isEmpty()) {
			tail = new Node<type>(element, tail, nullptr);
			tail->prev->next = tail;
		}
		else
			head = tail = new Node<type>(element);
	}

	void deleteElement(type element) {
		if (isEmpty())
			throw std::runtime_error("Empty list.");
		if (head == tail && head->isEqual(element)) {
			Node<type>* tmp = head;
			delete tmp;
			head = tail = nullptr;
		}
		else if (head->info == element) {
			Node<type>* tmp = head;
			head = head->next;
			head->prev = nullptr;
			delete tmp;
		}
		else {
			Node<type>* tmp = head;
			while (tmp != nullptr && !tmp->isEqual(element))
				tmp = tmp->next;
			if (tmp != nullptr) {
				tmp->prev->next = tmp->next;
				if (tmp->next == nullptr)
					tail = tmp->prev;
				else
					tmp->next->prev = tmp->prev;
				delete tmp;
			}
		}
	}
};