// main.cpp : segment trees over a small array, queried and updated.
//

#include "segment-trees/segmentTree.h"

int main()
{
	int values[] = { 5, 8, 6, 3, 2, 7 };
	segmentTree<int> sums(values, 6, SUM);
	cout << "Sums of 5 8 6 3 2 7:" << endl;
	sums.print();
	cout << "sum of 1..4: " << sums.query(1, 4) << endl;
	cout << "sum of 0..5: " << sums.query(0, 5) << endl;

	sums.update(3, 10);
	cout << endl << "After values[3] = 10:" << endl;
	sums.print();
	cout << "sum of 1..4: " << sums.query(1, 4) << endl;

	int other[] = { 4, 9, 1, 7, 3 };
	segmentTree<int> mins(other, 5, MIN);
	segmentTree<int> maxes(other, 5, MAX);
	cout << endl << "4 9 1 7 3: min of 3..4 is " << mins.query(3, 4) << ", max of 0..2 is " << maxes.query(0, 2) << endl;
	return 0;
}
