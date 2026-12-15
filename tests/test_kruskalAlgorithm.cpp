// Kruskal: the comparator orders by weight, the tree stops at V-1 edges, memory is freed.
#include <cassert>
#include "spanning-trees/kruskalAlgorithm.h"
#include "capture.h"

int main() {
	Edge light = { 0, 1, 1 }, heavy = { 0, 1, 9 };
	assert(myComp(&light, &heavy) < 0);	// used to return 0 here, which qsort reads as equal
	assert(myComp(&heavy, &light) > 0 && myComp(&light, &light) == 0);

	GraphK* graph = createGraphK(5, 8);
	int edges[8][3] = { { 0, 1, 7 }, { 0, 2, 3 }, { 1, 2, 1 }, { 1, 3, 6 },
		{ 2, 3, 8 }, { 3, 4, 2 }, { 2, 4, 9 }, { 0, 4, 4 } };
	for (int i = 0; i < 8; i++) {
		graph->edge[i].src = edges[i][0];
		graph->edge[i].dest = edges[i][1];
		graph->edge[i].weight = edges[i][2];
	}
	assert(edgeExistsInGraph(4, 3, graph) && !edgeExistsInGraph(1, 4, graph));

	std::string printed = capturePrintf([&] { mstConstructKruskal(graph, 8, true); });
	assert(printed == "Minimal spanning tree :: src -- dst == weight\n"
		"1 -- 2 == 1\n3 -- 4 == 2\n0 -- 2 == 3\n0 -- 4 == 4\n");

	// a fresh graph's edges start at zero instead of garbage
	GraphK* empty = createGraphK(3, 2);
	assert(empty->edge[1].src == 0 && empty->edge[1].weight == 0);

	destroyGraphK(graph);
	destroyGraphK(empty);
	return 0;
}
