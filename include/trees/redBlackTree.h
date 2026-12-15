// @section node
#pragma once
#include <iostream>
using namespace std;

// A red-black tree: a search tree whose nodes are red or black, kept to four rules:
//   the root is black,
//   a red node has no red child,
//   every path from a node down to an empty slot passes the same number of black nodes,
//   an empty slot counts as black.
// Together they keep the longest path at most twice the shortest. Keys are unique:
// inserting one that is already there changes nothing.

template <typename type>
class rbNode {
public:
	type key;
	bool red;
	rbNode<type>* left;
	rbNode<type>* right;
	rbNode<type>* parent;

	rbNode(type element) {
		key = element;
		red = true;		// a new node starts red
		left = right = parent = nullptr;
	}
};

// @section class
template <typename type>
class redBlackTree {
protected:
	rbNode<type>* root;
	long numberOfElements;

	void deleteTree(rbNode<type>* node) {
		if (node != nullptr) {
			deleteTree(node->left);
			deleteTree(node->right);
			delete node;
		}
	}

public:
	redBlackTree() {
		root = nullptr;
		numberOfElements = 0;
	}

	redBlackTree(const redBlackTree<type>&) = delete;	// owns its nodes: no shallow copies
	redBlackTree<type>& operator=(const redBlackTree<type>&) = delete;

	~redBlackTree() {
		deleteTree(root);
	}

	rbNode<type>* returnRoot() {
		return root;
	}

	long returnSize() {
		return numberOfElements;
	}

	bool isEmpty() {
		return root == nullptr;
	}

	bool isInTree(type element) {
		return find(element) != nullptr;
	}

	// @section helpers
protected:
	// empty slots are black
	bool isRed(rbNode<type>* node) {
		return node != nullptr && node->red;
	}

	rbNode<type>* find(type element) {
		rbNode<type>* node = root;
		while (node != nullptr && node->key != element)
			if (element < node->key)
				node = node->left;
			else
				node = node->right;
		return node;
	}

	// puts child in node's place under node's parent
	void replace(rbNode<type>* node, rbNode<type>* child) {
		if (node->parent == nullptr)
			root = child;
		else if (node->parent->left == node)
			node->parent->left = child;
		else
			node->parent->right = child;
		if (child != nullptr)
			child->parent = node->parent;
	}

	// @section rotations
	// the right child moves up, node becomes its left child
	void rotateLeft(rbNode<type>* node) {
		rbNode<type>* pivot = node->right;
		node->right = pivot->left;
		if (pivot->left != nullptr)
			pivot->left->parent = node;
		replace(node, pivot);
		pivot->left = node;
		node->parent = pivot;
	}

	// the left child moves up, node becomes its right child
	void rotateRight(rbNode<type>* node) {
		rbNode<type>* pivot = node->left;
		node->left = pivot->right;
		if (pivot->right != nullptr)
			pivot->right->parent = node;
		replace(node, pivot);
		pivot->right = node;
		node->parent = pivot;
	}

	// @section rb-insert
public:
	// Puts a red node in as in a search tree, then fixes a red child of a red parent.
	// False if the key was already there.
	bool insert(type element) {
		rbNode<type>* parent = nullptr;
		rbNode<type>* node = root;
		while (node != nullptr) {
			if (element == node->key)	// already there
				return false;
			parent = node;
			if (element < node->key)
				node = node->left;
			else
				node = node->right;
		}

		node = new rbNode<type>(element);
		node->parent = parent;
		if (parent == nullptr)
			root = node;
		else if (element < parent->key)
			parent->left = node;
		else
			parent->right = node;
		numberOfElements++;

		insertFixup(node);
		return true;
	}

protected:
	// node is red. While its parent is red too: under a red uncle, recolour and move the
	// problem two levels up; under a black uncle, rotate it away.
	void insertFixup(rbNode<type>* node) {
		while (isRed(node->parent)) {
			rbNode<type>* parent = node->parent;
			rbNode<type>* grand = parent->parent;	// there is one: a red parent isn't the root
			if (parent == grand->left) {
				rbNode<type>* uncle = grand->right;
				if (isRed(uncle)) {
					parent->red = uncle->red = false;
					grand->red = true;
					node = grand;
				}
				else {
					if (node == parent->right) {	// an inner grandchild: make it an outer one
						rotateLeft(parent);
						node = parent;
						parent = node->parent;
					}
					parent->red = false;
					grand->red = true;
					rotateRight(grand);
				}
			}
			else {
				rbNode<type>* uncle = grand->left;
				if (isRed(uncle)) {
					parent->red = uncle->red = false;
					grand->red = true;
					node = grand;
				}
				else {
					if (node == parent->left) {	// an inner grandchild: make it an outer one
						rotateRight(parent);
						node = parent;
						parent = node->parent;
					}
					parent->red = false;
					grand->red = true;
					rotateLeft(grand);
				}
			}
		}
		root->red = false;
	}

	// @section rb-delete
public:
	// Deletes as in a search tree: a node with two children takes the key of its in-order
	// successor, which is removed instead. If the removed node was black, the black its
	// place lost is made up. False if the key wasn't there.
	bool remove(type element) {
		rbNode<type>* node = find(element);
		if (node == nullptr)
			return false;

		rbNode<type>* gone = node;
		if (node->left != nullptr && node->right != nullptr) {
			gone = node->right;
			while (gone->left != nullptr)
				gone = gone->left;
			node->key = gone->key;
		}

		// gone has one child at most, which takes its place
		rbNode<type>* child = gone->left != nullptr ? gone->left : gone->right;
		rbNode<type>* parent = gone->parent;
		replace(gone, child);
		if (!gone->red)
			removeFixup(child, parent);
		delete gone;
		numberOfElements--;
		return true;
	}

protected:
	// The paths through node (maybe an empty slot) under parent are one black short.
	// A red node absorbs it by turning black; otherwise it is made up from the sibling.
	void removeFixup(rbNode<type>* node, rbNode<type>* parent) {
		while (node != root && !isRed(node)) {
			if (node == parent->left) {
				rbNode<type>* sibling = parent->right;	// there is one: its side has a black more
				if (isRed(sibling)) {	// a red sibling: rotate it up, the new sibling is black
					sibling->red = false;
					parent->red = true;
					rotateLeft(parent);
					sibling = parent->right;
				}
				if (!isRed(sibling->left) && !isRed(sibling->right)) {
					// black nephews: the sibling turns red, and the parent is short instead
					sibling->red = true;
					node = parent;
					parent = node->parent;
				}
				else {
					if (!isRed(sibling->right)) {	// only the near nephew red: make it the far one
						sibling->left->red = false;
						sibling->red = true;
						rotateRight(sibling);
						sibling = parent->right;
					}
					// a red far nephew: rotate the sibling up, it gives node's side a black
					sibling->red = parent->red;
					parent->red = false;
					sibling->right->red = false;
					rotateLeft(parent);
					node = root;
				}
			}
			else {
				rbNode<type>* sibling = parent->left;
				if (isRed(sibling)) {
					sibling->red = false;
					parent->red = true;
					rotateRight(parent);
					sibling = parent->left;
				}
				if (!isRed(sibling->left) && !isRed(sibling->right)) {
					sibling->red = true;
					node = parent;
					parent = node->parent;
				}
				else {
					if (!isRed(sibling->left)) {
						sibling->right->red = false;
						sibling->red = true;
						rotateLeft(sibling);
						sibling = parent->left;
					}
					sibling->red = parent->red;
					parent->red = false;
					sibling->left->red = false;
					rotateRight(parent);
					node = root;
				}
			}
		}
		if (node != nullptr)
			node->red = false;
	}
// @section end
};
