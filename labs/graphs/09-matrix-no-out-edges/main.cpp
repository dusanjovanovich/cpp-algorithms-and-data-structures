#include "staticGraph.h"

int main()
{
	staticGraph<double, double> graphLinked(10);
	graphLinked.addNode(1);
	graphLinked.addNode(2);
	graphLinked.addNode(3);
	graphLinked.addNode(4);
	graphLinked.addEdge(1, 2);
	graphLinked.addEdge(3, 4);
	graphLinked.addEdge(3, 2);
	graphLinked.addEdge(1, 3);
	graphLinked.addEdge(3, 3);

	graphLinked.showAll();
	cout << endl;
	graphLinked.showMatrix();

	graphLinked.nodeOutputZero();

	return 0;
}

