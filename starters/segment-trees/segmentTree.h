// @section includes
// STARTER: a copy of the library header with some parts left for you to write.
// Each "TODO <section>" says what to write; the library header in include/ is a
// solution. Build and run the check with: make check-starter-segment-trees
#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

// @section class
// A segment tree over values[0] to values[n - 1], kept in an array: node k
// covers values[lo] to values[hi], and when lo < hi its halves are node 2k
// (lo to mid) and node 2k + 1 (mid + 1 to hi), with mid = (lo + hi) / 2.
// The root is node 1, over the whole array. Each node holds the sum, the
// minimum or the maximum of its range, chosen when the tree is made.
enum aggregate { SUM, MIN, MAX };

template <typename type>
class segmentTree {
protected:
	type* tree;			// tree[k]: the value of node k, room for 4n nodes
	type* values;
	long n;
	aggregate kind;

	type combine(type a, type b) {
		if (kind == SUM)
			return a + b;
		if (kind == MIN)
			return a < b ? a : b;
		return a > b ? a : b;
	}
public:
	segmentTree(type* newValues, long newN, aggregate newKind = SUM) {
		if (newN < 1)
			throw std::invalid_argument("A segment tree needs at least one value.");
		n = newN;
		kind = newKind;
		values = new type[n];
		for (long i = 0; i < n; i++)
			values[i] = newValues[i];
		tree = new type[4 * n];
		build(1, 0, n - 1);
	}

	segmentTree(const segmentTree<type>&) = delete;	// owns its arrays: no shallow copies
	segmentTree<type>& operator=(const segmentTree<type>&) = delete;

	~segmentTree() {
		delete[] tree;
		delete[] values;
	}

	// @section segtree-build
	// a leaf holds its value; any other node combines its two halves, built first
	type build(long k, long lo, long hi) {
		if (lo == hi)
			return tree[k] = values[lo];
		long mid = (lo + hi) / 2;
		type left = build(2 * k, lo, mid);
		type right = build(2 * k + 1, mid + 1, hi);
		return tree[k] = combine(left, right);
	}

	// @section segtree-query
	// node k covers a to b: outside lo to hi it gives nothing, inside it
	// gives its value whole, and partly inside it asks both halves and
	// combines what they give; returns whether it gave anything
	bool ask(long k, long a, long b, long lo, long hi, type& result) {
		if (b < lo || a > hi)
			return false;
		if (lo <= a && b <= hi) {
			result = tree[k];
			return true;
		}
		long mid = (a + b) / 2;
		type left = type(), right = type();
		bool hasLeft = ask(2 * k, a, mid, lo, hi, left);
		bool hasRight = ask(2 * k + 1, mid + 1, b, lo, hi, right);
		if (hasLeft && hasRight)
			result = combine(left, right);
		else
			result = hasLeft ? left : right;
		return true;
	}

	// the sum, minimum or maximum of values[lo] to values[hi]
	type query(long lo, long hi) {
		if (lo < 0 || hi >= n || lo > hi)
			throw std::out_of_range("The range is not in the array.");
		type result = type();
		ask(1, 0, n - 1, lo, hi, result);
		return result;
	}

	// @section segtree-update
	// the value goes into its leaf, then on the way back up each node on
	// the path is recomputed from its two halves
	void update(long index, type value) {
		// TODO segtree-update: change the value at index (std::out_of_range when it isn't 0 to
		// n - 1), keep values[index] in step, and recompute every node whose range holds index.
		// Hint: from node 1 over 0..n-1 go down the half that holds index to its leaf, set it,
		// and on the way back up each node is combine(tree[2k], tree[2k + 1]). O(log n).
		(void)index;
		(void)value;
	}

	// @section helpers
	long size() {
		return n;
	}

	type value(long i) {
		if (i < 0 || i >= n)
			throw std::out_of_range("No value at that index.");
		return values[i];
	}

	// the value of node k; only the nodes the ranges reach are set
	type node(long k) {
		if (k < 1 || k >= 4 * n)
			throw std::out_of_range("No node with that number.");
		return tree[k];
	}

	// node k and its range, then its halves under it
	void printNode(long k, long lo, long hi, int indent) {
		for (int i = 0; i < indent; i++)
			cout << "  ";
		cout << k << " [" << lo << ".." << hi << "] " << tree[k] << endl;
		if (lo == hi)
			return;
		long mid = (lo + hi) / 2;
		printNode(2 * k, lo, mid, indent + 1);
		printNode(2 * k + 1, mid + 1, hi, indent + 1);
	}

	void print() {
		printNode(1, 0, n - 1, 0);
	}
};
