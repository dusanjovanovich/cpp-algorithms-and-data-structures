// @section class
#pragma once

#include "disjoint-sets/graphImplementation.h"

class disjointUnion {
private:
	int* parent;
	int *main_parent;
	int* rank;
	bool* present;	// vrednosti su indeksi: present[x] kaze da li je x cvor grafa
	int size;		// najveca vrednost + 1

	Graph<int, int>* representedGraph;

	// @section helpers
	void selectParents(int** arr, int n) {
		for (int i = 0; i < n; i++) {
			int x = arr[i][0];
			int y = arr[i][1];
			Union(x, y);
		}
	}

	int findMainParents() {
		// broj predstavnika/roditelja najviseg reda :: disjunktnih skupova
		int count = 0;
		for (int i = 0; i < size; i++) {
			if (!present[i]) {
				main_parent[i] = -1; // nije cvor grafa, ne prikazuje se
				continue;
			}
			main_parent[i] = Find(i); // nalazi predstavnika skupa za svaki clan
			if (main_parent[i] == i)  // predstavnik skupa je roditelj samom sebi
				count++;
		}
		return count;
	}

	// @section constructors
public:
	disjointUnion(int n) {
		// elementi 0..n-1
		size = n;
		representedGraph = nullptr;
		parent = new int[size];
		main_parent = new int[size];
		rank = new int[size];
		present = new bool[size];
		for (int i = 0; i < size; i++)
			present[i] = true;
		makeSet();
	}

	disjointUnion(int n, Graph<int, int>* graph) {
		// isti interfejs kao disjointList.h :: elementi su vrednosti cvorova grafa (>= 0)
		representedGraph = graph;
		size = n;
		for (linkedNode<int, int>* ptr = graph->start; ptr != nullptr; ptr = ptr->next)
			if (ptr->node + 1 > size)
				size = ptr->node + 1;
		parent = new int[size];
		main_parent = new int[size];
		rank = new int[size];
		present = new bool[size];
		for (int i = 0; i < size; i++)
			present[i] = false;
		for (linkedNode<int, int>* ptr = graph->start; ptr != nullptr; ptr = ptr->next)
			if (ptr->node >= 0)
				present[ptr->node] = true;
		makeSet();
	}

	disjointUnion(const disjointUnion&) = delete;
	disjointUnion& operator=(const disjointUnion&) = delete;

	// @section make-set
	void makeSet() {
		// n skupova sa jednim elementom :: svaki predstavnik skupa
		// inicijalno n disjunktnih skupova
		for (int i = 0; i < size; i++) {
			parent[i] = i;
			rank[i] = 0;
		}
	}

	// @section uf-find
	int Find(int x) {
		// nalazi predstavnika skupa ciji je x elemenat

		if (x < 0 || x >= size)
			return -2;

		if (parent[x] != x) {
			// ako x nije svoj roditelj nije predstavnik skupa
			// rekurzivan poziv za njegovog roditelja
			// kretanje kroz stablo ^
			parent[x] = Find(parent[x]);
		}

		return parent[x];
	}

	// @section uf-union
	void Union(int x, int y) {
		// predstavnici skupova iz kojih su x, y redom

		if (x < 0 || y < 0 || x >= size || y >= size)
			return;

		int xRoot = Find(x);
		int yRoot = Find(y);

		//isti predstavnici, isti skup
		if (xRoot == yRoot)
			return;

		if (rank[xRoot] < rank[yRoot])
			// dubina X-stabla manja od Y-stabla
			// umetanje X ispod Y :: parent[x] = y, manja dubina rezultujuceg
			parent[xRoot] = yRoot;
		else if (rank[yRoot] < rank[xRoot])
			// dubina Y-stabla manja od X-stabla
			// umetanje Y ispod X :: parent[y] = x
			parent[yRoot] = xRoot;
		else {
			// iste dubine: X ispod Y, Y raste
			parent[xRoot] = yRoot;
			rank[yRoot] = rank[yRoot] + 1;
		}
	}

	// @section brute-union
	void bruteUnion(int x, int y) {
		int xRoot = Find(x);
		int yRoot = Find(y);
		if (xRoot < 0 || yRoot < 0 || xRoot == yRoot)
			return;
		parent[xRoot] = yRoot;
		rank[xRoot] = rank[xRoot] + 1;
	}

	// @section components
	void FindComponents(int n) {
		FindComponents(*representedGraph, n);
	}

	void FindComponents(Graph<int, int>& graph, int n) {
		// n: broj potega koji se obradjuju, najvise koliko ih graf ima
		int edges = 0;
		for (linkedNode<int, int>* ptr = graph.start; ptr != nullptr; ptr = ptr->next)
			for (Edge<int, int>* ptrAdj = ptr->adj; ptrAdj != nullptr; ptrAdj = ptrAdj->link)
				edges++;
		if (n > edges)
			n = edges;

		int** arr = new int *[edges];
		for (int i = 0; i < edges; i++) {
			arr[i] = new int[2];
		}

		linkedNode<int, int>* ptr = graph.start;
		int index = 0;

		while (ptr != nullptr) {

			Edge<int, int>* ptrAdj = ptr->adj;

			while (ptrAdj != nullptr) {
				// za svaki poteg u grafu uredjeni par [0][1] koji predstavlja izvorni i odredisni cvor
				arr[index][0] = ptr->node;
				arr[index][1] = ptrAdj->dest->node;
				index++;
				ptrAdj = ptrAdj->link;
			}

			ptr = ptr->next;
		}

		// nalazenje disjunktnih skupova pozivanjem Union(x,y) nad svakim [0][1] parom potega
		selectParents(arr, n); 

		for (int i = 0; i < edges; i++)
			delete[] arr[i];
		delete[] arr;
	}

	void displayUnified() {
		int count_parents = findMainParents();

		// prikaz skupova
		for (int j = 0; j < count_parents; j++) {
			cout << "Component [" << j << "] = {";
			int cur_component = -1;
			int i = 0;

			for (int k = 0; k < size; k++) {
				if (main_parent[k] != -1) {
					// obradjuje predstavnike, nakon prikaza svih elemenata po predstavniku postavlja se na -1
					// svaki obradjen/prikazan cvor :: main_parent[tog_cvora] = -1 >> preskace se u sledecoj iteraciji gornje for petlje
					cur_component = main_parent[k];
					i = k;
					break;
				}
			}

			for (; i < size; i++) {
				if (main_parent[i] == cur_component) {
					main_parent[i] = -1;
					cout << " " << i;
				}
			}

			cout << " } " << endl;
		}
	}

	// @section delete
	void deleteElements() {
		deleteElements(*representedGraph);
	}

	void deleteElements(Graph<int, int>& graph) {
		long elements = graph.nodeNumber;
		for (int j = 0; j < 0.2*elements; j++) {
			int x = graph.returnRandomElement();
			if (x < 0 || x >= size || !present[x])
				continue;	// vec obrisan
			if (parent[x] != x) {
				for (int i = 0; i < size; i++) {
					if (i != x && parent[i] == x)
						parent[i] = parent[x];
				}
				parent[x] = x;
			}
			else {
				// novi predstavnik je prvo dete obrisanog, ne sam obrisani
				int newParent = -1;
				for (int i = 0; i < size; i++)
					if (i != x && parent[i] == x) {
						parent[i] = i;
						main_parent[i] = i;
						newParent = i;
						break;
					}

				for (int i = 0; i < size; i++)
					if (i != x && parent[i] == x) {
						parent[i] = newParent;
						main_parent[i] = newParent;
					}
			}
			present[x] = false;
		}
	}

	void deleteDegradation() {
		deleteDegradation(*representedGraph);
	}

	void deleteDegradation(Graph<int, int>& graph) {
		long elements = graph.nodeNumber;
		for (int j = 0; j < 0.2*elements; j++) {
			int x = graph.returnRandomElement();
			if (x < 0 || x >= size)
				continue;
			// razbijanje skupa n elemenata iz kog je obrisani elemenat na podskupove od n-1
			for (int i = 0; i < size; i++) {
				if (main_parent[i] == x)
					main_parent[i] = i;
				if (parent[i] == x)
					parent[i] = i;
			}
			present[x] = false;
		}
	}

	// @section destructor
	~disjointUnion()
	{
		delete[] parent;
		delete[] rank;
		delete[] main_parent;
		delete[] present;
	}
// @section end
};