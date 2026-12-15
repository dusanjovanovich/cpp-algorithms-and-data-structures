// @section includes
#pragma once
#include "compression/huffmanTree.h"
#include <string>
using namespace std;

// Codes are kept in a table of 256 strings, one per character:
// codes[(unsigned char)c] is the code of c, empty for a character the text lacks.

// @section huffman-build
// counts the letters, queues one leaf per letter (in letter order among
// equal counts), then joins the two trees with the smallest counts under a
// new node, the first on the left, until one tree is left
inline huffmanNode* buildHuffmanTree(const string& text) {
	long counts[256] = { 0 };
	int letters = 0;
	for (char letter : text)
		if (counts[(unsigned char)letter]++ == 0)
			letters++;
	if (letters == 0)
		return nullptr;

	huffmanQueue queue(2 * letters);
	for (int c = 0; c < 256; c++)
		if (counts[c] > 0)
			queue.enqueue(new huffmanNode((char)c, counts[c]));
	while (queue.numberOfElements() > 1) {
		huffmanNode* left = queue.dequeue();
		huffmanNode* right = queue.dequeue();
		queue.enqueue(new huffmanNode(left, right));
	}
	return queue.dequeue();
}

// a letter's code is its path from the root: 0 for left, 1 for right
inline void assignCodes(huffmanNode* node, string& path, string* codes) {
	if (node->isLeaf()) {
		codes[(unsigned char)node->letter] = path.empty() ? "0" : path;	// a lone letter still needs a bit
		return;
	}
	path.push_back('0');
	assignCodes(node->left, path, codes);
	path.back() = '1';
	assignCodes(node->right, path, codes);
	path.pop_back();
}

inline void huffmanCodes(huffmanNode* root, string* codes) {
	for (int c = 0; c < 256; c++)
		codes[c].clear();
	string path;
	if (root != nullptr)
		assignCodes(root, path, codes);
}

// @section huffman-encode
// every letter of the text written as its code
inline string huffmanEncode(const string& text, string* codes) {
	string bits;
	for (char letter : text)
		bits += codes[(unsigned char)letter];
	return bits;
}

// @section decode
// the bits read from the root down: each leaf reached is a letter, and the
// next code starts from the root again
inline string huffmanDecode(huffmanNode* root, const string& bits) {
	string text;
	if (root == nullptr)
		return text;
	huffmanNode* node = root;
	for (char bit : bits) {
		if (!root->isLeaf())		// a lone letter's tree is just its leaf: every 0 is the letter
			node = bit == '0' ? node->left : node->right;
		if (node->isLeaf()) {
			text += node->letter;
			node = root;
		}
	}
	return text;
}
