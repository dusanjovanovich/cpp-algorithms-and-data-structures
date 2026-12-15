// treeAlgorithms and binaryTree's search-tree operations: the cases Graphed's engine tests
// compute by hand, with the same inputs and the same results
// (packages/engine/src/algorithms/tree/{traversals,bst}.test.ts and their golden traces).
#include <cassert>
#include <initializer_list>
#include <random>
#include <set>
#include "trees/treeAlgorithms.h"
#include "treeSpec.h"

void fill(binaryTree<int>& tree, std::initializer_list<int> keys) {
	for (int key : keys)
		tree.insert(key);
}

template <typename treeType>
std::string traversal(long (*order)(treeType&, int[]), treeType& tree) {
	int keys[64];
	return keysOf(keys, order(tree, keys));
}

void testTraversals() {
	binaryTree<int> seven;		// the bst preset
	fill(seven, { 8, 4, 12, 2, 6, 10, 14 });
	assert(traversal(preOrder, seven) == "8 4 2 6 12 10 14");
	assert(traversal(inOrder, seven) == "2 4 6 8 10 12 14");
	assert(traversal(postOrder, seven) == "2 6 4 10 14 12 8");
	assert(traversal(levelOrder, seven) == "8 4 12 2 6 10 14");

	binaryTree<int> gaps;		// gaps on both sides: 5(3(,4),8(7,))
	fill(gaps, { 5, 3, 8, 4, 7 });
	assert(specOf(gaps.returnRoot()) == "5(3(,4),8(7,))");
	assert(traversal(preOrder, gaps) == "5 3 4 8 7");
	assert(traversal(inOrder, gaps) == "3 4 5 7 8");
	assert(traversal(postOrder, gaps) == "4 3 7 8 5");
	assert(traversal(levelOrder, gaps) == "5 3 8 4 7");

	binaryTree<int> single;
	fill(single, { 1 });
	assert(traversal(preOrder, single) == "1" && traversal(levelOrder, single) == "1");

	binaryTree<int> empty;
	assert(traversal(inOrder, empty) == "" && traversal(levelOrder, empty) == "");
}

void testSearch() {
	binaryTree<int> seven;
	fill(seven, { 8, 4, 12, 2, 6, 10, 14 });
	assert(search(seven, 10) && !search(seven, 11));
	assert(search(seven, 6) && !search(seven, 7));
	binaryTree<int> empty;
	assert(!search(empty, 3));
}

void testInsert() {
	binaryTree<int> seven;
	fill(seven, { 8, 4, 12, 2, 6, 10, 14 });
	fill(seven, { 5, 13, 9 });
	assert(specOf(seven.returnRoot()) == "8(4(2,6(5,)),12(10(9,),14(13,)))");
	assert(seven.returnSize() == 10);

	binaryTree<int> empty;
	fill(empty, { 5, 3, 8 });
	assert(specOf(empty.returnRoot()) == "5(3,8)");
}

void testDelete() {
	binaryTree<int> seven;
	fill(seven, { 8, 4, 12, 2, 6, 10, 14 });
	seven.deleteByCopyingSuccessor(14);		// a leaf
	assert(specOf(seven.returnRoot()) == "8(4(2,6),12(10,))");
	seven.deleteByCopyingSuccessor(8);		// the root: 10, the next larger key, takes its place
	assert(specOf(seven.returnRoot()) == "10(4(2,6),12)");
	assert(seven.returnSize() == 5);

	binaryTree<int> again;
	fill(again, { 8, 4, 12, 2, 6, 10, 14 });
	again.deleteByCopyingSuccessor(8);
	again.deleteByCopyingSuccessor(4);
	assert(specOf(again.returnRoot()) == "10(6(2,),12(,14))");

	binaryTree<int> oneChild;
	fill(oneChild, { 8, 4, 12, 2 });
	oneChild.deleteByCopyingSuccessor(4);
	assert(specOf(oneChild.returnRoot()) == "8(2,12)");

	binaryTree<int> missing;
	fill(missing, { 8, 4, 12, 2, 6, 10, 14 });
	bool thrown = false;
	try { missing.deleteByCopyingSuccessor(5); }
	catch (const std::exception& e) { thrown = true; }
	assert(thrown && specOf(missing.returnRoot()) == "8(4(2,6),12(10,14))");

	// deleteByCopying takes the predecessor instead: 6 replaces 8
	binaryTree<int> predecessor;
	fill(predecessor, { 8, 4, 12, 2, 6, 10, 14 });
	predecessor.deleteByCopying(8);
	assert(specOf(predecessor.returnRoot()) == "6(4(2,),12(10,14))");
}

// random inserts and deletes (fixed seed) keep the keys a std::set would hold, in order
void testRandom() {
	std::mt19937 random(2017);
	binaryTree<int> tree;
	std::set<int> reference;
	int keys[256];
	for (int round = 0; round < 2000; round++) {
		int key = random() % 100;
		if (random() % 2 == 0 && !reference.count(key)) {
			tree.insert(key);
			reference.insert(key);
		}
		else if (reference.count(key)) {
			tree.deleteByCopyingSuccessor(key);
			reference.erase(key);
		}
		long count = inOrder(tree, keys);
		assert(count == (long)reference.size() && count == tree.returnSize());
		long i = 0;
		for (int expected : reference)
			assert(keys[i++] == expected);
		assert(levelOrder(tree, keys) == count && search(tree, key) == (reference.count(key) == 1));
	}
}

int main() {
	testTraversals();
	testSearch();
	testInsert();
	testDelete();
	testRandom();
	return 0;
}
