// Deque: both ends, wrapping in both directions; dequeueTail returns the element.
#include <cassert>
#include "stacks-queues/Deque.h"

int main() {
	Deque<int> deque(4);
	deque.enqueueHead(2);
	deque.enqueueHead(1);		// wraps below index 0
	deque.enqueueTail(3);
	deque.enqueueTail(4);
	bool thrown = false;
	try { deque.enqueueTail(5); }
	catch (const std::exception& e) { thrown = true; }
	assert(thrown);

	assert(deque.dequeueTail() == 4);
	assert(deque.dequeueHead() == 1);
	assert(deque.dequeueTail() == 3);
	assert(deque.dequeueTail() == 2);
	thrown = false;
	try { deque.dequeueHead(); }
	catch (const std::exception& e) { thrown = true; }
	assert(thrown);

	// emptied from the tail, then refilled from the tail
	deque.enqueueTail(7);
	assert(deque.dequeueHead() == 7);
	return 0;
}
