// Prim: the min-heap, the tree it builds and the child <-- parent listing.
#include <cassert>
#include "spanning-trees/primAlgorithm.h"
#include "capture.h"

int main() {
	MinHeap* heap = createMinHeap(4);
	int keys[] = { 7, 3, 9, 5 };
	for (int v = 0; v < 4; v++) {
		heap->array[v] = newMinHeapNode(v, keys[v]);
		heap->pos[v] = v;
	}
	heap->size = 4;
	for (int i = 1; i >= 0; i--)
		minHeapify(heap, i);
	decreaseKey(heap, 2, 1);
	MinHeapNode* first = extractMin(heap);
	assert(first->v == 2 && first->key == 1);
	assert(!isInMinHeap(heap, 2) && isInMinHeap(heap, 1));
	free(first);
	destroyMinHeap(heap);

	Graph* graph = createGraph(5);
	addEdge(graph, 0, 1, 7);
	addEdge(graph, 0, 2, 3);
	addEdge(graph, 1, 2, 1);
	addEdge(graph, 1, 3, 6);
	addEdge(graph, 2, 3, 8);
	addEdge(graph, 3, 4, 2);
	addEdge(graph, 2, 4, 9);
	addEdge(graph, 0, 4, 4);

	std::string printed = capturePrintf([&] { mstConstructPrim(graph, true); });
	// the child comes first: the listing used to print parent <-- child
	assert(printed == "Minimal spanning tree :: child <-- parent\n"
		"1 <-- 2\n2 <-- 0\n3 <-- 4\n4 <-- 0\n");
	destroyGraph(graph);
	return 0;
}
