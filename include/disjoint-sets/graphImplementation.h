#pragma once
#include <iostream>
#include <random>
#include <stdexcept>

// static: every source file that includes the header gets its own engine (no duplicate definitions)
static std::random_device rd;     // only used once to initialise (seed) engine
static std::mt19937 rng(rd());    // random-number engine used (Mersenne-Twister in this case)

using namespace std;

template <class t, class w>
class linkedNode;

template <class t, class w>
class Edge {
public:
	linkedNode<t, w>* dest;
	Edge<t, w>* link;
	w weight;

	Edge() {
		dest = link = nullptr;
		weight = w();
	}

	Edge(linkedNode<t, w>* newDest, Edge<t, w>* newLink) {
		dest = newDest;
		link = newLink;
		weight = w();
	}
};

template <class t, class w>
class linkedNode {
public:
	t node;
	Edge<t, w>* adj;
	linkedNode<t, w>* next;
	int status;

	linkedNode() {
		adj = next = nullptr;
		status = 0;
	}

	linkedNode(t newNode) {
		node = newNode;
		adj = next = nullptr;
		status = 0;
	}

	linkedNode(t newNode, Edge<t, w>* newAdj, linkedNode<t, w>* newNext, int newStatus) {
		node = newNode;
		adj = newAdj;
		next = newNext;
		status = newStatus;
	}

	void visitNode() {
		cout << endl << node << endl;
	}
};

template <class t, class w>
class Graph {
public:
	linkedNode<t, w>* start;
	long nodeNumber;

protected:
	// every node once, in no particular order: a random node in O(1), without walking the list
	linkedNode<t, w>** index;
	long capacity;

public:
	Graph() {
		start = nullptr;
		nodeNumber = 0;
		index = nullptr;
		capacity = 0;
	}

	Graph(const Graph<t, w>&) = delete;	// owns its nodes and edges: no shallow copies
	Graph<t, w>& operator=(const Graph<t, w>&) = delete;

	Graph(Graph<t, w>&& other) {
		start = other.start;
		nodeNumber = other.nodeNumber;
		index = other.index;
		capacity = other.capacity;
		other.start = nullptr;
		other.nodeNumber = 0;
		other.index = nullptr;
		other.capacity = 0;
	}

	~Graph() {
		while (start != nullptr) {
			linkedNode<t, w>* ptr = start;
			Edge<t, w>* pot = ptr->adj;
			while (pot != nullptr) {
				Edge<t, w>* tpot = pot->link;
				delete pot;
				pot = tpot;
			}
			start = start->next;
			delete ptr;
		}
		delete[] index;
	}

	void displayGraph() {
		linkedNode<t, w>* ptr = start;
		while (ptr != nullptr) {
			cout << ptr->node << " --> ";

			Edge<t, w>* ptrAdj = ptr->adj;
			while (ptrAdj != nullptr) {
				cout << ptrAdj->dest->node << " | ";
				ptrAdj = ptrAdj->link;
			}

			cout << endl;
			ptr = ptr->next;
		}
	}

	linkedNode<t, w>* findNode(t nodeValue) {
		linkedNode<t, w>* ptr = start;
		while (ptr != nullptr && ptr->node != nodeValue)
			ptr = ptr->next;
		return ptr;
	}

	Edge<t, w>* findEdge(t nodeA, t nodeB) {
		linkedNode<t, w>* pa = findNode(nodeA);
		linkedNode<t, w>* pb = findNode(nodeB);

		if (pa == nullptr || pb == nullptr)
			return nullptr;

		Edge<t, w>* ptr = pa->adj;
		while (ptr != nullptr && ptr->dest != pb)
			ptr = ptr->link;
		return ptr;
	}

	bool insertNode(t nodeValue) {
		linkedNode<t, w>* newNode = new linkedNode<t, w>(nodeValue, nullptr, start, 0); // start (next) :: dodavanje na pocetak liste cvorova, adj lista inicijalno prazna
		if (newNode == nullptr)
			return false;
		start = newNode;
		if (nodeNumber == capacity) {	// the index doubles when full: O(1) amortized per node
			capacity = capacity == 0 ? 16 : 2 * capacity;
			linkedNode<t, w>** bigger = new linkedNode<t, w>*[capacity];
			for (long i = 0; i < nodeNumber; i++)
				bigger[i] = index[i];
			delete[] index;
			index = bigger;
		}
		index[nodeNumber] = newNode;
		nodeNumber++;
		return true;
	}

	bool insertEdge(t nodeA, t nodeB) {
		return insertEdge(findNode(nodeA), findNode(nodeB));
	}

	// an edge between two nodes already in hand: O(1), no search
	bool insertEdge(linkedNode<t, w>* pa, linkedNode<t, w>* pb) {
		if (pa == nullptr || pb == nullptr)
			return false;

		Edge<t, w>* ptr = new Edge<t, w>(pb, pa->adj); // link polje potega ukazuje na pocetak Adj liste prvog cvora
		if (ptr == nullptr)
			return false;
		pa->adj = ptr; // prelancavanje :: adj lista pocinje novim potegom
		return true;
	}

	bool deleteNode(t toDelete) {
		linkedNode<t, w>* ptr;
		if (start == nullptr)
			return false;
		if (start->node == toDelete) {
			ptr = start;
			Edge<t, w>* pot = start->adj;
			while (pot != nullptr) {
				Edge<t, w>* tpot = pot->link;
				delete pot;
				pot = tpot;
			}
			start->adj = nullptr;
			deleteEdgeToNode(start);
			ptr = start;
			start = start->next;
			removeFromIndex(ptr);
			delete ptr;
			nodeNumber--;
			return true;
		}
		else {
			ptr = start->next;
			linkedNode<t, w>* par = start;
			while (ptr != nullptr && ptr->node != toDelete) {
				par = ptr;
				ptr = ptr->next;
			}

			if (ptr == nullptr)
				return false;

			par->next = ptr->next;
			Edge<t, w>* pot = ptr->adj;
			while (pot != nullptr) {
				Edge<t, w>* tpot = pot->link;
				delete pot;
				pot = tpot;
			}

			ptr->adj = nullptr;
			deleteEdgeToNode(ptr);
			removeFromIndex(ptr);
			delete ptr;
			nodeNumber--;
			return true;
		}
	}
		
	// the last slot fills the node's slot
	void removeFromIndex(linkedNode<t, w>* node) {
		for (long i = 0; i < nodeNumber; i++)
			if (index[i] == node) {
				index[i] = index[nodeNumber - 1];
				return;
			}
	}

	void deleteEdgeToNode(linkedNode<t, w>* toNode) {
		linkedNode<t, w>* ptr = start;
		while (ptr != nullptr) {

			// brisu se svi potezi ka cvoru, i na pocetku adj liste i dalje u njoj
			while (ptr->adj != nullptr && ptr->adj->dest == toNode) {
				Edge<t, w>* tmp = ptr->adj;
				ptr->adj = tmp->link;
				delete tmp;
			}

			Edge<t, w>* pred = ptr->adj;
			while (pred != nullptr && pred->link != nullptr) {
				if (pred->link->dest == toNode) {
					Edge<t, w>* tmp = pred->link;
					pred->link = tmp->link;
					delete tmp;
				}
				else
					pred = pred->link;
			}

			ptr = ptr->next;
		}
	}

	// a node drawn uniformly at random: O(1) through the index
	linkedNode<t, w>* returnRandomNode() {
		if (nodeNumber == 0)
			throw std::runtime_error("Empty graph.");
		std::uniform_int_distribution<long> uni(0, nodeNumber - 1); // guaranteed unbiased
		return index[uni(rng)];
	}

	t returnRandomElement() {
		return returnRandomNode()->node;
	}
};