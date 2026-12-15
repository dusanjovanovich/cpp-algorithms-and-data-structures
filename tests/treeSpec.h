// A tree's shape as text, the way Graphed's engine writes it in its tests: a node is its
// key, followed by (left,right) when it has a child, an empty side left blank:
// "8(4(2,6(5,)),12(10,14(13,)))". coloured adds r or b after each key of a red-black tree.
#pragma once
#include <sstream>
#include <string>

template <typename node>
std::string specOf(node* current) {
	if (current == nullptr)
		return "";
	std::string result = std::to_string(current->key);
	if (current->left != nullptr || current->right != nullptr)
		result += "(" + specOf(current->left) + "," + specOf(current->right) + ")";
	return result;
}

template <typename node>
std::string colouredSpecOf(node* current) {
	if (current == nullptr)
		return "";
	std::string result = std::to_string(current->key) + (current->red ? "r" : "b");
	if (current->left != nullptr || current->right != nullptr)
		result += "(" + colouredSpecOf(current->left) + "," + colouredSpecOf(current->right) + ")";
	return result;
}

// keys as "2 4 6"
template <typename type>
std::string keysOf(const type keys[], long count) {
	std::ostringstream out;
	for (long i = 0; i < count; i++)
		out << (i ? " " : "") << keys[i];
	return out.str();
}
