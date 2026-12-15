// disjointUnion (forest of parent and rank arrays): node values larger than the node count,
// the same interface as the list version, deleting elements.
#include <cassert>
#include <sstream>
#include "disjoint-sets/disjointTree.h"

int main() {
	Graph<int, int> graph = Graph<int, int>();
	int values[] = { 10, 20, 30, 40, 50, 1000 };	// values used to be indexes into arrays of 6
	for (int value : values)
		graph.insertNode(value);
	graph.insertEdge(10, 20);
	graph.insertEdge(20, 30);
	graph.insertEdge(40, 50);
	graph.insertEdge(50, 40);

	disjointUnion sets(6, &graph);
	sets.FindComponents(100);		// more than there are edges: used to read past the edge array
	assert(sets.Find(10) == sets.Find(30));
	assert(sets.Find(40) == sets.Find(50));
	assert(sets.Find(10) != sets.Find(40));
	assert(sets.Find(1000) == 1000);
	assert(sets.Find(-1) == -2 && sets.Find(5000) == -2);

	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	sets.displayUnified();
	sets.deleteElements();		// a representative must not pick itself as the new one
	sets.displayUnified();
	std::cout.rdbuf(old);
	assert(out.str().find("Component [2]") != std::string::npos);

	// the plain interface: elements 0..n-1
	disjointUnion small(4);
	small.Union(0, 1);
	small.Union(2, 3);
	small.Union(1, 3);
	assert(small.Find(0) == small.Find(2));
	small.Union(0, 9);			// out of range: ignored

	// equal ranks: the first root goes under the second, whose rank grows by one
	disjointUnion tie(3);
	tie.Union(0, 1);
	assert(tie.Find(0) == 1 && tie.Find(1) == 1);
	tie.Union(1, 2);			// rank 1 against rank 0: 2 goes under 1
	assert(tie.Find(2) == 1);

	// as Graphed's union case: {0,1} joined, then 2-3 (a tie), 4-1 (a lower rank), 0-1 (one set)
	disjointUnion graphed(5);
	graphed.Union(0, 1);
	graphed.Union(2, 3);
	graphed.Union(4, 1);
	graphed.Union(0, 1);
	assert(graphed.Find(0) == 1 && graphed.Find(4) == 1);
	assert(graphed.Find(2) == 3 && graphed.Find(3) == 3);
	return 0;
}
