// @section includes
// STARTER: a copy of the library header with some parts left for you to write.
// Each "TODO <section>" says what to write; the library header in include/ is a
// solution. Build and run the check with: make check-starter-compression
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
	// TODO huffman-encode: return the text with every letter written as its code, one string
	// of '0' and '1'.
	// Hint: codes[(unsigned char)letter] is the letter's code.
	(void)text;
	(void)codes;
	return string();
}

// @section decode
// the bits read from the root down: each leaf reached is a letter, and the
// next code starts from the root again
inline string huffmanDecode(huffmanNode* root, const string& bits) {
	// TODO decode: read the bits from the root down, 0 to the left and 1 to the right; each
	// leaf reached is a letter, and the next code starts from the root again. An empty tree
	// gives an empty text.
	// Hint: a text of one distinct letter has a tree that is just its leaf: every bit is that letter.
	(void)root;
	(void)bits;
	return string();
}
