// trie: the nodes, searches and prefix lists Graphed shows for its cases and presets,
// and random words against a plain set.
#include <cassert>
#include <initializer_list>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "tries/trie.h"

void fill(trie& words, std::initializer_list<const char*> list) {
	for (const char* word : list)
		words.insert(word);
}

// every prefix the trie has a node for, root ("") first, level by level, letters in order
std::vector<std::string> prefixes(trie& words) {
	std::vector<std::string> out;
	std::queue<std::pair<std::string, trieNode*>> queue;
	queue.push({ "", words.returnRoot() });
	while (!queue.empty()) {
		std::pair<std::string, trieNode*> at = queue.front();
		queue.pop();
		out.push_back(at.first);
		for (int i = 0; i < 26; i++)
			if (at.second->children[i] != nullptr)
				queue.push({ at.first + (char)('a' + i), at.second->children[i] });
	}
	return out;
}

std::vector<std::string> withPrefix(trie& words, const std::string& prefix) {
	std::string found[64];
	long count = words.wordsWithPrefix(prefix, found, 64);
	assert(count <= 64);
	return std::vector<std::string>(found, found + count);
}

typedef std::vector<std::string> list;

void graphedCases() {
	trie tea;
	fill(tea, { "to", "tea", "ted", "ten", "in", "inn" });
	// a word, a prefix that is no word, a missing letter
	assert(tea.search("tea") && !tea.search("te") && !tea.search("tex"));
	assert(withPrefix(tea, "te") == list({ "tea", "ted", "ten" }));
	assert(withPrefix(tea, "tx").empty());
	assert(withPrefix(tea, "") == list({ "in", "inn", "tea", "ted", "ten", "to" }));

	// from empty, sharing a prefix
	trie grown;
	fill(grown, { "to", "tea", "ten" });
	assert(prefixes(grown) == list({ "", "t", "te", "to", "tea", "ten" }));

	// a prefix of a word, and a word already there
	trie one;
	one.insert("tea");
	assert(one.insert("te") && !one.insert("tea") && one.size() == 2);
	assert(prefixes(one) == list({ "", "t", "te", "tea" }));
	assert(one.search("te") && one.search("tea"));

	// a node per new letter: tea into a trie of to adds e and a
	trie to;
	to.insert("to");
	assert(prefixes(to).size() == 3);
	to.insert("tea");
	assert(prefixes(to) == list({ "", "t", "te", "to", "tea" }));
	assert(withPrefix(to, "") == list({ "tea", "to" }));

	// depth first, letters in order, the prefix's own word first
	trie cars;
	fill(cars, { "car", "card", "care", "cart", "cat" });
	assert(withPrefix(cars, "car") == list({ "car", "card", "care", "cart" }));

	trie pets;
	fill(pets, { "cat", "car", "card", "care", "cart", "dog", "dot", "dove", "do", "door", "bat", "bark", "be", "bee", "bed" });
	assert(pets.size() == 15);
	assert(withPrefix(pets, "do") == list({ "do", "dog", "door", "dot", "dove" }));
	assert(withPrefix(pets, "b") == list({ "bark", "bat", "be", "bed", "bee" }));
	assert(withPrefix(pets, "ca") == list({ "car", "card", "care", "cart", "cat" }));
	assert(!pets.search("ba") && pets.search("be") && !pets.search("doors"));

	trie sea;
	fill(sea, { "sea", "seat", "see", "seed", "set", "so", "son", "song", "to", "toe", "ton", "top", "tie" });
	assert(withPrefix(sea, "se") == list({ "sea", "seat", "see", "seed", "set" }));
	assert(withPrefix(sea, "t") == list({ "tie", "to", "toe", "ton", "top" }));
	assert(withPrefix(sea, "song") == list({ "song" }));

	// the output array is filled up to its room, the count is all of them
	std::string two[2];
	assert(sea.wordsWithPrefix("s", two, 2) == 8 && two[0] == "sea" && two[1] == "seat");

	bool thrown = false;
	try { sea.insert("Sea"); }
	catch (const std::invalid_argument&) { thrown = true; }
	assert(thrown && !sea.search("Sea") && sea.size() == 13);
}

// random words: the same answers as a sorted set
void randomRuns() {
	std::mt19937 random(2017);
	trie words;
	std::set<std::string> plain;
	for (int i = 0; i < 400; i++) {
		std::string word;
		int length = 1 + (int)(random() % 5);
		for (int j = 0; j < length; j++)
			word += (char)('a' + random() % 4);		// four letters: many shared prefixes
		assert(words.insert(word) == plain.insert(word).second);
	}
	assert(words.size() == (long)plain.size());
	std::string* all = new std::string[plain.size()];
	for (int i = 0; i < 300; i++) {
		std::string prefix;
		int length = (int)(random() % 4);
		for (int j = 0; j < length; j++)
			prefix += (char)('a' + random() % 5);
		assert(words.search(prefix) == (plain.count(prefix) == 1));
		std::vector<std::string> expected;
		for (const std::string& word : plain)
			if (word.compare(0, prefix.length(), prefix) == 0)
				expected.push_back(word);
		long count = words.wordsWithPrefix(prefix, all, (long)plain.size());
		assert(std::vector<std::string>(all, all + count) == expected);
	}
	delete[] all;
}

int main() {
	graphedCases();
	randomRuns();
	return 0;
}
