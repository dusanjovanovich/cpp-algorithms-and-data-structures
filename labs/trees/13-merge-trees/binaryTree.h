#pragma once
#include <iostream>
#include <iomanip>
#include "stacks-queues/Queues.h"
#include <stdexcept>
using namespace std;

template <typename type>
class Node {
public:
	type key;
	Node<type>* left;
	Node<type>* right;
public:
	Node() {
		left = right = nullptr;
	}

	Node(type element) {
		key = element;
		left = right = nullptr;
	}

	Node(type element, Node<type>* newLeft, Node<type>* newRight) {
		key = element;
		left = newLeft;
		right = newRight;
	}

	~Node() {
		// ... virtually
	}

	bool isLower(type element) {
		return key <= element;
	}

	bool isGreater(type element) {
		return key > element;
	}

	bool isEqual(type element) {
		return key == element;
	}

	void setKey(type newKey) {
		key = newKey;
	}

	type getKey() {
		return key;
	}

	void showNode() {
		cout << key << "\n ";
	}
};


template <typename type>
class binaryTree {
protected:
	Node<type>* root;
	long numberOfElements;
public:
	binaryTree() {
		root = nullptr;
		numberOfElements = 0;
	}

	binaryTree(const binaryTree<type>&) = delete;	// owns its nodes: no shallow copies
	binaryTree<type>& operator=(const binaryTree<type>&) = delete;

	~binaryTree() {
		deleteTree(root);
	}

	Node<type>* returnRoot() {
		return root;
	}

	bool isEmpty() {
		return root == nullptr;
	}

	bool isInTree(type element) {
		return search(element) != nullptr;
	}

	Node<type>* search(type element) {
		return search(root, element);
	}

	void insert(type element) {
		Node<type>* tmp = root;
		Node<type>* previous = nullptr;

		while (tmp != nullptr) {
			previous = tmp;
			if (tmp->isLower(element))
				tmp = tmp->right;
			else
				tmp = tmp->left;
		}

		if (previous == nullptr)
			root = new Node<type>(element);
		else if (previous->isLower(element))
			previous->right = new Node<type>(element);
		else
			previous->left = new Node<type>(element);
		numberOfElements++;
	}

	Node<type>* search(Node<type>* node, type element) {
		while (node != nullptr)
			if (node->isEqual(element))
				return node;
			else if (node->isLower(element))
				node = node->right;
			else
				node = node->left;
		return node;
	}

	void deleteTree(Node<type>* node) {
		if (node != nullptr) {
			deleteTree(node->left);
			deleteTree(node->right);
			delete node;
			node = nullptr;
		}
	}

	void preOrder(Node<type>* node, int indent = 0) {
		if (node != nullptr) {
			if (indent) {
				std::cout << std::setw(indent) << ' ';
			}
			node->showNode();
			preOrder(node->left, indent + 4);
			preOrder(node->right, indent + 4);
		}
	}

	void inOrder(Node<type>* node, int indent = 0) {
		if (node != nullptr) {
			inOrder(node->left, indent + 4);
			if (indent) {
				std::cout << std::setw(indent) << ' ';
			}
			node->showNode();
			inOrder(node->right, indent + 4);
		}
	}

	void postOrder(Node<type>* node, int indent = 0) {
		if (node != nullptr) {
			postOrder(node->left, indent + 4);
			postOrder(node->right, indent + 4);
			if (indent) {
				std::cout << std::setw(indent) << ' ';
			}
			node->showNode();
		}
	}

	void breadthFirst() {
		Node<type>* node = root;
		Queue<Node<type>*> queue(numberOfElements);

		if (node != nullptr) {
			queue.enqueue(node);
			while (!queue.isEmpty()) {
				node = queue.dequeue();
				node->showNode();
				if (node->left != nullptr)
					queue.enqueue(node->left);
				if (node->right != nullptr)
					queue.enqueue(node->right);
			}
		}
	}

	void deleteByCopying(type element) {
		Node<type>* node;
		Node<type>* tmp = root;	/* pointer to node for deletion */
		Node<type>* prev = nullptr;

		while (tmp != nullptr && !tmp->isEqual(element)) {
			prev = tmp;
			if (tmp->isLower(element))
				tmp = tmp->right;
			else
				tmp = tmp->left;
		}

		node = tmp;
		// tmp - to be deleted
		// node - new node that takes it's place
		if (tmp != nullptr && tmp->isEqual(element)) {
			if (node->right == nullptr)	// no right ancestor
				node = node->left;
			else if (node->left == nullptr)	// no left ancestor
				node = node->right;
			else {
				// has both ancestors: the most-right node of the left subtree gives its key
				Node<type>* finder = node->left;
				Node<type>* prevFinder = node;
				while (finder->right != nullptr) {
					prevFinder = finder;
					finder = finder->right;
				}

				node->setKey(finder->getKey());
				if (prevFinder == node)
					prevFinder->left = finder->left;
				else
					prevFinder->right = finder->left;

				delete finder;
				numberOfElements--;
				return;
			}

			if (tmp == root)
				root = node;
			else if (prev->right == tmp)
				prev->right = node;
			else
				prev->left = node;

			delete tmp;
			numberOfElements--;
			return;
		}

		if (root != nullptr)
			throw std::runtime_error("Not found in tree..");
		else
			throw std::runtime_error("Empty tree..");
	}

	void deleteByMerging(type element) {
		Node<type>* node;
		Node<type>* tmp = root;
		Node<type>* prev = nullptr;

		while (tmp != nullptr && !tmp->isEqual(element)) {
			prev = tmp;
			if (tmp->isLower(element))
				tmp = tmp->right;
			else
				tmp = tmp->left;
		}

		node = tmp;
		if (tmp != nullptr && tmp->isEqual(element)) {
			/* no right ancestor */
			if (node->right == nullptr)
				node = node->left;
			/* no left ancestor */
			else if (node->left == nullptr)
				node = node->right;
			/* has both ancestors */
			else {
				Node<type>* finder = tmp->left;
				while (finder->right != nullptr)
					finder = finder->right;
				/* finder is the most-right node in left subtree */

				finder->right = node->right;
				node = node->left;
			}
			if (tmp == root)
				root = node;
			else if (prev->left == tmp)
				prev->left = node;
			else
				prev->right = node;
			delete tmp;
			numberOfElements--;
			return;
		}
		if (root != nullptr)
			throw std::runtime_error("Not found in tree..");
		else
			throw std::runtime_error("Empty tree..");
	}

	void balanceTree(type* data, long first, long last) {
		if (first <= last) {
			long mid = (first + last) / 2;
			insert(data[mid]);
			balanceTree(data, first, mid - 1);
			balanceTree(data, mid + 1, last);
		}
	}

	long inOrderArray(Node<type>* node, type* array, long index = 0) {
		if (node != nullptr) {
			index = inOrderArray(node->left, array, index);
			array[index++] = node->getKey();
			index = inOrderArray(node->right, array, index);
		}
		return index;
	}

	void mergeTree(binaryTree<type>* tree) {
		type* first = new type[numberOfElements];
		type* second = new type[tree->numberOfElements];
		type* third = new type[numberOfElements + tree->numberOfElements];
		inOrderArray(root, first);
		inOrderArray(tree->root, second);

		long i = 0, j = 0, k = 0;
		while (k < (numberOfElements + tree->numberOfElements))
			if (i < numberOfElements && (j == tree->numberOfElements || first[i] < second[j])) {
				third[k] = first[i];
				k++;
				i++;
			}
			else {
				third[k] = second[j];
				k++;
				j++;
			}
		
		binaryTree<type>* result = new binaryTree;

		result->balanceTree(third, 0, (numberOfElements + tree->numberOfElements - 1));
		cout << endl << endl;
		result->inOrder(result->returnRoot());

		delete result;
		delete[] first;
		delete[] second;
		delete[] third;
	}
};