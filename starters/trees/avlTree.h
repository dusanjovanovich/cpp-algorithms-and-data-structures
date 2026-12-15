// @section node
// STARTER: a copy of the library header with some parts left for you to write.
// Each "TODO <section>" says what to write; the library header in include/ is a
// solution. Build and run the check with: make check-starter-trees
#pragma once
#include <iostream>
using namespace std;

// An AVL tree: a search tree where the two subtrees of every node differ in height by at
// most one. Each node keeps its height; after an insert or a delete, the nodes on the way
// back up are rotated back into balance. Keys are unique: inserting one that is already
// there changes nothing.

template <typename type>
class avlNode {
public:
	type key;
	int height;		// levels in the subtree from this node down, 1 for a leaf
	avlNode<type>* left;
	avlNode<type>* right;

	avlNode(type element) {
		key = element;
		height = 1;
		left = right = nullptr;
	}
};

// @section class
template <typename type>
class avlTree {
protected:
	avlNode<type>* root;
	long numberOfElements;

	void deleteTree(avlNode<type>* node) {
		if (node != nullptr) {
			deleteTree(node->left);
			deleteTree(node->right);
			delete node;
		}
	}

public:
	avlTree() {
		root = nullptr;
		numberOfElements = 0;
	}

	avlTree(const avlTree<type>&) = delete;	// owns its nodes: no shallow copies
	avlTree<type>& operator=(const avlTree<type>&) = delete;

	~avlTree() {
		deleteTree(root);
	}

	avlNode<type>* returnRoot() {
		return root;
	}

	long returnSize() {
		return numberOfElements;
	}

	bool isEmpty() {
		return root == nullptr;
	}

	bool isInTree(type element) {
		avlNode<type>* node = root;
		while (node != nullptr && node->key != element)
			if (element < node->key)
				node = node->left;
			else
				node = node->right;
		return node != nullptr;
	}

	// @section height
protected:
	int height(avlNode<type>* node) {
		return node == nullptr ? 0 : node->height;
	}

	// positive when the right side is taller, negative when the left one is
	int balanceOf(avlNode<type>* node) {
		return height(node->right) - height(node->left);
	}

	void updateHeight(avlNode<type>* node) {
		int left = height(node->left);
		int right = height(node->right);
		node->height = 1 + (left > right ? left : right);
	}

	// @section rotations
	// Each rotation returns the node that takes the subtree's place at the top.

	// the right child moves up, node becomes its left child
	avlNode<type>* rotateLeft(avlNode<type>* node) {
		avlNode<type>* pivot = node->right;
		node->right = pivot->left;
		pivot->left = node;
		updateHeight(node);
		updateHeight(pivot);
		return pivot;
	}

	// the left child moves up, node becomes its right child
	avlNode<type>* rotateRight(avlNode<type>* node) {
		avlNode<type>* pivot = node->left;
		node->left = pivot->right;
		pivot->right = node;
		updateHeight(node);
		updateHeight(pivot);
		return pivot;
	}

	// left-heavy with a right-heavy left child: that child first turns left
	avlNode<type>* rotateLeftRight(avlNode<type>* node) {
		node->left = rotateLeft(node->left);
		return rotateRight(node);
	}

	// right-heavy with a left-heavy right child: that child first turns right
	avlNode<type>* rotateRightLeft(avlNode<type>* node) {
		node->right = rotateRight(node->right);
		return rotateLeft(node);
	}

	// @section rebalance
	// Called on every node on the way back up: fixes its height, and rotates it when its
	// two sides differ by two.
	avlNode<type>* rebalance(avlNode<type>* node) {
		updateHeight(node);
		int balance = balanceOf(node);
		if (balance < -1) {
			if (height(node->left->right) > height(node->left->left))
				return rotateLeftRight(node);
			return rotateRight(node);
		}
		if (balance > 1) {
			if (height(node->right->left) > height(node->right->right))
				return rotateRightLeft(node);
			return rotateLeft(node);
		}
		return node;
	}

	// @section avl-insert
public:
	// false if the key was already there
	bool insert(type element) {
		long before = numberOfElements;
		root = insert(root, element);
		return numberOfElements > before;
	}

protected:
	// inserts into the subtree under node and returns the subtree's new top
	avlNode<type>* insert(avlNode<type>* node, type element) {
		if (node == nullptr) {
			numberOfElements++;
			return new avlNode<type>(element);
		}
		if (element == node->key)	// already there
			return node;

		if (element < node->key)
			node->left = insert(node->left, element);
		else
			node->right = insert(node->right, element);
		return rebalance(node);
	}

	// @section avl-delete
public:
	// false if the key wasn't there
	bool remove(type element) {
		long before = numberOfElements;
		root = remove(root, element);
		return numberOfElements < before;
	}

protected:
	// removes from the subtree under node and returns the subtree's new top. A node with
	// two children takes the key of its in-order successor, which is removed instead.
	avlNode<type>* remove(avlNode<type>* node, type element) {
		// TODO avl-delete: remove element from the subtree under node and return the subtree's
		// new top (nullptr when node is). Go left or right as in a search; at the key, a node
		// with one child or none is replaced by it (delete the node, numberOfElements--), and
		// a node with two children takes its in-order successor's key, which is then removed
		// from the right subtree.
		// Hint: return rebalance(node) on the way back up, so every node on the path is fixed.
		(void)element;
		return node;
	}
// @section end
};
