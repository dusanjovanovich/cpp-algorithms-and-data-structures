// dequeueList (03, Lab-0306): a linked deque, O(1) at the head and on enqueue (dequeueTail
// still walks the singly linked list to the tail's predecessor).
#include <cassert>
#include "../labs/stacks-queues/06-linked-deque/dequeueList.h"

template <typename queue>
bool throwsOnDequeue(queue& q) {
	try { q.dequeue(); }
	catch (const std::exception&) { return true; }
	return false;
}

void testDeque() {
	dequeueList deque;
	assert(deque.isEmpty() && throwsOnDequeue(deque));
	deque.enqueue(2);
	deque.enqueueHead(1);
	deque.enqueue(3);
	assert(deque.getHead() == 1 && deque.getTail() == 3);
	assert(deque.dequeueTail() == 3 && deque.getTail() == 2);
	assert(deque.dequeue() == 1 && deque.getHead() == 2 && deque.getTail() == 2);
	assert(deque.dequeueTail() == 2 && deque.isEmpty() && throwsOnDequeue(deque));
	deque.enqueueHead(5);
	assert(deque.getHead() == 5 && deque.getTail() == 5 && deque.dequeue() == 5);

	const long n = 200000;
	for (long i = 0; i < n; i++)
		deque.enqueueHead((double)i);
	for (long i = n - 1; i >= 0; i--)
		assert(deque.dequeue() == (double)i);
	assert(deque.isEmpty());
}

int main() {
	testDeque();
	return 0;
}
