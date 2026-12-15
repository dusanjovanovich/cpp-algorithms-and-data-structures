// DLList: adding at both ends and deleting by value keeps both directions linked.
#include <cassert>
#include "linked-lists/doublyLinkedList.h"

int main() {
	DLList<int> list;
	assert(list.isEmpty());
	list.addToHead(1);
	assert(!list.isEmpty());	// a single element used to count as empty
	list.addToTail(2);
	list.addToTail(3);
	list.addToTail(4);
	list.addToHead(0);

	list.deleteElement(2);		// middle: the next node's prev link must be updated
	list.deleteElement(3);
	list.deleteElement(0);		// head
	list.deleteElement(4);		// tail
	assert(list.returnHead()->nodeValue() == 1);
	list.deleteElement(1);
	assert(list.isEmpty());

	bool thrown = false;
	try { list.deleteElement(1); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);

	DLList<int> other;
	for (int i = 0; i < 10; i++)
		other.addToTail(i);
	return 0;		// the destructor frees all ten nodes
}
