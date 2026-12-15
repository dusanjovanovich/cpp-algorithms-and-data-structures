// staticGraph (the adjacency-matrix graph of labs 0607-0610): edges, deletion and the destructor.
#include <cassert>
#include "../labs/graphs/07-matrix-max-in-degree/staticGraph.h"

int main() {
	staticGraph<int, int> graph(4);
	assert(graph.addNode(0));		// 0 used to mark a deleted node
	assert(graph.addNode(1));
	assert(graph.addNode(2));
	assert(graph.addEdge(0, 1) && graph.addEdge(1, 2) && graph.addEdge(2, 0));
	assert(graph.findEdge(0, 1) == 1 && graph.findEdge(1, 0) == 0 && graph.findEdge(0, 9) == -1);
	assert(graph.findNodeIndex(7) == -1);	// used to read places that hold no node

	assert(graph.deleteNode(1));		// used to fall off the end without a return
	assert(graph.findNodeIndex(1) == -1);
	assert(graph.findEdge(0, 2) == 0 && graph.findEdge(2, 0) == 1);
	assert(!graph.deleteNode(1));
	assert(graph.addNode(5));		// the freed place is used again
	assert(graph.findEdge(5, 0) == 0);
	return 0;
}
