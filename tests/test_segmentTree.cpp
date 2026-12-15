// segmentTree: the node values and answers Graphed shows for its cases and presets
// (node k over lo..hi, halves 2k and 2k + 1 split at (lo + hi) / 2), and random
// queries and updates against the plain array.
#include <cassert>
#include <map>
#include <random>
#include <vector>
#include "segment-trees/segmentTree.h"

typedef std::map<long, int> nodes;

// the value of every node the ranges reach, by node number
void collect(segmentTree<int>& tree, long k, long lo, long hi, nodes& out) {
	out[k] = tree.node(k);
	if (lo == hi)
		return;
	long mid = (lo + hi) / 2;
	collect(tree, 2 * k, lo, mid, out);
	collect(tree, 2 * k + 1, mid + 1, hi, out);
}

nodes nodesOf(segmentTree<int>& tree) {
	nodes out;
	collect(tree, 1, 0, tree.size() - 1, out);
	return out;
}

int plainRange(const std::vector<int>& values, aggregate kind, long lo, long hi) {
	int result = values[lo];
	for (long i = lo + 1; i <= hi; i++)
		if (kind == SUM)
			result += values[i];
		else if (kind == MIN)
			result = values[i] < result ? values[i] : result;
		else
			result = values[i] > result ? values[i] : result;
	return result;
}

void graphedCases() {
	int four[] = { 5, 8, 6, 3 };
	segmentTree<int> sums(four, 4, SUM);
	assert(nodesOf(sums) == nodes({ { 1, 22 }, { 2, 13 }, { 3, 9 }, { 4, 5 }, { 5, 8 }, { 6, 6 }, { 7, 3 } }));

	int six[] = { 5, 8, 6, 3, 2, 7 };
	segmentTree<int> tree(six, 6);
	assert(nodesOf(tree) == nodes({ { 1, 31 }, { 2, 19 }, { 3, 12 }, { 4, 13 }, { 5, 6 }, { 6, 5 }, { 7, 7 }, { 8, 5 }, { 9, 8 }, { 12, 3 }, { 13, 2 } }));
	assert(tree.query(1, 4) == 19 && tree.query(0, 5) == 31 && tree.query(2, 2) == 6);
	tree.update(3, 10);		// the leaf over 3, then 3..4, 3..5 and the root
	assert(nodesOf(tree) == nodes({ { 1, 38 }, { 2, 19 }, { 3, 19 }, { 4, 13 }, { 5, 6 }, { 6, 12 }, { 7, 7 }, { 8, 5 }, { 9, 8 }, { 12, 10 }, { 13, 2 } }));
	assert(tree.value(3) == 10 && tree.query(1, 4) == 26);

	int mins[] = { 4, 9, 1, 7, 3 };
	segmentTree<int> low(mins, 5, MIN);
	assert(nodesOf(low) == nodes({ { 1, 1 }, { 2, 1 }, { 3, 3 }, { 4, 4 }, { 5, 1 }, { 6, 7 }, { 7, 3 }, { 8, 4 }, { 9, 9 } }));
	assert(low.query(3, 4) == 3 && low.query(0, 4) == 1);
	low.update(2, 8);
	assert(nodesOf(low) == nodes({ { 1, 3 }, { 2, 4 }, { 3, 3 }, { 4, 4 }, { 5, 8 }, { 6, 7 }, { 7, 3 }, { 8, 4 }, { 9, 9 } }));

	int twelve[] = { 5, 8, 6, 3, 2, 7, 2, 6, 4, 1, 9, 5 };
	segmentTree<int> big(twelve, 12);
	assert(nodesOf(big) == nodes({ { 1, 58 }, { 2, 31 }, { 3, 27 }, { 4, 19 }, { 5, 12 }, { 6, 12 }, { 7, 15 }, { 8, 13 }, { 9, 6 },
		{ 10, 5 }, { 11, 7 }, { 12, 8 }, { 13, 4 }, { 14, 10 }, { 15, 5 }, { 16, 5 }, { 17, 8 }, { 20, 3 }, { 21, 2 }, { 24, 2 },
		{ 25, 6 }, { 28, 1 }, { 29, 9 } }));
	assert(big.query(2, 9) == 31);

	int peaks[] = { 12, 40, 7, 33, 21, 18, 50, 9, 27, 14, 36, 3, 45, 8, 30, 11 };
	segmentTree<int> high(peaks, 16, MAX);
	nodes expected = { { 1, 50 }, { 2, 50 }, { 3, 45 }, { 4, 40 }, { 5, 50 }, { 6, 36 }, { 7, 45 }, { 8, 40 }, { 9, 33 }, { 10, 21 },
		{ 11, 50 }, { 12, 27 }, { 13, 36 }, { 14, 45 }, { 15, 30 } };
	for (long k = 16; k < 32; k++)
		expected[k] = peaks[k - 16];		// a full tree: the leaves are nodes 16 to 31, in order
	assert(nodesOf(high) == expected);
	assert(high.query(7, 12) == 45);
	high.update(6, 1);
	assert(high.node(1) == 45 && high.node(2) == 40 && high.node(5) == 21 && high.node(11) == 9 && high.node(22) == 1);

	int one[] = { 42 };
	segmentTree<int> single(one, 1);
	assert(single.query(0, 0) == 42 && nodesOf(single) == nodes({ { 1, 42 } }));

	bool thrown = false;
	try { tree.query(3, 6); }
	catch (const std::out_of_range&) { thrown = true; }
	assert(thrown);
	thrown = false;
	try { tree.query(4, 3); }
	catch (const std::out_of_range&) { thrown = true; }
	assert(thrown);
}

// every node holds the answer for its own range
void checkNodes(segmentTree<int>& tree, const std::vector<int>& values, aggregate kind, long k, long lo, long hi) {
	assert(tree.node(k) == plainRange(values, kind, lo, hi));
	if (lo == hi)
		return;
	long mid = (lo + hi) / 2;
	checkNodes(tree, values, kind, 2 * k, lo, mid);
	checkNodes(tree, values, kind, 2 * k + 1, mid + 1, hi);
}

void randomRuns() {
	std::mt19937 random(2017);
	aggregate kinds[] = { SUM, MIN, MAX };
	for (int run = 0; run < 60; run++) {
		aggregate kind = kinds[run % 3];
		std::vector<int> values(1 + random() % 16);
		for (int& value : values)
			value = (int)(random() % 1999) - 999;
		segmentTree<int> tree(values.data(), (long)values.size(), kind);
		for (int step = 0; step < 200; step++) {
			long n = (long)values.size();
			if (random() % 3 == 0) {
				long index = (long)(random() % n);
				int value = (int)(random() % 1999) - 999;
				values[index] = value;
				tree.update(index, value);
			}
			long lo = (long)(random() % n);
			long hi = lo + (long)(random() % (n - lo));
			assert(tree.query(lo, hi) == plainRange(values, kind, lo, hi));
		}
		checkNodes(tree, values, kind, 1, 0, (long)values.size() - 1);
		for (long i = 0; i < (long)values.size(); i++)
			assert(tree.value(i) == values[i]);
	}
}

int main() {
	graphedCases();
	randomRuns();
	return 0;
}
