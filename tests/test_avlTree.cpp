// avlTree: the cases Graphed's engine tests compute by hand, with the same inputs and the
// same resulting shapes (packages/engine/src/algorithms/tree/avl.test.ts and its golden
// traces), and the AVL rules on random inserts and deletes.
#include <cassert>
#include <cmath>
#include <initializer_list>
#include <random>
#include <set>
#include "trees/avlTree.h"
#include "trees/treeAlgorithms.h"
#include "treeSpec.h"

void fill(avlTree<int>& tree, std::initializer_list<int> keys) {
	for (int key : keys)
		tree.insert(key);
}

std::string shape(avlTree<int>& tree) {
	return specOf(tree.returnRoot());
}

void testInsert() {
	avlTree<int> rotations;		// one rotation, then two
	fill(rotations, { 10, 20, 30 });
	assert(shape(rotations) == "20(10,30)");
	fill(rotations, { 25, 27 });
	assert(shape(rotations) == "20(10,27(25,30))");

	avlTree<int> perfect;		// the avl preset
	fill(perfect, { 30, 20, 40, 10, 25, 35, 50 });
	assert(shape(perfect) == "30(20(10,25),40(35,50))");
	assert(!perfect.insert(25) && perfect.returnSize() == 7);		// a key already there
	assert(shape(perfect) == "30(20(10,25),40(35,50))");
	fill(perfect, { 51, 52, 53 });		// past the largest key
	assert(shape(perfect) == "30(20(10,25),51(40(35,50),52(,53)))");

	avlTree<int> chain;
	fill(chain, { 1, 2, 3, 4, 5, 6, 7 });
	assert(shape(chain) == "4(2(1,3),6(5,7))");
}

void testDelete() {
	avlTree<int> chain;
	fill(chain, { 1, 2, 3, 4, 5, 6, 7 });
	assert(chain.remove(1) && chain.remove(3) && chain.remove(2));
	assert(shape(chain) == "6(4(,5),7)" && chain.returnSize() == 4);

	avlTree<int> tips;			// a leaf that tips the root
	fill(tips, { 20, 10, 30, 40 });
	assert(shape(tips) == "20(10,30(,40))");
	tips.remove(10);
	assert(shape(tips) == "30(20,40)");

	avlTree<int> perfect;		// the root, with two children: its successor 35 moves up
	fill(perfect, { 30, 20, 40, 10, 25, 35, 50 });
	perfect.remove(30);
	assert(shape(perfect) == "35(20(10,25),40(,50))");
	assert(!perfect.remove(5) && perfect.returnSize() == 6);		// a missing key
	assert(shape(perfect) == "35(20(10,25),40(,50))");
}

// the subtree's height, checking every stored height, balance and the key order on the way
int checkAvl(avlNode<int>* node, long& count, const int* low, const int* high) {
	if (node == nullptr)
		return 0;
	count++;
	assert(low == nullptr || *low < node->key);
	assert(high == nullptr || node->key < *high);
	int left = checkAvl(node->left, count, low, &node->key);
	int right = checkAvl(node->right, count, &node->key, high);
	assert(left - right <= 1 && right - left <= 1);
	int height = 1 + (left > right ? left : right);
	assert(node->height == height);
	return height;
}

void testRandom() {
	std::mt19937 random(2017);
	int keys[256];
	for (int round = 0; round < 20; round++) {
		avlTree<int> tree;
		std::set<int> reference;
		for (int step = 0; step < 300; step++) {
			int key = random() % 150;
			if (random() % 3 != 0)
				assert(tree.insert(key) == reference.insert(key).second);
			else
				assert(tree.remove(key) == (reference.erase(key) == 1));

			long count = 0;
			int height = checkAvl(tree.returnRoot(), count, nullptr, nullptr);
			assert(count == (long)reference.size() && count == tree.returnSize());
			assert(height <= 1.45 * std::log2(count + 2));		// an AVL tree's height bound
			assert(inOrder(tree, keys) == count);
			long i = 0;
			for (int expected : reference)
				assert(keys[i++] == expected);
			assert(tree.isInTree(key) == (reference.count(key) == 1) && search(tree, key) == tree.isInTree(key));
		}
	}
}

int main() {
	testInsert();
	testDelete();
	testRandom();
	return 0;
}
