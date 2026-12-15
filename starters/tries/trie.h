// @section includes
// STARTER: a copy of the library header with some parts left for you to write.
// Each "TODO <section>" says what to write; the library header in include/ is a
// solution. Build and run the check with: make check-starter-tries
#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// @section node
// A trie keeps words letter by letter: the path from the root to a node
// spells a prefix, and a node marked as an end closes a word. Words are
// lowercase letters a to z.
class trieNode {
public:
	trieNode* children[26];		// children[c - 'a'] follows letter c
	bool isEnd;					// a word ends here
public:
	trieNode() {
		for (int i = 0; i < 26; i++)
			children[i] = nullptr;
		isEnd = false;
	}
};

// @section class
class trie {
protected:
	trieNode* root;
	long numberOfWords;

	static bool isLetter(char letter) {
		return letter >= 'a' && letter <= 'z';
	}

	void deleteTrie(trieNode* node) {
		if (node == nullptr)
			return;
		for (int i = 0; i < 26; i++)
			deleteTrie(node->children[i]);
		delete node;
	}
public:
	trie() {
		root = new trieNode();
		numberOfWords = 0;
	}

	trie(const trie&) = delete;	// owns its nodes: no shallow copies
	trie& operator=(const trie&) = delete;

	~trie() {
		deleteTrie(root);
	}

	// @section trie-insert
	// follows the word's letters while they are there, adds a node for each
	// one that is not, and marks the last node as a word's end
	bool insert(const string& word) {
		for (char letter : word)
			if (!isLetter(letter))
				throw std::invalid_argument("A word is lowercase letters a to z.");
		trieNode* node = root;
		for (char letter : word) {
			trieNode*& child = node->children[letter - 'a'];
			if (child == nullptr)
				child = new trieNode();
			node = child;
		}
		if (node->isEnd)		// the word is there already
			return false;
		node->isEnd = true;
		numberOfWords++;
		return true;
	}

	// @section trie-search
	// the node the prefix leads to, or nullptr at the first missing letter
	trieNode* find(const string& prefix) {
		trieNode* node = root;
		for (char letter : prefix) {
			if (!isLetter(letter) || node->children[letter - 'a'] == nullptr)
				return nullptr;
			node = node->children[letter - 'a'];
		}
		return node;
	}

	// a missing letter, or a node no word ends at, means no
	bool search(const string& word) {
		trieNode* node = find(word);
		return node != nullptr && node->isEnd;
	}

	// TODO remove (not in the library): take word out of the trie and return true; false
	// if it isn't there. Hint: unmark its last node, then free the nodes on its path that
	// no longer lead to any word, from the bottom up; numberOfWords goes down by one.
	bool remove(const string& word) {
		(void)word;
		return false;
	}

	// @section trie-prefix
	// fills words with up to capacity words that start with prefix;
	// returns how many there are in all
	long wordsWithPrefix(const string& prefix, string* words, long capacity) {
		// TODO trie-prefix: fill words with up to capacity words that start with prefix, in
		// alphabetical order, and return how many such words there are in all (also past
		// capacity); 0 when no word starts with it.
		// Hint: find(prefix) gives the node, then walk under it depth first with the letters
		// in order, building the word as you go: a word ends where isEnd is set.
		(void)prefix;
		(void)words;
		(void)capacity;
		return 0;
	}

	// @section helpers
	trieNode* returnRoot() {
		return root;
	}

	bool isEmpty() {
		return numberOfWords == 0;
	}

	long size() {
		return numberOfWords;
	}

	// every word, in alphabetical order
	void print() {
		string* words = new string[numberOfWords];
		long count = wordsWithPrefix("", words, numberOfWords);
		for (long i = 0; i < count; i++)
			cout << words[i] << " ";
		cout << endl;
		delete[] words;
	}
};
