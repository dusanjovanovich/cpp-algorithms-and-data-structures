// graphAlgorithms: the cases Graphed's engine tests compute by hand, with the same inputs
// and the same results (packages/engine/src/algorithms/graph/*.test.ts and the graph presets).
//
// Graphed visits a node's neighbours in label order; these graphs visit them in the order
// the edges were added. In every graph below the two agree, except where a comment says
// the difference can't change the result.
#include <cassert>
#include <algorithm>
#include <random>
#include <vector>
#include <string>
#include "graphs/graphAlgorithms.h"
#include "graphOf.h"

typedef linkedGraph<char, int> graph;

const char* undirectedCycle = "A-B A-C B-D C-D D-E";
const char* directedGraph = "A-B A-C B-D D-B C-E";
const char* loopsAndParallels = "A-B A-B B-B B-C D-E";

std::string bfsFrom(const char* spec, bool directed, char start) {
	graph g;
	graphOf(g, spec, directed);
	char order[16];
	return labels(order, bfs(g, start, order));
}

std::string dfsFrom(const char* spec, bool directed, char start) {
	graph g;
	graphOf(g, spec, directed);
	char order[16];
	return labels(order, dfs(g, start, order));
}

std::string topoOf(const char* spec) {
	graph g;
	graphOf(g, spec, true);
	char order[16];
	return labels(order, topologicalSort(g, order));
}

void testTraversals() {
	assert(bfsFrom(undirectedCycle, false, 'A') == "ABCDE");
	assert(bfsFrom(directedGraph, true, 'A') == "ABCDE");
	assert(bfsFrom(loopsAndParallels, false, 'A') == "ABC");
	assert(bfsFrom(undirectedCycle, false, 'Z') == "");

	assert(dfsFrom(undirectedCycle, false, 'A') == "ABDCE");
	assert(dfsFrom(directedGraph, true, 'A') == "ABDCE");
	assert(dfsFrom(loopsAndParallels, false, 'A') == "ABC");
	assert(dfsFrom("A-B B-C", false, 'C') == "CBA");
	assert(dfsFrom(undirectedCycle, false, 'Z') == "");
}

void testTopologicalSort() {
	assert(topoOf("A-B A-C B-D C-D D-E C-F") == "ABCDFE");		// the dag preset
	assert(topoOf("A-B B-C C-B C-D E") == "AE");				// B, C on a cycle, D behind it
	assert(topoOf("A-B A-B B-C C-C") == "AB");					// a loop keeps C out
}

void testDijkstra() {
	char order[16], previous[16];
	int distance[16];

	graph weighted;		// the weighted preset
	graphOf(weighted, "A-B:4 A-C:2 B-C:5 B-D:10 C-E:3 E-D:4 D-F:11");
	long count = dijkstra(weighted, 'A', order, distance, previous);
	assert(labels(order, count) == "ACBEDF");
	int weightedDistances[] = { 0, 2, 4, 5, 9, 20 };
	for (long i = 0; i < count; i++)
		assert(distance[i] == weightedDistances[i]);
	assert(labels(previous, count) == "AAACED");

	// the weighted-directed preset. E's edges are E->D, E->C here, C before D in
	// Graphed: both are settled before E, so the order can't matter
	graph directed;
	graphOf(directed, "A-B:4 A-C:2 C-B:1 B-D:5 C-E:8 E-D:2 D-F:3 E-C:6", true);
	count = dijkstra(directed, 'A', order, distance, previous);
	assert(labels(order, count) == "ACBDEF");
	int directedDistances[] = { 0, 2, 3, 8, 10, 11 };
	for (long i = 0; i < count; i++)
		assert(distance[i] == directedDistances[i]);
	assert(labels(previous, count) == "AACBCD");

	// a loop, a heavier and a lighter parallel edge, a tie (C and D at 2) and an island
	graph ties;
	graphOf(ties, "A-B:5 A-B:1 B-B:2 A-C:2 B-D:1 C-D:0 E");
	count = dijkstra(ties, 'A', order, distance, previous);
	assert(labels(order, count) == "ABCD");		// C was queued first, so it goes first
	int tieDistances[] = { 0, 1, 2, 2 };
	for (long i = 0; i < count; i++)
		assert(distance[i] == tieDistances[i]);
	assert(labels(previous, count) == "AAAB");

	assert(dijkstra(ties, 'Z', order, distance, previous) == 0);
}

// the tree's nodes in the order they were added, and its edges counted once
std::string nodesOf(graph& tree) {
	std::string result;
	for (linkedNode<char, int>* node = tree.firstNode(); node != nullptr; node = node->next)
		result += node->node;
	return result;
}

long edgesOf(graph& tree) {
	long count = 0;
	for (linkedNode<char, int>* node = tree.firstNode(); node != nullptr; node = node->next)
		for (Edge<char, int>* edge = node->adj; edge != nullptr; edge = edge->link)
			count++;
	return count / 2;
}

bool hasEdge(graph& tree, char a, char b, int weight) {
	Edge<char, int>* there = tree.findEdge(a, b);
	Edge<char, int>* back = tree.findEdge(b, a);
	return there != nullptr && back != nullptr && there->weightOf == weight && back->weightOf == weight;
}

void testPrim() {
	graph weighted;
	graphOf(weighted, "A-B:4 A-C:2 B-C:5 B-D:10 C-E:3 E-D:4 D-F:11");
	graph tree;
	assert(prim(weighted, 'A', tree) == 24);
	assert(nodesOf(tree) == "ACEBDF");			// the order they joined
	assert(edgesOf(tree) == 5);
	assert(hasEdge(tree, 'A', 'C', 2) && hasEdge(tree, 'C', 'E', 3) && hasEdge(tree, 'A', 'B', 4));
	assert(hasEdge(tree, 'E', 'D', 4) && hasEdge(tree, 'D', 'F', 11));

	// parallel A-B edges, a loop, a three-way tie and a second component. C's edges are
	// C-B, C-A here, A before B in Graphed: both are in the tree when C joins
	graph parts;
	graphOf(parts, "A-B:3 A-B:1 B-B:2 B-C:1 A-C:1 D-E:5");
	graph partTree;
	assert(prim(parts, 'A', partTree) == 2);
	assert(nodesOf(partTree) == "ABC");			// it stays in A's component
	assert(hasEdge(partTree, 'A', 'B', 1) && hasEdge(partTree, 'A', 'C', 1));
	assert(edgesOf(partTree) == 2);
}

void testKruskal() {
	graph weighted;
	graphOf(weighted, "A-B:4 A-C:2 B-C:5 B-D:10 C-E:3 E-D:4 D-F:11");
	graph tree;
	assert(kruskal(weighted, tree) == 24);
	assert(nodesOf(tree) == "ABCDEF");
	assert(edgesOf(tree) == 5);
	assert(hasEdge(tree, 'A', 'C', 2) && hasEdge(tree, 'C', 'E', 3) && hasEdge(tree, 'A', 'B', 4));
	assert(hasEdge(tree, 'E', 'D', 4) && hasEdge(tree, 'D', 'F', 11));

	// The same forest weight and size as Graphed: A-B:1 and D-E:5, a forest of two trees.
	// The third edge differs on a tie: Graphed breaks equal weights by the order the edges
	// were added (A-B:1, B-C:1, A-C:1) and keeps B-C; this graph has no global edge order,
	// it takes them by their first end in the node list (A-B:1, A-C:1, B-C:1) and keeps A-C.
	graph parts;
	graphOf(parts, "A-B:3 A-B:1 B-B:2 B-C:1 A-C:1 D-E:5");
	graph forest;
	assert(kruskal(parts, forest) == 7);
	assert(edgesOf(forest) == 3);				// 5 nodes, 2 trees
	assert(hasEdge(forest, 'A', 'B', 1) && hasEdge(forest, 'A', 'C', 1) && hasEdge(forest, 'D', 'E', 5));
	assert(forest.findEdge('B', 'B') == nullptr);
}

// Kruskal's edge sort: a merge sort that must match std::stable_sort, ties in their order.
void testEdgeSort() {
	std::mt19937 random(7);
	for (int round = 0; round < 50; round++) {
		long m = random() % 300;
		std::vector<Edge<char, int>> store(m > 0 ? m : 1);
		std::vector<Edge<char, int>*> edges(m > 0 ? m : 1);
		std::vector<long> from(m > 0 ? m : 1);
		for (long i = 0; i < m; i++) {
			store[i].weightOf = random() % 8;	// few weights: many ties
			edges[i] = &store[i];
			from[i] = i;					// the input position, to check the tie order
		}
		std::vector<long> expected(from.begin(), from.begin() + m);
		std::stable_sort(expected.begin(), expected.end(),
			[&](long a, long b) { return store[a].weightOf < store[b].weightOf; });
		sortEdgesByWeight(from.data(), edges.data(), m);
		for (long i = 0; i < m; i++) {
			assert(from[i] == expected[i]);
			assert(edges[i] == &store[expected[i]]);
		}
	}
}

// Random undirected graphs (fixed seed): Dijkstra leaves no edge that would shorten a path,
// and Prim from every component adds up to Kruskal's forest.
void testRandomGraphs() {
	std::mt19937 random(2017);
	for (int round = 0; round < 200; round++) {
		int n = 1 + random() % 10;
		graph g;
		for (int i = 0; i < n; i++)
			g.addNode('A' + i);
		int m = random() % 20;
		for (int i = 0; i < m; i++) {
			char a = 'A' + random() % n;
			char b = 'A' + random() % n;
			int weight = random() % 10;
			g.addEdge(a, b, weight);
			if (a != b)
				g.addEdge(b, a, weight);
		}

		char order[16], previous[16];
		int distance[16];
		long count = dijkstra(g, 'A', order, distance, previous);
		int dist[16];
		for (int i = 0; i < 16; i++)
			dist[i] = -1;
		for (long i = 0; i < count; i++) {
			dist[order[i] - 'A'] = distance[i];
			assert(i == 0 || distance[i - 1] <= distance[i]);		// settled nearest first
		}
		assert(count == bfs(g, 'A', order));						// every reachable node
		for (linkedNode<char, int>* node = g.firstNode(); node != nullptr; node = node->next)
			for (Edge<char, int>* edge = node->adj; edge != nullptr; edge = edge->link)
				if (dist[node->node - 'A'] >= 0)
					assert(dist[edge->destination->node - 'A'] <= dist[node->node - 'A'] + edge->weightOf);

		graph forest;
		int kruskalTotal = kruskal(g, forest);
		int primTotal = 0;
		bool spanned[16] = { false };
		long trees = 0;
		for (int i = 0; i < n; i++) {
			if (spanned[i])
				continue;
			graph tree;
			primTotal += prim(g, (char)('A' + i), tree);
			for (linkedNode<char, int>* node = tree.firstNode(); node != nullptr; node = node->next)
				spanned[node->node - 'A'] = true;
			trees++;
		}
		assert(primTotal == kruskalTotal);
		assert(edgesOf(forest) == n - trees);
	}
}

int main() {
	testTraversals();
	testTopologicalSort();
	testDijkstra();
	testPrim();
	testKruskal();
	testEdgeSort();
	testRandomGraphs();
	return 0;
}
