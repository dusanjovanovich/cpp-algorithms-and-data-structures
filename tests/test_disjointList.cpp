// disjointUnion (linked nodes with parent pointers): components, deleting elements, no leaked sentinels.
#include <cassert>
#include <sstream>
#include "disjoint-sets/disjointList.h"

int main() {
	Graph<int, int> graph = Graph<int, int>();
	for (int i = 1; i <= 10; i++)
		graph.insertNode(i);
	graph.insertEdge(1, 2);
	graph.insertEdge(1, 3);
	graph.insertEdge(2, 3);
	graph.insertEdge(2, 4);
	graph.insertEdge(5, 6);
	graph.insertEdge(6, 7);
	graph.insertEdge(8, 9);

	disjointUnion sets(10, &graph);
	sets.FindComponents(50);		// more than there are edges
	assert(sets.Find(1) == sets.Find(4));
	assert(sets.Find(5) == sets.Find(7));
	assert(sets.Find(8) == sets.Find(9));
	assert(sets.Find(1) != sets.Find(5) && sets.Find(10)->data == 10);
	assert(sets.Find(-3)->data == -1 && sets.Find(42)->data == -1);

	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	sets.displayUnified();
	std::string before = out.str();
	sets.deleteElements();
	sets.displayUnified();
	std::cout.rdbuf(old);
	assert(before.find("Component [3]") != std::string::npos);
	assert(before.find("Component [4]") == std::string::npos);

	// the members that are left still find a representative that is not deleted
	for (int i = 1; i <= 10; i++) {
		Node* root = sets.Find(i);
		assert(root->data == -1 || root->parent == root);
	}

	// equal ranks: the first root goes under the second, whose rank grows by one
	Graph<int, int> three = Graph<int, int>();
	for (int i = 1; i <= 3; i++)
		three.insertNode(i);
	disjointUnion tie(3, &three);
	tie.Union(1, 2);
	assert(tie.Find(1)->data == 2 && tie.Find(2)->data == 2);
	tie.Union(2, 3);			// rank 1 against rank 0: 3 goes under 2
	assert(tie.Find(3)->data == 2);
	return 0;
}
