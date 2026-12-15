// Huffman: the codes and bits Graphed shows for its cases and presets (counts, then letter
// order; a joined tree behind equal counts; 0 left, 1 right; a lone letter coded 0), the
// queue's order, and random texts that decode back and cost what an optimal code costs.
#include <cassert>
#include <algorithm>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include "compression/huffman.h"

typedef std::vector<std::pair<char, std::string>> table;

struct coded {
	huffmanNode* root;
	std::string codes[256];
	std::string bits;

	coded(const std::string& text) {
		root = buildHuffmanTree(text);
		huffmanCodes(root, codes);
		bits = huffmanEncode(text, codes);
		assert(huffmanDecode(root, bits) == text);
	}

	~coded() {
		deleteHuffmanTree(root);
	}

	// exactly these letters have codes, and these
	bool has(const table& expected) {
		int letters = 0;
		for (int c = 0; c < 256; c++)
			if (!codes[c].empty())
				letters++;
		if (letters != (int)expected.size())
			return false;
		for (const auto& code : expected)
			if (codes[(unsigned char)code.first] != code.second)
				return false;
		return true;
	}
};

void graphedCases() {
	coded abracadabra("abracadabra");
	assert(abracadabra.has({ { 'a', "0" }, { 'c', "100" }, { 'd', "101" }, { 'b', "110" }, { 'r', "111" } }));
	assert(abracadabra.bits == "01101110100010101101110" && abracadabra.bits.length() == 23);
	assert(abracadabra.root->count == 11 && abracadabra.root->left->letter == 'a');

	coded one("aaa");
	assert(one.has({ { 'a', "0" } }) && one.bits == "000" && one.root->isLeaf());

	coded spaced("abba c");
	assert(spaced.has({ { ' ', "00" }, { 'c', "01" }, { 'a', "10" }, { 'b', "11" } }));
	assert(spaced.bits == "101111100001");

	coded banana("banana bandana");
	assert(banana.has({ { 'a', "0" }, { 'n', "10" }, { 'b', "110" }, { ' ', "1110" }, { 'd', "1111" } }));
	assert(banana.bits == "1100100100111011001011110100");

	coded seashells("she sells sea shells by the sea shore");
	assert(seashells.has({ { ' ', "110" }, { 'a', "0001" }, { 'b', "10100" }, { 'e', "111" }, { 'h', "001" }, { 'l', "100" },
		{ 'o', "10101" }, { 'r', "10110" }, { 's', "01" }, { 't', "10111" }, { 'y', "0000" } }));
	assert(seashells.bits == "010011111100111110010001110011110001110010011111001000111010100000011010111001111110011110001110010011010110110111");

	coded pangram("the quick brown fox jumps over the lazy dog");
	assert(pangram.has({ { ' ', "110" }, { 'a', "00000" }, { 'b', "00001" }, { 'c', "00010" }, { 'd', "00011" }, { 'e', "1010" },
		{ 'f', "00100" }, { 'g', "00101" }, { 'h', "11100" }, { 'i', "00110" }, { 'j', "00111" }, { 'k', "01000" }, { 'l', "01001" },
		{ 'm', "01010" }, { 'n', "01011" }, { 'o', "1011" }, { 'p', "01100" }, { 'q', "01101" }, { 'r', "11101" }, { 's', "01110" },
		{ 't', "11110" }, { 'u', "11111" }, { 'v', "01111" }, { 'w', "10000" }, { 'x', "10001" }, { 'y', "10010" }, { 'z', "10011" } }));
	assert(pangram.bits == "111101110010101100110111111001100001001000110000011110110111000001011110001001011100011100011111111010100110001110110101101111101011101110111101110010101100100100000100111001011000011101100101");

	coded two("ab");
	assert(two.has({ { 'a', "0" }, { 'b', "1" } }) && two.bits == "01");

	// a joined tree goes behind the trees with its count: a+b (2) after c (2)
	coded equal("aabbcc");
	assert(equal.has({ { 'c', "0" }, { 'a', "10" }, { 'b', "11" } }) && equal.bits == "1010111100");

	coded empty("");
	assert(empty.root == nullptr && empty.has({}) && empty.bits.empty());
	assert(huffmanDecode(nullptr, "0101").empty());
}

void queueOrder() {
	huffmanQueue queue(4);
	huffmanNode a('a', 2), b('b', 1), c('c', 2), d('d', 1);
	queue.enqueue(&a);
	queue.enqueue(&b);
	queue.enqueue(&c);
	queue.enqueue(&d);
	assert(queue.dequeue() == &b && queue.dequeue() == &d && queue.dequeue() == &a && queue.dequeue() == &c);
	assert(queue.isEmpty());
	bool thrown = false;
	try { queue.dequeue(); }
	catch (const std::runtime_error&) { thrown = true; }
	assert(thrown);
}

// the cost of any optimal code: the sum of all the joined counts
long optimalBits(const std::string& text) {
	std::vector<long> weights;
	for (int c = 0; c < 256; c++) {
		long count = std::count(text.begin(), text.end(), (char)c);
		if (count > 0)
			weights.push_back(count);
	}
	if (weights.size() == 1)
		return weights[0];
	long total = 0;
	while (weights.size() > 1) {
		std::sort(weights.begin(), weights.end());
		long sum = weights[0] + weights[1];
		total += sum;
		weights.erase(weights.begin(), weights.begin() + 2);
		weights.push_back(sum);
	}
	return total;
}

bool prefixFree(std::string* codes) {
	for (int a = 0; a < 256; a++)
		for (int b = 0; b < 256; b++)
			if (a != b && !codes[a].empty() && !codes[b].empty() && codes[b].compare(0, codes[a].length(), codes[a]) == 0)
				return false;
	return true;
}

void randomRuns() {
	std::mt19937 random(2017);
	for (int run = 0; run < 200; run++) {
		std::string text;
		int length = 1 + (int)(random() % 60);
		int letters = 1 + run % 27;
		for (int i = 0; i < length; i++) {
			int pick = (int)(random() % letters);
			text += pick == 26 ? ' ' : (char)('a' + pick);
		}
		coded result(text);		// decodes back
		assert((long)result.bits.length() == optimalBits(text));
		assert(prefixFree(result.codes));
	}
}

int main() {
	graphedCases();
	queueOrder();
	randomRuns();
	return 0;
}
