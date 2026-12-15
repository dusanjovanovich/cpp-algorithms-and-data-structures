// binaryTree: insertion, search, both deletions in every case, and the traversals' order.
#include <cassert>
#include <sstream>
#include "trees/binaryTree.h"

void fill(binaryTree<int>& tree) {
	int keys[] = { 50, 30, 70, 20, 40, 60, 80, 35, 45, 65 };
	for (int key : keys)
		tree.insert(key);
}

std::string inOrderOf(binaryTree<int>& tree) {
	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	tree.inOrder(tree.returnRoot());
	std::cout.rdbuf(old);
	std::string result;
	for (char c : out.str())
		if (c != ' ' && c != '\n')
			result += c;
		else if (!result.empty() && result.back() != ',')
			result += ',';
	return result;
}

int main() {
	binaryTree<int> tree;
	assert(tree.isEmpty() && !tree.isInTree(1));
	assert(tree.search(nullptr, 1) == nullptr);	// used to restart from the root
	fill(tree);
	assert(tree.isInTree(65) && !tree.isInTree(66));
	assert(tree.search(65)->getKey() == 65);	// used to return an undeclared name
	assert(inOrderOf(tree) == "20,30,35,40,45,50,60,65,70,80,");

	tree.deleteByCopying(20);		// a leaf
	tree.deleteByCopying(60);		// only a right child
	tree.deleteByCopying(30);		// two children, the predecessor has none
	tree.deleteByCopying(50);		// the root, two children
	assert(inOrderOf(tree) == "35,40,45,65,70,80,");
	for (int key : { 35, 40, 45, 65, 70, 80 })
		assert(tree.isInTree(key));

	bool thrown = false;
	try { tree.deleteByCopying(99); }	// a successful delete used to throw as well
	catch (const std::exception& e) { thrown = true; }
	assert(thrown);

	binaryTree<int> merged;
	fill(merged);
	merged.deleteByMerging(20);
	merged.deleteByMerging(70);		// two children
	merged.deleteByMerging(50);		// the root
	merged.deleteByMerging(65);
	assert(inOrderOf(merged) == "30,35,40,45,60,80,");
	thrown = false;
	try { merged.deleteByMerging(50); }
	catch (const std::exception& e) { thrown = true; }
	assert(thrown);

	binaryTree<int> balanced;
	int sorted[] = { 1, 2, 3, 4, 5, 6, 7 };
	balanced.balanceTree(sorted, 0, 6);
	assert(balanced.returnRoot()->getKey() == 4);

	// the iterative traversals visit every node once
	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	balanced.iterativePreorder();
	balanced.iterativeInorder();
	balanced.iterativePostorder();
	balanced.breadthFirst();
	std::cout.rdbuf(old);
	std::istringstream in(out.str());
	int value, count = 0;
	while (in >> value)
		count++;
	assert(count == 28);
	return 0;
}
