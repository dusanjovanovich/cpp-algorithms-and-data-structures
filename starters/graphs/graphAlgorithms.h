// @section helpers
// STARTER: a copy of the library header with some parts left for you to write.
// Each "TODO <section>" says what to write; the library header in include/ is a
// solution. Build and run the check with: make check-starter-graphs
#pragma once
#include "graphs/linkedGraph.h"
#include "stacks-queues/Queues.h"
using namespace std;

// Algorithms over linkedGraph, kept apart from the class like the STL keeps its algorithms
// apart from its containers. They only use the graph's public interface: firstNode(), the
// node and edge lists, findNode() and numberOfNodes().
//
// Every node's neighbours are visited in the order of its edge list, which is the order
// the edges were added in. A node's status is the algorithms' scratch space: a mark in the
// traversals, the node's index into the arrays in the weighted ones.
//
// prim and kruskal work on an undirected graph, stored as a directed one with every edge
// in both directions: addEdge(a, b, w) and addEdge(b, a, w). A loop a-a is stored once.

// Numbers the nodes 0, 1, 2, ... in list order: nodes[i] is node i and node i's status is i.
template <typename type, typename weight>
long indexNodes(linkedGraph<type, weight>& graph, linkedNode<type, weight>* nodes[]) {
	long count = 0;
	linkedNode<type, weight>* node = graph.firstNode();
	while (node != nullptr) {
		node->status = count;
		nodes[count++] = node;
		node = node->next;
	}
	return count;
}

// @section bfs
// Breadth-first search: writes the nodes reachable from start into order[], nearest first,
// and returns how many there are. A node is marked when it is queued, so it is queued once.
template <typename type, typename weight>
long bfs(linkedGraph<type, weight>& graph, type start, type order[]) {
	long count = 0;
	linkedNode<type, weight>* node = graph.firstNode();
	while (node != nullptr) {
		node->status = 0;	// 0: not seen yet, 1: seen
		node = node->next;
	}

	node = graph.findNode(start);
	if (node == nullptr)
		return 0;

	Queue<linkedNode<type, weight>*> queue(graph.numberOfNodes());
	queue.enqueue(node);
	node->status = 1;
	while (!queue.isEmpty()) {
		node = queue.dequeue();
		order[count++] = node->node;

		Edge<type, weight>* edge = node->adj;
		while (edge != nullptr) {
			if (edge->destination->status == 0) {
				edge->destination->status = 1;
				queue.enqueue(edge->destination);
			}
			edge = edge->link;
		}
	}
	return count;
}

// @section dfs
// Depth-first search: goes as deep as it can along the first unseen neighbour, then backs
// up. Writes the nodes reachable from start into order[] as they are first visited
// (preorder) and returns how many there are.
template <typename type, typename weight>
long dfs(linkedGraph<type, weight>& graph, type start, type order[]) {
	// TODO dfs: write the nodes reachable from start into order[] in the order a depth-first
	// search first reaches them (preorder), and return how many there are; 0 when start
	// isn't in the graph.
	// Hint: set every node's status to 0, then visit start recursively: mark the node, write
	// it out, and visit each unmarked destination along its edge list, in list order.
	(void)graph;
	(void)start;
	(void)order;
	return 0;
}

// @section topo
// Kahn's algorithm: repeatedly takes a node no remaining edge points into. Writes a
// topological order into order[] and returns its length. Fewer than numberOfNodes() means
// a cycle: the nodes left out are on it or behind it.
template <typename type, typename weight>
long topologicalSort(linkedGraph<type, weight>& graph, type order[]) {
	long count = 0;
	linkedNode<type, weight>* node = graph.firstNode();
	while (node != nullptr) {
		node->status = 0;	// status counts the edges still coming into the node
		node = node->next;
	}

	node = graph.firstNode();
	while (node != nullptr) {
		Edge<type, weight>* edge = node->adj;
		while (edge != nullptr) {	// loops and parallel edges count too
			edge->destination->status++;
			edge = edge->link;
		}
		node = node->next;
	}

	Queue<linkedNode<type, weight>*> queue(graph.numberOfNodes());
	node = graph.firstNode();
	while (node != nullptr) {
		if (node->status == 0)
			queue.enqueue(node);
		node = node->next;
	}

	// TODO topo: take the nodes out of the queue one at a time and write each into order[];
	// every edge out of it lowers its destination's count, and a destination whose count
	// reaches 0 joins the queue. Return how many nodes were written: fewer than
	// numberOfNodes() is the cycle report (the nodes left out are on a cycle or behind one).
	// Hint: each edge is looked at once, so the sort stays O(V + E).
	(void)order;
	(void)queue;
	return count;
}

// @section priority-queue
// A min-priority queue of node indices 0..size-1, as a binary heap. push on an index that
// is already queued lowers its priority (decrease-key). Equal priorities leave first in,
// first out: each index keeps the turn it got when it was first queued.
template <typename weight>
class priorityQueue {
protected:
	long* heap;			// queued indices, the smallest priority at heap[0]
	long* position;		// where each index sits in heap, -1 when it isn't queued
	weight* priority;
	long* turn;			// when each index was first queued, for ties
	long count;
	long turns;

	bool isBefore(long a, long b) {
		if (priority[a] != priority[b])
			return priority[a] < priority[b];
		return turn[a] < turn[b];
	}

	void swap(long i, long j) {
		long tmp = heap[i];
		heap[i] = heap[j];
		heap[j] = tmp;
		position[heap[i]] = i;
		position[heap[j]] = j;
	}

	void siftUp(long i) {
		while (i > 0 && isBefore(heap[i], heap[(i - 1) / 2])) {
			swap(i, (i - 1) / 2);
			i = (i - 1) / 2;
		}
	}

	void siftDown(long i) {
		while (true) {
			long smallest = i;
			long left = 2 * i + 1;
			long right = 2 * i + 2;
			if (left < count && isBefore(heap[left], heap[smallest]))
				smallest = left;
			if (right < count && isBefore(heap[right], heap[smallest]))
				smallest = right;
			if (smallest == i)
				return;
			swap(i, smallest);
			i = smallest;
		}
	}

public:
	priorityQueue(long size) {
		heap = new long[size];
		position = new long[size];
		priority = new weight[size];
		turn = new long[size];
		for (long i = 0; i < size; i++)
			position[i] = -1;
		count = 0;
		turns = 0;
	}

	priorityQueue(const priorityQueue<weight>&) = delete;
	priorityQueue<weight>& operator=(const priorityQueue<weight>&) = delete;

	~priorityQueue() {
		delete[] heap;
		delete[] position;
		delete[] priority;
		delete[] turn;
	}

	bool isEmpty() {
		return count == 0;
	}

	// queues index, or lowers its priority if it is queued already
	void push(long index, weight newPriority) {
		if (position[index] == -1) {
			heap[count] = index;
			position[index] = count++;
			turn[index] = turns++;
		}
		priority[index] = newPriority;
		siftUp(position[index]);
	}

	// removes and returns the index with the smallest priority
	long pop() {
		if (count == 0)
			throw std::runtime_error("Priority queue is empty.");
		long index = heap[0];
		swap(0, --count);
		position[index] = -1;
		siftDown(0);
		return index;
	}
};

// @section dijkstra
// Dijkstra's algorithm, for edge weights of zero or more. Settles the nodes reachable from
// start in order of their distance and writes, for the i-th: order[i] the node,
// distance[i] its distance from start, previous[i] the node before it on a shortest path
// (start is its own). Returns how many nodes it settled.
template <typename type, typename weight>
long dijkstra(linkedGraph<type, weight>& graph, type start, type order[], weight distance[], type previous[]) {
	long n = graph.numberOfNodes();
	linkedNode<type, weight>** nodes = new linkedNode<type, weight>*[n];
	indexNodes(graph, nodes);
	linkedNode<type, weight>* source = graph.findNode(start);
	if (source == nullptr) {
		delete[] nodes;
		return 0;
	}

	weight* dist = new weight[n];
	long* before = new long[n];
	bool* reached = new bool[n];	// has a distance, maybe not the final one yet
	bool* settled = new bool[n];	// has its final distance
	for (long i = 0; i < n; i++)
		reached[i] = settled[i] = false;

	priorityQueue<weight> queue(n);
	long s = source->status;
	dist[s] = weight();
	before[s] = s;
	reached[s] = true;
	queue.push(s, dist[s]);

	long count = 0;
	while (!queue.isEmpty()) {
		long u = queue.pop();
		settled[u] = true;
		order[count] = nodes[u]->node;
		distance[count] = dist[u];
		previous[count] = nodes[before[u]]->node;
		count++;

		Edge<type, weight>* edge = nodes[u]->adj;
		while (edge != nullptr) {
			long v = edge->destination->status;
			weight candidate = dist[u] + edge->weightOf;
			// relax: a shorter way to v, through u
			if (!settled[v] && (!reached[v] || candidate < dist[v])) {
				dist[v] = candidate;
				before[v] = u;
				reached[v] = true;
				queue.push(v, candidate);
			}
			edge = edge->link;
		}
	}

	delete[] nodes;
	delete[] dist;
	delete[] before;
	delete[] reached;
	delete[] settled;
	return count;
}

// @section prim
// Prim's algorithm on an undirected graph: grows one tree from start, always along the
// lightest edge that leaves it, so it spans start's component. Adds the nodes to tree in
// the order they join and each tree edge in both directions. Returns the tree's weight.
template <typename type, typename weight>
weight prim(linkedGraph<type, weight>& graph, type start, linkedGraph<type, weight>& tree) {
	long n = graph.numberOfNodes();
	linkedNode<type, weight>** nodes = new linkedNode<type, weight>*[n];
	indexNodes(graph, nodes);
	weight total = weight();
	linkedNode<type, weight>* source = graph.findNode(start);
	if (source == nullptr) {
		delete[] nodes;
		return total;
	}

	weight* best = new weight[n];	// the lightest edge from the tree to each waiting node
	long* parent = new long[n];		// the tree node at the other end of that edge
	bool* waiting = new bool[n];	// has a candidate edge
	bool* inTree = new bool[n];
	for (long i = 0; i < n; i++)
		waiting[i] = inTree[i] = false;

	priorityQueue<weight> queue(n);
	long s = source->status;
	best[s] = weight();
	parent[s] = s;
	queue.push(s, best[s]);

	while (!queue.isEmpty()) {
		long u = queue.pop();
		inTree[u] = true;
		tree.addNode(nodes[u]->node);
		if (u != s) {
			tree.addEdge(nodes[parent[u]]->node, nodes[u]->node, best[u]);
			tree.addEdge(nodes[u]->node, nodes[parent[u]]->node, best[u]);
			total += best[u];
		}

		Edge<type, weight>* edge = nodes[u]->adj;
		while (edge != nullptr) {
			long v = edge->destination->status;
			// a lighter edge from the tree to v
			if (!inTree[v] && (!waiting[v] || edge->weightOf < best[v])) {
				best[v] = edge->weightOf;
				parent[v] = u;
				waiting[v] = true;
				queue.push(v, best[v]);
			}
			edge = edge->link;
		}
	}

	delete[] nodes;
	delete[] best;
	delete[] parent;
	delete[] waiting;
	delete[] inTree;
	return total;
}

// @section disjoint
// Union-find over the indices 0..size-1, a forest with union by rank and path compression
// (as in 07-disjoint-sets): Find gives a set's representative, Union joins two sets.
class disjointSet {
protected:
	long* parent;
	long* rank;
public:
	disjointSet(long size) {
		parent = new long[size];
		rank = new long[size];
		for (long i = 0; i < size; i++) {
			parent[i] = i;	// every element starts as a set of its own
			rank[i] = 0;
		}
	}

	disjointSet(const disjointSet&) = delete;
	disjointSet& operator=(const disjointSet&) = delete;

	~disjointSet() {
		delete[] parent;
		delete[] rank;
	}

	long Find(long x) {
		if (parent[x] != x)
			parent[x] = Find(parent[x]);	// point straight at the representative
		return parent[x];
	}

	// joins the sets of x and y; false if they were one set already
	bool Union(long x, long y) {
		long xRoot = Find(x);
		long yRoot = Find(y);
		if (xRoot == yRoot)
			return false;
		if (rank[xRoot] < rank[yRoot])
			parent[xRoot] = yRoot;
		else if (rank[yRoot] < rank[xRoot])
			parent[yRoot] = xRoot;
		else {
			parent[yRoot] = xRoot;
			rank[xRoot]++;
		}
		return true;
	}
};

// @section kruskal
// Merge sort of the edges by weight, top down, O(m log m). from[i] is edges[i]'s first end
// and moves with it. Stable: on equal weights the left half's edge goes first, so equal
// weights keep the order they came in.
template <typename type, typename weight>
void mergeEdges(long from[], Edge<type, weight>* edges[], long left, long middle, long right,
	long fromTmp[], Edge<type, weight>* edgesTmp[]) {
	long i = left, j = middle, k = left;
	while (i < middle && j < right) {
		if (edges[j]->weightOf < edges[i]->weightOf) {	// only a strictly lighter edge jumps ahead
			fromTmp[k] = from[j];
			edgesTmp[k++] = edges[j++];
		}
		else {
			fromTmp[k] = from[i];
			edgesTmp[k++] = edges[i++];
		}
	}
	while (i < middle) {
		fromTmp[k] = from[i];
		edgesTmp[k++] = edges[i++];
	}
	while (j < right) {
		fromTmp[k] = from[j];
		edgesTmp[k++] = edges[j++];
	}
	for (k = left; k < right; k++) {
		from[k] = fromTmp[k];
		edges[k] = edgesTmp[k];
	}
}

template <typename type, typename weight>
void mergeSortEdges(long from[], Edge<type, weight>* edges[], long left, long right,
	long fromTmp[], Edge<type, weight>* edgesTmp[]) {
	if (right - left < 2)	// [left, right) holds one edge or none
		return;
	long middle = left + (right - left) / 2;
	mergeSortEdges(from, edges, left, middle, fromTmp, edgesTmp);
	mergeSortEdges(from, edges, middle, right, fromTmp, edgesTmp);
	mergeEdges(from, edges, left, middle, right, fromTmp, edgesTmp);
}

template <typename type, typename weight>
void sortEdgesByWeight(long from[], Edge<type, weight>* edges[], long m) {
	long* fromTmp = new long[m > 0 ? m : 1];
	Edge<type, weight>** edgesTmp = new Edge<type, weight>*[m > 0 ? m : 1];
	mergeSortEdges(from, edges, 0, m, fromTmp, edgesTmp);
	delete[] fromTmp;
	delete[] edgesTmp;
}

// Kruskal's algorithm on an undirected graph: takes the edges lightest first and keeps
// each one that joins two different trees. Equal weights keep the edges' order: by their
// first end in the node list, then in its edge list. Adds every node to tree, then each
// kept edge in both directions; a disconnected graph gets a spanning forest. Returns the
// forest's weight.
template <typename type, typename weight>
weight kruskal(linkedGraph<type, weight>& graph, linkedGraph<type, weight>& tree) {
	long n = graph.numberOfNodes();
	linkedNode<type, weight>** nodes = new linkedNode<type, weight>*[n];
	indexNodes(graph, nodes);

	// every edge once: from the end that comes first in the node list
	long m = 0;
	for (long i = 0; i < n; i++)
		for (Edge<type, weight>* edge = nodes[i]->adj; edge != nullptr; edge = edge->link)
			if (i <= edge->destination->status)
				m++;
	long* from = new long[m];
	Edge<type, weight>** edges = new Edge<type, weight>*[m];
	m = 0;
	for (long i = 0; i < n; i++)
		for (Edge<type, weight>* edge = nodes[i]->adj; edge != nullptr; edge = edge->link)
			if (i <= edge->destination->status) {
				from[m] = i;
				edges[m++] = edge;
			}

	sortEdgesByWeight(from, edges, m);	// stable, so equal weights stay in that order

	for (long i = 0; i < n; i++)
		tree.addNode(nodes[i]->node);

	weight total = weight();
	disjointSet sets(n);
	for (long i = 0; i < m; i++) {
		long u = from[i];
		long v = edges[i]->destination->status;
		if (sets.Union(u, v)) {	// u and v were in different trees: keep the edge
			tree.addEdge(nodes[u]->node, nodes[v]->node, edges[i]->weightOf);
			tree.addEdge(nodes[v]->node, nodes[u]->node, edges[i]->weightOf);
			total += edges[i]->weightOf;
		}
	}

	delete[] nodes;
	delete[] from;
	delete[] edges;
	return total;
}
