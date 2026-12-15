#pragma once

#include <iostream>
#include <cstdlib>
using namespace std;

template <typename type>
class skipList;

template <typename type>
class Node {
	friend class skipList<type>;
protected:
	type info;
	int level;
	Node<type>** link;
public:
	Node() {
		level = 0;
		link = nullptr;
	}
	Node(type element, int newLevel) {
		info = element;
		level = newLevel;
		link = new Node<type>*[level];
		int i = 0;
		while (i < level) {
			link[i] = nullptr;
			i++;
		}
	}
	~Node() {
		delete[] link;
	}

	type nodeValue() {
		return info;
	}

	bool isEqual(type element) {
		return info == element;
	}
};

template <typename type>
class skipList {
protected:
	int maxLevel;
	Node<type>* root;		// header node with maxLevel links, holds no element
	long noElements;
public:
	skipList(int newLevel) {
		maxLevel = newLevel;
		root = new Node<type>(type(), maxLevel);
		noElements = 0;
	}

	~skipList() {
		while (root != nullptr) {
			Node<type>* tmp = root;
			root = root->link[0];
			delete tmp;
		}
	}

	// Inserts the element in sorted order, before any equal ones, with a random level (1 more
	// with probability 1/2). The search from the top keeps the last node before the element
	// on every level, and the new node is spliced in after each of them up to its own level:
	// O(log n) expected.
	void insert(type element) {
		int level = 1;
		while (level < maxLevel && rand() % 2 == 0)
			level++;

		Node<type>** update = new Node<type>*[maxLevel];	// the predecessor on each level
		Node<type>* prev = root;
		for (int i = maxLevel - 1; i >= 0; i--) {
			while (prev->link[i] != nullptr && prev->link[i]->info < element)
				prev = prev->link[i];
			update[i] = prev;
		}

		Node<type>* node = new Node<type>(element, level);
		for (int i = 0; i < level; i++) {
			node->link[i] = update[i]->link[i];
			update[i]->link[i] = node;
		}
		delete[] update;
		noElements++;
	}

	long numberOfElements() {
		return noElements;
	}

	// Writes the elements on the given level into values[], in list order, and returns how
	// many there are. Level 0 holds every element.
	long valuesOnLevel(int level, type values[]) {
		long count = 0;
		if (level < 0 || level >= maxLevel)
			return 0;
		for (Node<type>* node = root->link[level]; node != nullptr; node = node->link[level])
			values[count++] = node->info;
		return count;
	}

	bool isInList(type element) {
		Node<type>* curr = root;
		int level;
		for (level = maxLevel - 1; level >= 0; level--) {
			while (curr->link[level] != nullptr && curr->link[level]->info < element)
				curr = curr->link[level];
		}
		curr = curr->link[0];
		return curr != nullptr && curr->info == element;
	}

	bool isEmpty() {
		return root->link[0] == nullptr;
	}
};