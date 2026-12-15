// skipList: sorted insertion on random levels and search on every level.
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <random>
#include <vector>
#include "linked-lists/skipList.h"

// Random keys (fixed seed, with duplicates) against a sorted reference: level 0 is the
// sorted reference, and every higher level is a sorted part of the level below it.
void testRandomKeys() {
	std::srand(2017);
	std::mt19937 random(42);
	const int maxLevel = 8;
	skipList<int> list(maxLevel);
	std::vector<int> reference;
	for (int i = 0; i < 2000; i++) {
		int key = (int)(random() % 1000);
		list.insert(key);
		reference.push_back(key);
	}
	std::sort(reference.begin(), reference.end());
	assert(list.numberOfElements() == (long)reference.size());

	std::vector<int> values(reference.size());
	long count = list.valuesOnLevel(0, values.data());
	assert(count == (long)reference.size());
	assert(std::equal(reference.begin(), reference.end(), values.begin()));

	std::vector<int> below(values.begin(), values.begin() + count);
	for (int level = 1; level < maxLevel; level++) {
		count = list.valuesOnLevel(level, values.data());
		assert(count <= (long)below.size());
		assert(std::is_sorted(values.begin(), values.begin() + count));
		assert(std::includes(below.begin(), below.end(), values.begin(), values.begin() + count));
		below.assign(values.begin(), values.begin() + count);
	}
	assert(list.valuesOnLevel(maxLevel, values.data()) == 0);

	for (int key = -1; key <= 1000; key++)
		assert(list.isInList(key) == std::binary_search(reference.begin(), reference.end(), key));
}

int main() {
	std::srand(7);
	skipList<int> list(4);
	assert(list.isEmpty());
	assert(!list.isInList(5));

	for (int i = 0; i < 200; i += 2)
		list.insert((i * 37) % 200);	// even numbers in a scrambled order
	assert(!list.isEmpty());
	for (int i = 0; i < 200; i++)
		assert(list.isInList(i) == (i % 2 == 0));
	assert(!list.isInList(-1) && !list.isInList(500));

	testRandomKeys();
	return 0;
}
