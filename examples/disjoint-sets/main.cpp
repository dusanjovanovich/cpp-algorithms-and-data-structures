#include <chrono>
#include "disjoint-sets/disjointTree.h"
//#include "disjoint-sets/disjointList.h"	// the linked version: Find is O(n), fine up to a few thousand nodes

// seconds since start
static double secondsSince(std::chrono::steady_clock::time_point start) {
	return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

int main()
{
	Graph<int, int> graph = Graph<int, int>();
	graph.insertNode(1);
	graph.insertNode(2);
	graph.insertNode(3);
	graph.insertNode(4);
	graph.insertNode(5);
	graph.insertNode(6);
	graph.insertNode(7);
	graph.insertNode(8);
	graph.insertNode(9);
	graph.insertNode(10);

	graph.insertEdge(1, 2);
	graph.insertEdge(1, 3);
	graph.insertEdge(2, 3);
	graph.insertEdge(2, 4);

	graph.insertEdge(5, 6);
	graph.insertEdge(6, 7);

	graph.insertEdge(8, 9);

	graph.displayGraph();
	disjointUnion disjoint(10, &graph);
	disjoint.FindComponents(7);
	cout << endl;
	disjoint.displayUnified();
	cout << endl;


	//////////////////////////////////////

	cout << endl;

	std::uniform_int_distribution<int> uni(1, 10000);

	for (int nodeNumber = 10; nodeNumber <= 1000000; nodeNumber *= 10) {
		auto started = std::chrono::steady_clock::now();
		Graph<int, int> _graph = Graph<int, int>();

		for (int i = 0; i < nodeNumber; i++)
			if (_graph.insertNode(uni(rng)))
				continue;
			else
				--i;

		// random ends through the graph's index: O(1) per edge instead of two list walks
		for (int i = 0; i < nodeNumber; i++)
			_graph.insertEdge(_graph.returnRandomNode(), _graph.returnRandomNode());
		double built = secondsSince(started);

		_graph.displayGraph();

		started = std::chrono::steady_clock::now();
		disjointUnion dSet(nodeNumber, &_graph);
		dSet.FindComponents(nodeNumber);
		double found = secondsSince(started);

		dSet.displayUnified();

		started = std::chrono::steady_clock::now();
		dSet.deleteElements();
		//dSet.deleteDegradation();
		double deleted = secondsSince(started);

		cout << endl;

		dSet.displayUnified();

		cout << endl;
		cerr << nodeNumber << " nodes: graph built in " << built << " s, components in " << found
			<< " s, 20% deleted in " << deleted << " s" << endl;
	}

    return 0;
}

