#include "graphs/linkedGraph.h"
#include "graphs/graphAlgorithms.h"
#include "stacks-queues/Queues.h"

int main()
{
	linkedGraph<double, double> graph;
	graph.addNode(33);
	graph.addNode(22);
	graph.addNode(28);
	graph.addNode(29);
	graph.addNode(11);
	graph.addNode(98);
	graph.addNode(82);

	graph.addEdge(33, 22);
	graph.addEdge(33, 28);
	graph.addEdge(33, 29);
	graph.addEdge(22, 28);
	graph.addEdge(28, 11);
	graph.addEdge(11, 29);
	graph.showAll();
	cout << endl;

	graph.breadthTraversal(33);

	cout << endl;

	graph.depthTraversal(33);

	double order[7];
	long count = topologicalSort(graph, order);
	cout << endl << "Topological order:";
	for (long i = 0; i < count; i++)
		cout << " " << order[i];
	cout << endl;

	// an undirected weighted graph: every edge both ways
	linkedGraph<char, int> weighted;
	for (char node = 'A'; node <= 'F'; node++)
		weighted.addNode(node);
	char edges[][2] = { { 'A', 'B' }, { 'A', 'C' }, { 'B', 'C' }, { 'B', 'D' }, { 'C', 'E' }, { 'E', 'D' }, { 'D', 'F' } };
	int weights[] = { 4, 2, 5, 10, 3, 4, 11 };
	for (int i = 0; i < 7; i++) {
		weighted.addEdge(edges[i][0], edges[i][1], weights[i]);
		weighted.addEdge(edges[i][1], edges[i][0], weights[i]);
	}

	char nodes[6], previous[6];
	int distance[6];
	count = dijkstra(weighted, 'A', nodes, distance, previous);
	cout << "Shortest paths from A:";
	for (long i = 0; i < count; i++)
		cout << " " << nodes[i] << "=" << distance[i];
	cout << endl;

	linkedGraph<char, int> primTree, kruskalTree;
	cout << "Prim's tree weighs " << prim(weighted, 'A', primTree) << ", ";
	cout << "Kruskal's " << kruskal(weighted, kruskalTree) << endl;
	primTree.showAll();

    return 0;
}

