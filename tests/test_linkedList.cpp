// LList: adding and removing at both ends, deleting by value, with int and string elements.
#include <cassert>
#include <string>
#include "linked-lists/linkedList.h"

int main() {
	LList<int> list;
	assert(list.isEmpty());
	list.addToTail(2);
	list.addToHead(1);
	list.addToTail(3);
	list.addToTail(4);
	list.deleteElement(3);		// from the middle
	list.deleteElement(1);		// the head
	list.deleteElement(9);		// not in the list
	assert(list.deleteFromTail() == 4);
	assert(list.deleteFromHead() == 2);
	assert(list.isEmpty());

	bool thrown = false;
	try { list.deleteFromHead(); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);

	// the node destructor used to assign nullptr to the element
	LList<std::string> words;
	words.addToTail("a");
	words.addToTail("b");
	words.deleteElement("b");
	words.addToTail("c");
	assert(words.deleteFromTail() == "c");
	return 0;
}
