#include "trees/binaryTree.h"
#include "trees/staticTree.h"
#include "trees/heapTree.h"
#include "trees/avlTree.h"
#include "trees/redBlackTree.h"
#include "trees/treeAlgorithms.h"

int main()
{
	staticTree<double> binTree(100);
	binTree.insert(33);
	binTree.insert(11);
	binTree.insert(40);
	binTree.insert(66);
	binTree.insert(8);
	binTree.insert(1);
	binTree.insert(22);
	binTree.insert(18);
	binTree.insert(100);
	binTree.insert(72);

	binTree.preOrder(0);
	binTree.deleteByCopying(33);
	binTree.preOrder(0);

	// the same keys in the balanced trees, printed level by level
	int keys[] = { 33, 11, 40, 66, 8, 1, 22, 18, 100, 72 };
	avlTree<int> avl;
	redBlackTree<int> redBlack;
	for (int key : keys) {
		avl.insert(key);
		redBlack.insert(key);
	}

	int order[10];
	long count = levelOrder(avl, order);
	cout << "AVL tree:";
	for (long i = 0; i < count; i++)
		cout << " " << order[i];
	cout << endl;

	count = levelOrder(redBlack, order);
	cout << "Red-black tree:";
	for (long i = 0; i < count; i++)
		cout << " " << order[i];
	cout << endl;

    return 0;
}