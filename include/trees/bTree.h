// @section includes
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
		bTreeNode<type>* child = node->children[i];
		bTreeNode<type>* left = node->children[i - 1];
		for (int j = child->numberOfKeys; j > 0; j--)
			child->keys[j] = child->keys[j - 1];
		if (!child->leaf)
			for (int j = child->numberOfKeys + 1; j > 0; j--)
				child->children[j] = child->children[j - 1];
		child->keys[0] = node->keys[i - 1];
		child->children[0] = left->children[left->numberOfKeys];
		left->children[left->numberOfKeys] = nullptr;
		child->numberOfKeys++;
		node->keys[i - 1] = left->keys[left->numberOfKeys - 1];
		left->numberOfKeys--;
	}

	// the same from the right sibling: its first key and its first child
	void borrowFromRight(bTreeNode<type>* node, int i) {
		bTreeNode<type>* child = node->children[i];
		bTreeNode<type>* right = node->children[i + 1];
		child->keys[child->numberOfKeys] = node->keys[i];
		child->children[child->numberOfKeys + 1] = right->children[0];
		child->numberOfKeys++;
		node->keys[i] = right->keys[0];
		for (int j = 0; j < right->numberOfKeys - 1; j++)
			right->keys[j] = right->keys[j + 1];
		if (!right->leaf)
			for (int j = 0; j < right->numberOfKeys; j++)
				right->children[j] = right->children[j + 1];
		right->children[right->numberOfKeys] = nullptr;
		right->numberOfKeys--;
	}

	// the child at i + 1 joins the child at i, with the separator between them
	void merge(bTreeNode<type>* node, int i) {
		bTreeNode<type>* child = node->children[i];
		bTreeNode<type>* right = node->children[i + 1];
		child->keys[child->numberOfKeys++] = node->keys[i];
		for (int j = 0; j < right->numberOfKeys; j++) {
			child->keys[child->numberOfKeys] = right->keys[j];
			child->children[child->numberOfKeys] = right->children[j];
			child->numberOfKeys++;
		}
		child->children[child->numberOfKeys] = right->children[right->numberOfKeys];
		node->removeAt(i);
		delete right;
	}

	// a child left with too few keys borrows from its left sibling, else
	// from its right one, else merges with the left one, else the right one
	void fixChild(bTreeNode<type>* node, int i) {
		if (node->children[i]->numberOfKeys >= minKeys())
			return;
		bTreeNode<type>* left = i > 0 ? node->children[i - 1] : nullptr;
		bTreeNode<type>* right = i < node->numberOfKeys ? node->children[i + 1] : nullptr;
		if (left != nullptr && left->numberOfKeys > minKeys())
			borrowFromLeft(node, i);
		else if (right != nullptr && right->numberOfKeys > minKeys())
			borrowFromRight(node, i);
		else if (left != nullptr)
			merge(node, i - 1);
		else if (right != nullptr)
			merge(node, i);
	}

	// @section btree-delete
	// a key in a leaf just goes; an inner key is replaced by its predecessor,
	// the largest key under the child before it, which then goes from there;
	// every child the deletion passed through is fixed on the way back up
	bool deleteFrom(bTreeNode<type>* node, type key) {
		int i = node->findIndex(key);
		bool here = i < node->numberOfKeys && node->keys[i] == key;
		if (node->leaf) {
			if (!here)
				return false;
			node->removeAt(i);
			return true;
		}
		bool deleted;
		if (here) {
			bTreeNode<type>* predecessor = node->children[i];
			while (!predecessor->leaf)
				predecessor = predecessor->children[predecessor->numberOfKeys];
			node->keys[i] = predecessor->keys[predecessor->numberOfKeys - 1];
			deleted = deleteFrom(node->children[i], node->keys[i]);
		}
		else
			deleted = deleteFrom(node->children[i], key);
		fixChild(node, i);
		return deleted;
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
