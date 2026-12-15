// main.cpp : a trie of a few words, searched and listed by prefix.
//

#include "tries/trie.h"

void showPrefix(trie& words, const string& prefix) {
	string found[20];
	long count = words.wordsWithPrefix(prefix, found, 20);
	cout << "Words with \"" << prefix << "\":";
	for (long i = 0; i < count && i < 20; i++)
		cout << " " << found[i];
	if (count == 0)
		cout << " none";
	cout << endl;
}

int main()
{
	trie words;
	string list[] = { "to", "tea", "ted", "ten", "in", "inn" };
	for (const string& word : list)
		words.insert(word);

	cout << words.size() << " words: ";
	words.print();

	string queries[] = { "tea", "te", "tex", "inn" };
	for (const string& word : queries)
		cout << "search " << word << ": " << (words.search(word) ? "found" : "not found") << endl;

	showPrefix(words, "te");
	showPrefix(words, "i");
	showPrefix(words, "tx");

	words.insert("te");		// a prefix that becomes a word
	showPrefix(words, "te");
	return 0;
}
