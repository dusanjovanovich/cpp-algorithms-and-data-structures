// @section includes
#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

// @section node
// A node of a Huffman tree: a leaf holds a letter and how often it occurs,
// an inner node the sum of its two subtrees. Going left writes a 0,
// going right a 1.
class huffmanNode {
public:
	char letter;			// a leaf's letter
	long count;
	huffmanNode* left;
	huffmanNode* right;
public:
	huffmanNode(char newLetter, long newCount) {
		letter = newLetter;
		count = newCount;
		left = right = nullptr;
	}

	huffmanNode(huffmanNode* newLeft, huffmanNode* newRight) {
		letter = 0;
		count = newLeft->count + newRight->count;
		left = newLeft;
		right = newRight;
	}

	bool isLeaf() {
		return left == nullptr && right == nullptr;
	}
};

inline void deleteHuffmanTree(huffmanNode* node) {
	if (node == nullptr)
		return;
	deleteHuffmanTree(node->left);
	deleteHuffmanTree(node->right);
	delete node;
}

// @section queue
// The trees waiting to be joined, smallest count first. A tree joins behind
// every tree with the same count, so equal counts leave in the order they came.
class huffmanQueue {
protected:
	huffmanNode** array;
	long size;
	long head;			// the front is array[head]
	long numOfElements;
public:
	huffmanQueue(long newSize) {
		size = newSize;
		array = new huffmanNode*[size];
		head = 0;
		numOfElements = 0;
	}

	huffmanQueue(const huffmanQueue&) = delete;
	huffmanQueue& operator=(const huffmanQueue&) = delete;

	~huffmanQueue() {
		delete[] array;
	}

	bool isEmpty() {
		return numOfElements == 0;
	}

	long numberOfElements() {
		return numOfElements;
	}

	void enqueue(huffmanNode* node) {
		if (head + numOfElements == size)
			throw std::runtime_error("Queue is full.");
		long i = head + numOfElements;
		while (i > head && array[i - 1]->count > node->count) {	// larger counts move back one place
			array[i] = array[i - 1];
			i--;
		}
		array[i] = node;
		numOfElements++;
	}

	huffmanNode* dequeue() {
		if (numOfElements == 0)
			throw std::runtime_error("Queue is empty.");
		numOfElements--;
		return array[head++];
	}
};
