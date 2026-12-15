// linkedGraph: nodes, weighted edges, deletion, traversals and the topological order.
#include <cassert>
#include <sstream>
#include "graphs/linkedGraph.h"

int main() {
	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());

	linkedGraph<int, double> graph;
	for (int i = 1; i <= 5; i++)
		assert(graph.addNode(i));
	assert(graph.addEdge(1, 2, 1.5));
	assert(graph.addEdge(1, 3));		// the weight is optional
	assert(graph.addEdge(2, 4));
	assert(graph.addEdge(3, 4));
	assert(graph.addEdge(4, 5));
	assert(!graph.addEdge(1, 9));
	assert(graph.findEdge(1, 2)->weightOf == 1.5);
	assert(graph.findEdge(1, 3)->weightOf == 0);	// used to be uninitialised
	assert(graph.findEdge(2, 1) == nullptr);

	assert(graph.breadthTraversal(1) == 5);
	assert(graph.depthTraversal(4) == 2);
	assert(graph.topologicalTraversal() == 5);	// a DAG: every node gets ordered

	assert(graph.deleteEdge(4, 5) && !graph.deleteEdge(4, 5));
	assert(graph.deleteNode(4));		// a node in the middle of the list: used to return false
	assert(!graph.deleteNode(42));		// not in the graph: used to dereference null
	assert(graph.findNode(4) == nullptr && graph.findEdge(2, 4) == nullptr);
	assert(graph.deleteNode(5));		// the first node of the list
	assert(graph.breadthTraversal(1) == 3);

	linkedGraph<int, int> cycle;
	cycle.addNode(1);
	cycle.addNode(2);
	cycle.addNode(3);
	cycle.addEdge(1, 2);
	cycle.addEdge(2, 3);
	cycle.addEdge(3, 2);
	assert(cycle.topologicalTraversal() == 1);	// fewer than 3: there is a cycle

	std::cout.rdbuf(old);
	return 0;		// the destructor frees the remaining nodes and edges
}
