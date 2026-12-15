#pragma once
#include <iostream>
#include <iomanip>
#include "Queues.h"
using namespace std;

template <typename type>
class staticTree {
protected:
	type* array;
	bool* used;		// used[i]: array[i] holds an element, so any value (0 too) can be stored
	long length;
	long numberOfElements;

	bool exists(long index) {
		return index >= 0 && index < length && used[index];
	}
public:
	staticTree() {
		array = nullptr;
		used = nullptr;
		length = 0;
		numberOfElements = 0;
	}

	staticTree(long newLength) {
		length = newLength;
		array = new type[length];
		used = new bool[length];
		for (long i = 0; i < length; i++)
			used[i] = false;
		numberOfElements = 0;
	}

	staticTree(const staticTree<type>&) = delete;	// owns its arrays: no shallow copies
	staticTree<type>& operator=(const staticTree<type>&) = delete;

	~staticTree() {
		delete[] array;
		delete[] used;
	}

	bool isEmpty() {
		return numberOfElements == 0;
	}

	long getRight(long index) {
		return 2 * index + 2;
	}

	long getLeft(long index) {
		return 2 * index + 1;
	}

	long returnNumberOfElements() {
		return numberOfElements;
	}

	void insert(type element) {
		if (numberOfElements == length)
			return;
		long tmp = 0;
		while (exists(tmp)) {
			if (array[tmp] <= element)
				tmp = getRight(tmp);
			else
				tmp = getLeft(tmp);
		}

		if (tmp >= length)	// the place for it is outside the array
			return;
		array[tmp] = element;
		used[tmp] = true;
		numberOfElements++;
	}

	// index of the element, -1 if it isn't in the tree
	long search(type element) {
		long tmp = 0;
		while (exists(tmp)) {
			if (array[tmp] == element)
				return tmp;
			if (array[tmp] <= element)
				tmp = getRight(tmp);
			else
				tmp = getLeft(tmp);
		}
		return -1;
	}

	void preOrder(long index, int indent = 0) {
		if (exists(index)) {
			if (indent) {
				std::cout << std::setw(indent) << ' ';
			}
			cout << array[index] << endl;
			preOrder(getLeft(index), indent + 4);
			preOrder(getRight(index), indent + 4);
		}
	}

	void inOrder(long index, int indent = 0) {
		if (exists(index)) {
			inOrder(getLeft(index), indent + 4);
			if (indent) {
				std::cout << std::setw(indent) << ' ';
			}
			cout << array[index] << endl;
			inOrder(getRight(index), indent + 4);
		}
	}

	void postOrder(long index, int indent = 0) {
		if (exists(index)) {
			postOrder(getLeft(index), indent + 4);
			postOrder(getRight(index), indent + 4);
			if (indent) {
				std::cout << std::setw(indent) << ' ';
			}
			cout << array[index] << endl;
		}
	}

	void breadthFirst() {
		long i = 0;
		Queue<long> queue(length);

		if (exists(i)) {
			queue.enqueue(i);
			while (!queue.isEmpty()) {
				i = queue.dequeue();
				cout << array[i] << endl;
				if (exists(getLeft(i)))
					queue.enqueue(getLeft(i));
				if (exists(getRight(i)))
					queue.enqueue(getRight(i));
			}
		}
	}

	void deleteByCopying(type element) {
		long tmp = 0;

		while (exists(tmp) && array[tmp] != element) {
			if (array[tmp] <= element)
				tmp = getRight(tmp);
			else
				tmp = getLeft(tmp);
		}

		if (!exists(tmp))
			return;

		if (!exists(getRight(tmp)))
			addLinks(tmp, getLeft(tmp));
		else if (!exists(getLeft(tmp)))
			addLinks(tmp, getRight(tmp));
		else {
			long finder = getLeft(tmp);
			while (exists(getRight(finder)))
				finder = getRight(finder);
			array[tmp] = array[finder];
			addLinks(finder, getLeft(finder));
		}
		numberOfElements--;
	}

	// Moves the subtree at index up to link (link's own element is dropped).
	// The subtree is read out first, because the old and new places can overlap.
	void addLinks(long link, long index) {
		used[link] = false;
		if (!exists(index))
			return;

		long* from = new long[length];
		long* to = new long[length];
		long count = 0;
		from[count] = index;
		to[count++] = link;
		for (long i = 0; i < count; i++) {
			if (exists(getLeft(from[i]))) {
				from[count] = getLeft(from[i]);
				to[count++] = getLeft(to[i]);
			}
			if (exists(getRight(from[i]))) {
				from[count] = getRight(from[i]);
				to[count++] = getRight(to[i]);
			}
		}

		type* values = new type[count];
		for (long i = 0; i < count; i++) {
			values[i] = array[from[i]];
			used[from[i]] = false;
		}
		for (long i = 0; i < count; i++) {
			array[to[i]] = values[i];
			used[to[i]] = true;
		}

		delete[] values;
		delete[] from;
		delete[] to;
	}

	// Puts the mirror image of the subtree at first in place of second, and the other way round
	void swapChildren(long first, long second) {
		if (!exists(first) && !exists(second))
			return;
		if (first >= length || second >= length)	// the mirror image would leave the array
			return;

		type tmp = array[second];
		bool tmpUsed = used[second];
		array[second] = array[first];
		used[second] = used[first];
		array[first] = tmp;
		used[first] = tmpUsed;

		swapChildren(getLeft(first), getRight(second));
		swapChildren(getRight(first), getLeft(second));
	}

	long findDepth(long node) {
		long tmp = 0;
		long depth = 0;
		while (tmp != node && exists(tmp)) {
			depth++;
			if (array[tmp] <= array[node])
				tmp = getRight(tmp);
			else
				tmp = getLeft(tmp);
		}
		return depth;
	}

	void mostNodesLevel() {
		long maxNodes = 0;
		long maxLevel = 0;
		long level = 0;
		Queue<long> queue(numberOfElements);

		if (exists(0))
			queue.enqueue(0);
		while (!queue.isEmpty()) {
			long nodesOnLevel = queue.numberOfElements();	// the queue holds exactly one level here
			if (maxNodes < nodesOnLevel) {
				maxNodes = nodesOnLevel;
				maxLevel = level;
			}

			for (long i = 0; i < nodesOnLevel; i++) {
				long node = queue.dequeue();
				if (exists(getLeft(node)))
					queue.enqueue(getLeft(node));
				if (exists(getRight(node)))
					queue.enqueue(getRight(node));
			}
			level++;
		}

		cout << endl << "Level: " << maxLevel << " with " << maxNodes << " nodes" << endl;
	}
};