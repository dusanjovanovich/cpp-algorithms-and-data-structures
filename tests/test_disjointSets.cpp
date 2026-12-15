// disjointSet (the plain array version): union by rank, path compression, the edge array's size.
#include <cassert>
#include <sstream>
#include "disjoint-sets/disjointSets.h"

int main() {
	disjointSet sets(6);
	sets.Union(0, 1);
	sets.Union(1, 2);
	sets.Union(3, 4);
	sets.Union(4, 4);
	sets.Union(0, 7);			// out of range: ignored
	assert(sets.Find(0) == sets.Find(2) && sets.Find(3) == sets.Find(4));
	assert(sets.Find(0) != sets.Find(3) && sets.Find(5) == 5);

	// equal ranks: the first root goes under the second, whose rank grows by one
	disjointSet tie(3);
	tie.Union(0, 1);
	assert(tie.Find(0) == 1 && tie.Find(1) == 1);
	tie.Union(1, 2);			// rank 1 against rank 0: 2 goes under 1
	assert(tie.Find(2) == 1);

	Graph<int, int> graph = Graph<int, int>();
	for (int i = 0; i < 4; i++)
		graph.insertNode(i);
	graph.insertEdge(0, 1);
	graph.insertEdge(2, 3);
	graph.insertEdge(3, 0);
	disjointSet components(4);
	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	components.FindComponents(graph, 10);	// the graph used to be copied and the array overrun
	std::cout.rdbuf(old);
	assert(out.str() == "Component [0] = { 0 1 2 3 } \n");
	return 0;
}
