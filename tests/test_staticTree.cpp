// staticTree: 0 is a storable key, searches stay inside the array, deletion keeps the order.
#include <cassert>
#include <sstream>
#include "trees/staticTree.h"

std::string inOrderOf(staticTree<int>& tree) {
	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	tree.inOrder(0);
	std::cout.rdbuf(old);
	std::istringstream in(out.str());
	std::string result;
	int value;
	while (in >> value)
		result += std::to_string(value) + ",";
	return result;
}

int main() {
	staticTree<int> tree(31);
	assert(tree.isEmpty() && tree.search(5) == -1);

	int keys[] = { 50, 30, 70, 20, 40, 60, 80, 0, 35, 45 };
	for (int key : keys)
		assert(tree.insert(key));
	assert(tree.search(50) == 0);		// index 0 used to mean "not found"
	assert(tree.search(0) != -1);		// 0 used to mark an empty place
	assert(tree.search(99) == -1);
	assert(inOrderOf(tree) == "0,20,30,35,40,45,50,60,70,80,");

	tree.deleteByCopying(20);		// only a left child
	tree.deleteByCopying(30);		// two children
	tree.deleteByCopying(50);		// the root
	assert(inOrderOf(tree) == "0,35,40,45,60,70,80,");
	assert(tree.search(45) != -1 && tree.search(30) == -1);

	// a path that leaves the array is not followed
	staticTree<int> small(3);
	assert(small.insert(1));
	assert(small.insert(2));
	assert(!small.insert(3));	// would go to index 6: reported, not dropped silently
	assert(small.search(3) == -1 && small.search(2) == 2);
	assert(small.insert(0));	// index 1 is still free
	assert(!small.insert(5));	// full

	staticTree<int> none(0);	// no slots at all
	assert(!none.insert(1) && none.isEmpty());

	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	tree.preOrder(0);
	tree.postOrder(0);
	tree.breadthFirst();
	std::cout.rdbuf(old);
	std::istringstream in(out.str());
	int value, count = 0;
	while (in >> value)
		count++;
	assert(count == 21);			// postOrder and inOrder used to print in preorder
	return 0;
}
