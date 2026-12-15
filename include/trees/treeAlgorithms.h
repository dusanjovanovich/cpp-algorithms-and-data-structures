// @section helpers
#pragma once
#include "trees/binaryTree.h"
#include "stacks-queues/Queues.h"
using namespace std;

// Algorithms over a binary tree, kept apart from the tree classes like the STL keeps its
// algorithms apart from its containers. Each traversal writes the keys into keys[] in the
// order it visits them and returns how many it wrote.
//
// They work on any tree whose returnRoot() gives nodes with key, left and right, and whose
// returnSize() counts them: binaryTree, avlTree and redBlackTree.

// @section preorder
// Preorder: a node, then its left subtree, then its right subtree.
template <typename node, typename type>
void preOrderVisit(node* current, type keys[], long& count) {
	if (current != nullptr) {
		keys[count++] = current->key;
		preOrderVisit(current->left, keys, count);
		preOrderVisit(current->right, keys, count);
	}
}

template <typename treeType, typename type>
long preOrder(treeType& tree, type keys[]) {
	long count = 0;
	preOrderVisit(tree.returnRoot(), keys, count);
	return count;
}

// @section inorder
// Inorder: the left subtree, then the node, then the right subtree. A search tree gives
// its keys in ascending order.
template <typename node, typename type>
void inOrderVisit(node* current, type keys[], long& count) {
	if (current != nullptr) {
		inOrderVisit(current->left, keys, count);
		keys[count++] = current->key;
		inOrderVisit(current->right, keys, count);
	}
}

template <typename treeType, typename type>
long inOrder(treeType& tree, type keys[]) {
	long count = 0;
	inOrderVisit(tree.returnRoot(), keys, count);
	return count;
}

// @section postorder
// Postorder: the left subtree, then the right subtree, then the node.
template <typename node, typename type>
void postOrderVisit(node* current, type keys[], long& count) {
	if (current != nullptr) {
		postOrderVisit(current->left, keys, count);
		postOrderVisit(current->right, keys, count);
		keys[count++] = current->key;
	}
}

template <typename treeType, typename type>
long postOrder(treeType& tree, type keys[]) {
	long count = 0;
	postOrderVisit(tree.returnRoot(), keys, count);
	return count;
}

// @section levelorder
// Level order: the root, then each level from left to right, through a queue.
template <typename node, typename type>
long levelOrderFrom(node* root, long size, type keys[]) {
	long count = 0;
	if (root == nullptr)
		return 0;

	Queue<node*> queue(size);
	queue.enqueue(root);
	while (!queue.isEmpty()) {
		node* current = queue.dequeue();
		keys[count++] = current->key;
		if (current->left != nullptr)
			queue.enqueue(current->left);
		if (current->right != nullptr)
			queue.enqueue(current->right);
	}
	return count;
}

template <typename treeType, typename type>
long levelOrder(treeType& tree, type keys[]) {
	return levelOrderFrom(tree.returnRoot(), tree.returnSize(), keys);
}

// @section bst-search
// Search in a search tree: from the root, go left when the key is smaller and right when
// it is larger, until the key is found or there is nowhere left to go.
template <typename treeType, typename type>
bool search(treeType& tree, type key) {
	auto* node = tree.returnRoot();
	while (node != nullptr && node->key != key) {
		if (key < node->key)
			node = node->left;
		else
			node = node->right;
	}
	return node != nullptr;
}
