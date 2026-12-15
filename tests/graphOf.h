// Builds a linkedGraph from a compact edge list, the way Graphed's engine writes its test
// graphs: graphOf(graph, "A-B A-C:4 B-B D"). "A-B" is an edge (A->B when directed), ":4"
// its weight and a lone label a node without edges. Nodes are added in order of first
// appearance. An undirected edge is added both ways, a loop once.
#pragma once
#include <sstream>
#include <string>

template <typename graph>
void graphOf(graph& g, const std::string& spec, bool directed = false) {
	std::istringstream in(spec);
	std::string token;
	while (in >> token) {
		char a = token[0];
		if (g.findNode(a) == nullptr)
			g.addNode(a);
		if (token.size() == 1)
			continue;
		char b = token[2];
		if (g.findNode(b) == nullptr)
			g.addNode(b);
		int weight = token.size() > 3 ? std::stoi(token.substr(4)) : 0;
		g.addEdge(a, b, weight);
		if (!directed && a != b)
			g.addEdge(b, a, weight);
	}
}

// the labels in an array as one string, e.g. "ABCDE"
template <typename type>
std::string labels(const type order[], long count) {
	return std::string(order, order + count);
}
