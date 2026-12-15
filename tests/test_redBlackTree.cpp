// redBlackTree: the cases Graphed's engine tests compute by hand, with the same inputs and
// the same resulting shapes and colours (packages/engine/src/algorithms/tree/rb.test.ts and
// its golden traces), and the red-black rules on random inserts and deletes.
#include <cassert>
#include <initializer_list>
#include <random>
#include <set>
#include <string>
#include "trees/redBlackTree.h"
#include "trees/treeAlgorithms.h"
#include "treeSpec.h"

// a tree built straight from a coloured spec such as "20b(10b,30b(25r,))", as Graphed's
// tests do for the delete cases, which inserts alone don't reach
class specTree : public redBlackTree<int> {
	rbNode<int>* parse(const std::string& spec, size_t& at, rbNode<int>* parent) {
		if (at >= spec.size() || spec[at] == ',' || spec[at] == ')')
			return nullptr;
		size_t end = spec.find_first_of("rb", at);
		rbNode<int>* node = new rbNode<int>(std::stoi(spec.substr(at, end - at)));
		node->red = spec[end] == 'r';
		node->parent = parent;
		numberOfElements++;
		at = end + 1;
		if (at < spec.size() && spec[at] == '(') {
			at++;
			node->left = parse(spec, at, node);
			at++;	// ','
			node->right = parse(spec, at, node);
			at++;	// ')'
		}
		return node;
	}
public:
	specTree(const std::string& spec) {
		size_t at = 0;
		root = parse(spec, at, nullptr);
	}
};

void fill(redBlackTree<int>& tree, std::initializer_list<int> keys) {
	for (int key : keys)
		tree.insert(key);
}

std::string shape(redBlackTree<int>& tree) {
	return colouredSpecOf(tree.returnRoot());
}

void testInsert() {
	redBlackTree<int> cases;		// a red uncle, an outer and an inner grandchild
	fill(cases, { 10, 20, 30 });
	assert(shape(cases) == "20b(10r,30r)");
	fill(cases, { 15 });
	assert(shape(cases) == "20b(10b(,15r),30b)");
	fill(cases, { 25, 5, 1 });
	assert(shape(cases) == "20b(10r(5b(1r,),15b),30b(25r,))");

	redBlackTree<int> six;			// the red-black preset
	fill(six, { 10, 20, 30, 15, 25, 5 });
	assert(shape(six) == "20b(10b(5r,15r),30b(25r,))");
	assert(!six.insert(15) && six.returnSize() == 6);		// a key already there
	six.insert(27);					// an inner grandchild: two rotations
	assert(shape(six) == "20b(10b(5r,15r),27b(25r,30r))");
	six.insert(28);					// a red uncle: recolour
	assert(shape(six) == "20b(10b(5r,15r),27r(25b,30b(28r,)))");

	redBlackTree<int> grown;
	fill(grown, { 1, 2, 3, 4, 5, 6, 7, 8 });
	assert(shape(grown) == "4b(2r(1b,3b),6r(5b,7b(,8r)))");
}

std::string afterRemoving(const std::string& spec, int key) {
	specTree tree(spec);
	assert(shape(tree) == spec);
	assert(tree.remove(key));
	return shape(tree);
}

void testDelete() {
	assert(afterRemoving("20b(10b,30b(25r,))", 25) == "20b(10b,30b)");				// a red leaf
	assert(afterRemoving("10b(5b,30r(20b,40b))", 5) == "30b(10b(,20r),40b)");		// a red sibling
	assert(afterRemoving("20b(10b,30b(25r,40r))", 10) == "30b(20b(,25r),40b)");		// the far nephew red
	assert(afterRemoving("20b(10b,30b(25r,))", 10) == "25b(20b,30b)");				// only the near one

	redBlackTree<int> six;
	fill(six, { 10, 20, 30, 15, 25, 5 });
	assert(!six.remove(7) && six.returnSize() == 6);		// a missing key
	assert(six.remove(20));					// the root with two children: 25 takes its key
	assert(shape(six) == "25b(10b(5r,15r),30b)");

	// worked by hand (Graphed checks these against its reference tree): 1 is a black leaf
	// with black nephews, so its sibling 3 turns red and the red parent 2 turns black; 2's
	// red child 3 takes its place and turns black; 3's red sibling 6 rotates up, then 5
	// turns red and 4 black
	redBlackTree<int> grown;
	fill(grown, { 1, 2, 3, 4, 5, 6, 7, 8 });
	grown.remove(1);
	assert(shape(grown) == "4b(2b(,3r),6r(5b,7b(,8r)))");
	grown.remove(2);
	assert(shape(grown) == "4b(3b,6r(5b,7b(,8r)))");
	grown.remove(3);
	assert(shape(grown) == "6b(4b(,5r),7b(,8r))");
}

// the subtree's black height, checking colours, parents and the key order on the way
int checkRedBlack(rbNode<int>* node, rbNode<int>* parent, long& count, const int* low, const int* high) {
	if (node == nullptr)
		return 1;
	count++;
	assert(node->parent == parent);
	assert(low == nullptr || *low < node->key);
	assert(high == nullptr || node->key < *high);
	if (node->red)
		assert((node->left == nullptr || !node->left->red) && (node->right == nullptr || !node->right->red));
	int left = checkRedBlack(node->left, node, count, low, &node->key);
	int right = checkRedBlack(node->right, node, count, &node->key, high);
	assert(left == right);
	return left + (node->red ? 0 : 1);
}

void testRandom() {
	std::mt19937 random(2017);
	int keys[256];
	for (int round = 0; round < 20; round++) {
		redBlackTree<int> tree;
		std::set<int> reference;
		for (int step = 0; step < 300; step++) {
			int key = random() % 150;
			if (random() % 3 != 0)
				assert(tree.insert(key) == reference.insert(key).second);
			else
				assert(tree.remove(key) == (reference.erase(key) == 1));

			long count = 0;
			assert(tree.returnRoot() == nullptr || !tree.returnRoot()->red);
			checkRedBlack(tree.returnRoot(), nullptr, count, nullptr, nullptr);
			assert(count == (long)reference.size() && count == tree.returnSize());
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
