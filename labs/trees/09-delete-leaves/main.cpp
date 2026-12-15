#include "binaryTree.h"

int main()
{
	binaryTree<int> tree;
	tree.insert(33);
	tree.insert(11);
	tree.insert(55);
	tree.insert(44);
	tree.insert(22);
	tree.insert(26);
	tree.insert(88);
	tree.insert(99);
	tree.insert(12);
	tree.insert(14);
	tree.insert(44);
	tree.insert(22);
	tree.insert(26);
	tree.insert(88);
	tree.insert(123);
	tree.insert(123);
	tree.insert(123);

	tree.inOrder(tree.returnRoot());

	tree.deleteAllLeaves(tree.returnRoot());
	cout << endl << endl << endl;
	tree.inOrder(tree.returnRoot());

	return 0;
}

