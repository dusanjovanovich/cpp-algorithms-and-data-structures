// The linked list under the chained hash table: walking with getHead and getNext.
#include <cassert>
#include "hash-tables/linkedList.h"

int main() {
	LList<int> list;
	bool thrown = false;
	try { list.getHead(); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);

	list.addToTail(1);
	list.addToTail(2);
	list.addToHead(0);
	assert(list.getHead() == 0);
	assert(list.getNext(0) == 1 && list.getNext(1) == 2);

	// the last element has no next: an error, not a null dereference
	thrown = false;
	try { list.getNext(2); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);

	list.deleteElement(1);
	assert(list.getNext(0) == 2);
	assert(list.deleteFromTail() == 2 && list.deleteFromHead() == 0 && list.isEmpty());
	return 0;
}
