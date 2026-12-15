// @section includes
// STARTER: a copy of the library header with some parts left for you to write.
// Each "TODO <section>" says what to write; the library header in include/ is a
// solution. Build and run the check with: make check-starter-trees
#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

// @section node
// A B-tree of order m: a node has at most m children and m - 1 keys, kept
// in order; children[i] holds the keys between keys[i - 1] and keys[i].
// Every node but the root keeps at least ceil(m / 2) - 1 keys, and every
// leaf is on the same level.
template <typename type>
class bTreeNode {
public:
	type* keys;					// room for m keys: one too many, until the node splits
	bTreeNode<type>** children;	// room for m + 1 children
	int numberOfKeys;
	bool leaf;
public:
	bTreeNode(int m, bool isLeaf) {
		keys = new type[m];
		children = new bTreeNode<type>*[m + 1];
		for (int i = 0; i <= m; i++)
			children[i] = nullptr;
		numberOfKeys = 0;
		leaf = isLeaf;
	}

	bTreeNode(const bTreeNode<type>&) = delete;
	bTreeNode<type>& operator=(const bTreeNode<type>&) = delete;

	~bTreeNode() {		// the tree frees the children
		delete[] keys;
		delete[] children;
	}

	// the index of the first key not smaller than key (numberOfKeys if there is none)
	int findIndex(type key) {
		int i = 0;
		while (i < numberOfKeys && keys[i] < key)
			i++;
		return i;
	}

	// key goes in at index i, with child (if any) to its right
	void insertAt(int i, type key, bTreeNode<type>* child) {
		for (int j = numberOfKeys; j > i; j--) {
			keys[j] = keys[j - 1];
			children[j + 1] = children[j];
		}
		keys[i] = key;
		children[i + 1] = child;
		numberOfKeys++;
	}

	// the key at index i goes out, with the child to its right
	void removeAt(int i) {
		for (int j = i; j < numberOfKeys - 1; j++) {
			keys[j] = keys[j + 1];
			children[j + 1] = children[j + 2];
		}
		children[numberOfKeys] = nullptr;
		numberOfKeys--;
	}
};

// @section class
template <typename type>
class bTree {
protected:
	bTreeNode<type>* root;
	int m;					// the order: the most children a node has
	long numberOfElements;

	// the fewest keys a node other than the root keeps
	int minKeys() {
		return (m + 1) / 2 - 1;
	}

	void deleteTree(bTreeNode<type>* node) {
		if (node == nullptr)
			return;
		if (!node->leaf)
			for (int i = 0; i <= node->numberOfKeys; i++)
				deleteTree(node->children[i]);
		delete node;
	}
public:
	bTree(int order = 3) {
		if (order < 3)
			throw std::invalid_argument("A B-tree has an order of at least 3.");
		m = order;
		root = nullptr;
		numberOfElements = 0;
	}

	bTree(const bTree<type>&) = delete;	// owns its nodes: no shallow copies
	bTree<type>& operator=(const bTree<type>&) = delete;

	~bTree() {
		deleteTree(root);
	}

	// @section btree-search
	// in each node, the first key not smaller than key is key itself,
	// or key can only be under the child just before it
	bTreeNode<type>* search(type key) {
		bTreeNode<type>* node = root;
		while (node != nullptr) {
			int i = node->findIndex(key);
			if (i < node->numberOfKeys && node->keys[i] == key)
				return node;
			if (node->leaf)
				return nullptr;
			node = node->children[i];
		}
		return nullptr;
	}

	bool isInTree(type key) {
		return search(key) != nullptr;
	}

	// @section split
	// a node with m keys keeps the ones before the middle key, keys[m / 2]
	// (the left half keeps the extra key for an even m), moves the ones
	// after it into a new right node, and hands the middle key up
	bTreeNode<type>* split(bTreeNode<type>* node, type& middle) {
		int mid = node->numberOfKeys / 2;
		bTreeNode<type>* right = new bTreeNode<type>(m, node->leaf);
		for (int j = mid + 1; j < node->numberOfKeys; j++)
			right->keys[right->numberOfKeys++] = node->keys[j];
		if (!node->leaf)
			for (int j = mid + 1; j <= node->numberOfKeys; j++) {
				right->children[j - mid - 1] = node->children[j];
				node->children[j] = nullptr;
			}
		middle = node->keys[mid];
		node->numberOfKeys = mid;
		return right;
	}

	// @section btree-insert
	// puts key in its leaf under node; on the way back up, a node that now
	// has m keys splits: the new right node is returned, its middle key in up
	bTreeNode<type>* insertInto(bTreeNode<type>* node, type key, type& up) {
		int i = node->findIndex(key);
		if (node->leaf)
			node->insertAt(i, key, nullptr);
		else {
			type middle;
			bTreeNode<type>* right = insertInto(node->children[i], key, middle);
			if (right != nullptr)
				node->insertAt(i, middle, right);
		}
		if (node->numberOfKeys < m)
			return nullptr;
		return split(node, up);
	}

	// a key already in the tree is not added again
	bool insert(type key) {
		if (isInTree(key))
			return false;
		if (root == nullptr) {
			root = new bTreeNode<type>(m, true);
			root->insertAt(0, key, nullptr);
		}
		else {
			type up;
			bTreeNode<type>* right = insertInto(root, key, up);
			if (right != nullptr) {		// the root split: a new root above both halves
				bTreeNode<type>* top = new bTreeNode<type>(m, false);
				top->children[0] = root;
				top->insertAt(0, up, right);
				root = top;
			}
		}
		numberOfElements++;
		return true;
	}

	// @section rebalance
	// the child at i takes the separator above it, and the left sibling's
	// last key takes the separator's place (with its last child, if any)
	void borrowFromLeft(bTreeNode<type>* node, int i) {
		// TODO rebalance: children[i] takes the separator keys[i - 1] as its first key, and the
		// left sibling's last key (with its last child) moves up into the separator's place.
		// Hint: shift the child's keys (and children, if it isn't a leaf) one place right first.
		(void)node;
		(void)i;
	}

	// the same from the right sibling: its first key and its first child
	void borrowFromRight(bTreeNode<type>* node, int i) {
		// TODO rebalance: children[i] takes the separator keys[i] as its last key, and the
		// right sibling's first key (with its first child) moves up into the separator's place.
		// Hint: shift the right sibling's keys and children one place left afterwards.
		(void)node;
		(void)i;
	}

	// the child at i + 1 joins the child at i, with the separator between them
	void merge(bTreeNode<type>* node, int i) {
		// TODO rebalance: children[i + 1] joins children[i], with the separator keys[i] between
		// them; the separator and the right child leave node.
		// Hint: node->removeAt(i) drops the separator and the right child's pointer; delete it.
		(void)node;
		(void)i;
	}

	// a child left with too few keys borrows from its left sibling, else
	// from its right one, else merges with the left one, else the right one
	void fixChild(bTreeNode<type>* node, int i) {
		// TODO rebalance: a child left with fewer than minKeys() keys borrows from its left
		// sibling if that one has a key to spare, else from its right one, else merges with
		// the left one, else with the right one.
		// Hint: the left sibling is children[i - 1] when i > 0, the right one children[i + 1]
		// when i < numberOfKeys.
		(void)node;
		(void)i;
	}

	// @section btree-delete
	// a key in a leaf just goes; an inner key is replaced by its predecessor,
	// the largest key under the child before it, which then goes from there;
	// every child the deletion passed through is fixed on the way back up
	bool deleteFrom(bTreeNode<type>* node, type key) {
		// TODO btree-delete: remove key from the subtree under node and return whether it was
		// there. In a leaf the key just goes (removeAt). An inner key is replaced by its
		// predecessor, the largest key under the child before it, which is then deleted from
		// that child. Otherwise go down into children[findIndex(key)].
		// Hint: after the recursive call, fixChild(node, i) repairs the child it went through.
		(void)node;
		(void)key;
		return false;
	}

	bool deleteKey(type key) {
		if (root == nullptr || !deleteFrom(root, key))
			return false;
		numberOfElements--;
		if (root->numberOfKeys == 0) {	// the root shrinks: its only child, or nothing, takes its place
			bTreeNode<type>* old = root;
			root = root->leaf ? nullptr : root->children[0];
			delete old;
		}
		return true;
	}

	// @section helpers
	bTreeNode<type>* returnRoot() {
		return root;
	}

	bool isEmpty() {
		return root == nullptr;
	}

	long size() {
		return numberOfElements;
	}

	int order() {
		return m;
	}

	// a node as [keys](children): [4]([2]([1],[3]),[6]([5],[7]))
	void printNode(bTreeNode<type>* node) {
		cout << "[";
		for (int i = 0; i < node->numberOfKeys; i++)
			cout << (i > 0 ? "," : "") << node->keys[i];
		cout << "]";
		if (node->leaf)
			return;
		cout << "(";
		for (int i = 0; i <= node->numberOfKeys; i++) {
			if (i > 0)
				cout << ",";
			printNode(node->children[i]);
		}
		cout << ")";
	}

	void print() {
		if (root != nullptr)
			printNode(root);
		cout << endl;
	}
};
