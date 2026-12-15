// queueList (03, Lab-0305): first in, first out on a linked list, O(1) per operation.
#include <cassert>
#include "../labs/stacks-queues/05-linked-queue/queueList.h"

template <typename queue>
bool throwsOnDequeue(queue& q) {
	try { q.dequeue(); }
	catch (const std::exception&) { return true; }
	return false;
}

void testQueue() {
	queueList queue;
	assert(queue.isEmpty() && throwsOnDequeue(queue));
	queue.enqueue(1);
	queue.enqueue(2);
	queue.enqueue(3);
	assert(queue.getHead() == 1 && queue.getTail() == 3);
	assert(queue.dequeue() == 1 && queue.getHead() == 2 && queue.getTail() == 3);
	assert(queue.dequeue() == 2 && queue.getHead() == 3 && queue.getTail() == 3);
	assert(queue.dequeue() == 3 && queue.isEmpty() && throwsOnDequeue(queue));
	queue.enqueue(4);						// empty again, then reused
	assert(queue.getHead() == 4 && queue.getTail() == 4);
	assert(queue.dequeue() == 4);

	// O(n) per call (it counted the list) made this a few billion steps
	const long n = 200000;
	for (long i = 0; i < n; i++)
		queue.enqueue((double)i);
	for (long i = 0; i < n; i++)
		assert(queue.dequeue() == (double)i);
	assert(queue.isEmpty());
}

int main() {
	testQueue();
	return 0;
}
