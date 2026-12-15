// The graph under the disjoint sets: edges, deleting nodes and the edges into them, random picks.
#include <cassert>
#include "disjoint-sets/graphImplementation.h"

int main() {
	Graph<int, int> graph = Graph<int, int>();
	for (int i = 1; i <= 4; i++)
		graph.insertNode(i);
	assert(graph.insertEdge(1, 2) && graph.insertEdge(1, 3) && graph.insertEdge(3, 2));
	assert(graph.insertEdge(4, 2) && graph.insertEdge(4, 1));
	assert(!graph.insertEdge(1, 9));
	assert(graph.findEdge(1, 3) != nullptr && graph.findEdge(3, 1) == nullptr);	// used an undeclared type

	// 2 is the head of 4's and 3's edge lists: those used to be left dangling
	assert(graph.deleteNode(2));
	assert(graph.findEdge(1, 2) == nullptr && graph.findEdge(4, 1) != nullptr);
	assert(graph.findEdge(1, 3) != nullptr);
	assert(!graph.deleteNode(2));

	for (int i = 0; i < 50; i++) {
		int value = graph.returnRandomElement();
		assert(value == 1 || value == 3 || value == 4);
	}

	// the index follows deletions: every random pick is a live node, every live node gets picked
	Graph<int, int> many;
	for (int i = 0; i < 100; i++)
		many.insertNode(i);
	for (int i = 0; i < 100; i += 2)
		assert(many.deleteNode(i));
	bool picked[100] = { false };
	for (int i = 0; i < 5000; i++) {
		linkedNode<int, int>* node = many.returnRandomNode();
		assert(node->node % 2 == 1 && many.findNode(node->node) == node);
		picked[node->node] = true;
	}
	for (int i = 1; i < 100; i += 2)
		assert(picked[i]);

	// a large graph built through the index: O(1) per node and per edge
	Graph<int, int> large;
	const int n = 200000;
	for (int i = 0; i < n; i++)
		large.insertNode(i);
	for (int i = 0; i < n; i++)
		assert(large.insertEdge(large.returnRandomNode(), large.returnRandomNode()));
	assert(large.nodeNumber == n);
	assert(!large.insertEdge((linkedNode<int, int>*)nullptr, large.returnRandomNode()));

	Graph<int, int> empty;
	bool thrown = false;
	try { empty.returnRandomElement(); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);
	return 0;		// the destructor frees nodes and edges
}
