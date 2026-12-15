// bTree: the shapes Graphed shows after its searches, inserts and deletes (splits,
// borrows from either side, merges, the predecessor, a shrinking root), and the
// B-tree rules over random operations against a plain set.
#include <cassert>
#include <initializer_list>
#include <random>
#include <set>
#include <string>
#include "trees/bTree.h"

// a tree written the way Graphed writes it: [4]([2]([1],[3]),[6]([5],[7]))
std::string spec(bTreeNode<int>* node) {
	if (node == nullptr)
		return "";
	std::string text = "[";
	for (int i = 0; i < node->numberOfKeys; i++)
		text += (i > 0 ? "," : "") + std::to_string(node->keys[i]);
	text += "]";
	if (node->leaf)
		return text;
	text += "(";
	for (int i = 0; i <= node->numberOfKeys; i++)
		text += (i > 0 ? "," : "") + spec(node->children[i]);
	return text + ")";
}

std::string spec(bTree<int>& tree) {
	return spec(tree.returnRoot());
}

void fill(bTree<int>& tree, std::initializer_list<int> keys) {
	for (int key : keys)
		tree.insert(key);
}

// every node's key count, keys in order between its separators, leaves on one level;
// returns the number of keys under node
long check(bTreeNode<int>* node, int m, bool isRoot, long lo, long hi, int depth, int& leafDepth) {
	int minKeys = (m + 1) / 2 - 1;
	assert(node->numberOfKeys >= (isRoot ? 1 : minKeys) && node->numberOfKeys <= m - 1);
	for (int i = 0; i < node->numberOfKeys; i++) {
		assert(node->keys[i] > lo && node->keys[i] < hi);
		assert(i == 0 || node->keys[i - 1] < node->keys[i]);
	}
	if (node->leaf) {
		if (leafDepth < 0)
			leafDepth = depth;
		assert(depth == leafDepth);
		return node->numberOfKeys;
	}
	long count = node->numberOfKeys;
	for (int i = 0; i <= node->numberOfKeys; i++) {
		long from = i == 0 ? lo : node->keys[i - 1];
		long to = i == node->numberOfKeys ? hi : node->keys[i];
		count += check(node->children[i], m, false, from, to, depth + 1, leafDepth);
	}
	return count;
}

void checkRules(bTree<int>& tree) {
	if (tree.returnRoot() == nullptr) {
		assert(tree.size() == 0);
		return;
	}
	int leafDepth = -1;
	assert(check(tree.returnRoot(), tree.order(), true, -1000000, 1000000, 0, leafDepth) == tree.size());
}

void searches() {
	bTree<int> seven;
	fill(seven, { 1, 2, 3, 4, 5, 6, 7 });
	assert(spec(seven) == "[4]([2]([1],[3]),[6]([5],[7]))");
	// a hit at each depth and a miss
	assert(seven.search(4) == seven.returnRoot());
	assert(seven.isInTree(6) && seven.isInTree(1) && !seven.isInTree(8));
	assert(seven.isInTree(5) && !seven.isInTree(9));
	bTree<int> empty;
	assert(!empty.isInTree(1) && empty.isEmpty());
}

void inserts() {
	// from empty, in order: splits at a leaf, a split that climbs, new roots
	bTree<int> tree;
	const char* shapes[] = { "[10]", "[10,20]", "[20]([10],[30])", "[20]([10],[30,40])",
		"[20,40]([10],[30],[50])", "[20,40]([10],[30],[50,60])", "[40]([20]([10],[30]),[60]([50],[70]))" };
	int key = 10;
	for (const char* shape : shapes) {
		assert(tree.insert(key));
		assert(spec(tree) == shape);
		key += 10;
	}

	// order 4: the left half keeps the extra key
	bTree<int> four(4);
	fill(four, { 5, 10, 15 });
	assert(spec(four) == "[5,10,15]");
	four.insert(20);
	assert(spec(four) == "[15]([5,10],[20])");
	four.insert(25);
	assert(spec(four) == "[15]([5,10],[20,25])");

	// a key already there
	bTree<int> seven;
	fill(seven, { 1, 2, 3, 4, 5, 6, 7 });
	assert(!seven.insert(3) && seven.size() == 7);
	assert(spec(seven) == "[4]([2]([1],[3]),[6]([5],[7]))");

	bTree<int> five;
	fill(five, { 1, 2, 3, 4, 5 });
	assert(spec(five) == "[2,4]([1],[3],[5])");

	// the presets
	bTree<int> twoThree(3);
	fill(twoThree, { 10, 20, 5, 6, 12, 30, 7, 17 });
	assert(spec(twoThree) == "[10]([6]([5],[7]),[20]([12,17],[30]))");
	bTree<int> orderFive(5);
	fill(orderFive, { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 });
	assert(spec(orderFive) == "[3,6,9]([1,2],[4,5],[7,8],[10,11,12])");
	bTree<int> sorted(3);
	for (int i = 1; i <= 24; i++)
		sorted.insert(i);
	assert(spec(sorted) == "[8,16]([4]([2]([1],[3]),[6]([5],[7])),[12]([10]([9],[11]),[14]([13],[15])),"
		"[20]([18]([17],[19]),[22]([21],[23,24])))");
	bTree<int> wide(4);
	fill(wide, { 42, 17, 88, 5, 63, 29, 71, 11, 94, 36, 58, 2, 80, 23, 47, 66, 9, 31, 75, 14, 51, 97 });
	assert(spec(wide) == "[42,71]([9,17,31]([2,5],[11,14],[23,29],[36]),[63]([47,51,58],[66]),[88]([75,80],[94,97]))");

	bool thrown = false;
	try { bTree<int> two(2); }
	catch (const std::invalid_argument&) { thrown = true; }
	assert(thrown);
}

// Graphed's hand-built trees, made here by inserts that give the same shape
void deletesByHand() {
	bTree<int> right;			// [2]([1],[3,4]): borrow from the right
	fill(right, { 1, 2, 3, 4 });
	assert(spec(right) == "[2]([1],[3,4])");
	right.deleteKey(1);
	assert(spec(right) == "[3]([2],[4])");

	bTree<int> left;			// [3]([1,2],[4]): borrow from the left
	fill(left, { 1, 3, 4, 2 });
	assert(spec(left) == "[3]([1,2],[4])");
	left.deleteKey(4);
	assert(spec(left) == "[2]([1],[3])");

	bTree<int> shrink;			// [2]([1],[3]): merge, and the root shrinks
	fill(shrink, { 1, 2, 3 });
	shrink.deleteKey(1);
	assert(spec(shrink) == "[2,3]");

	bTree<int> inner;			// [2,4]([1],[3],[5,6]): an inner key, through its predecessor
	fill(inner, { 1, 2, 3, 4, 5, 6 });
	assert(spec(inner) == "[2,4]([1],[3],[5,6])");
	inner.deleteKey(4);
	assert(spec(inner) == "[2,5]([1],[3],[6])");
}

void deletes() {
	deletesByHand();

	bTree<int> seven;
	fill(seven, { 1, 2, 3, 4, 5, 6, 7 });
	assert(!seven.deleteKey(9) && spec(seven) == "[4]([2]([1],[3]),[6]([5],[7]))");	// a missing key
	assert(seven.deleteKey(1) && spec(seven) == "[4,6]([2,3],[5],[7])");				// a merge that climbs
	seven.deleteKey(2);
	assert(spec(seven) == "[4,6]([3],[5],[7])");
	seven.deleteKey(3);
	assert(spec(seven) == "[6]([4,5],[7])");

	bTree<int> all;
	fill(all, { 1, 2, 3, 4, 5, 6, 7 });
	const char* shapes[] = { "[3,6]([1,2],[5],[7])", "[3,6]([1],[5],[7])", "[5]([1,3],[7])", "[5]([3],[7])", "[5,7]", "[7]", "" };
	int order[] = { 4, 2, 6, 1, 3, 5, 7 };
	for (int i = 0; i < 7; i++) {
		assert(all.deleteKey(order[i]));
		assert(spec(all) == shapes[i]);
	}
	assert(all.isEmpty() && all.size() == 0 && !all.deleteKey(1));

	bTree<int> twoThree(3);
	fill(twoThree, { 10, 20, 5, 6, 12, 30, 7, 17 });
	const char* twoThreeShapes[] = { "[7,20]([5,6],[12,17],[30])", "[7,20]([5],[12,17],[30])", "[7,17]([5],[12],[30])", "[17]([7,12],[30])" };
	int twoThreeOrder[] = { 10, 6, 20, 5 };
	for (int i = 0; i < 4; i++) {
		twoThree.deleteKey(twoThreeOrder[i]);
		assert(spec(twoThree) == twoThreeShapes[i]);
	}

	bTree<int> orderFive(5);
	fill(orderFive, { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 });
	const char* fiveShapes[] = { "[5,9]([1,2,3,4],[7,8],[10,11,12])", "[5,9]([2,3,4],[7,8],[10,11,12])",
		"[5,9]([3,4],[7,8],[10,11,12])", "[5,9]([3,4],[7,8],[10,11])", "[8]([3,4,5,7],[10,11])" };
	int fiveOrder[] = { 6, 1, 2, 12, 9 };
	for (int i = 0; i < 5; i++) {
		orderFive.deleteKey(fiveOrder[i]);
		assert(spec(orderFive) == fiveShapes[i]);
	}

	bTree<int> wide(4);
	fill(wide, { 42, 17, 88, 5, 63, 29, 71, 11, 94, 36, 58, 2, 80, 23, 47, 66, 9, 31, 75, 14, 51, 97 });
	const char* wideShapes[] = {
		"[36,71]([9,17,29]([2,5],[11,14],[23],[31]),[63]([47,51,58],[66]),[88]([75,80],[94,97]))",
		"[36,71]([9,17,29]([2],[11,14],[23],[31]),[63]([47,51,58],[66]),[88]([75,80],[94,97]))",
		"[36,71]([9,17,29]([2],[11,14],[23],[31]),[63]([47,51,58],[66]),[80]([75],[94,97]))",
		"[36,71]([9,14,23]([2],[11],[17],[31]),[63]([47,51,58],[66]),[80]([75],[94,97]))",
		"[36,71]([14,23]([9,11],[17],[31]),[63]([47,51,58],[66]),[80]([75],[94,97]))" };
	int wideOrder[] = { 42, 5, 88, 29, 2 };
	for (int i = 0; i < 5; i++) {
		wide.deleteKey(wideOrder[i]);
		assert(spec(wide) == wideShapes[i]);
	}
}

// random inserts and deletes on every order: the rules after each, the same keys as a set
void randomRuns() {
	std::mt19937 random(2017);
	for (int m = 3; m <= 7; m++) {
		bTree<int> tree(m);
		std::set<int> keys;
		for (int step = 0; step < 3000; step++) {
			int key = (int)(random() % 200);
			if (random() % 5 < 3)
				assert(tree.insert(key) == keys.insert(key).second);
			else
				assert(tree.deleteKey(key) == (keys.erase(key) == 1));
			checkRules(tree);
			assert(tree.size() == (long)keys.size());
		}
		for (int key = 0; key < 200; key++)
			assert(tree.isInTree(key) == (keys.count(key) == 1));
	}
}

int main() {
	searches();
	inserts();
	deletes();
	randomRuns();
	return 0;
}
