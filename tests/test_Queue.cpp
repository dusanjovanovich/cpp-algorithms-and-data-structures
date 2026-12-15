// Queue: circular enqueue and dequeue, wrapping around the end of the array.
#include <cassert>
#include "stacks-queues/Queue.h"

int main() {
	Queue<int> queue(3);
	assert(queue.isEmpty());
	for (int round = 0; round < 5; round++) {
		queue.enqueue(round);
		queue.enqueue(round + 10);
		assert(queue.getHead() == round);
		assert(queue.dequeue() == round);
		assert(queue.dequeue() == round + 10);
	}
	queue.enqueue(1);
	queue.enqueue(2);
	queue.enqueue(3);
	assert(queue.numberOfElements() == 3);
	bool thrown = false;
	try { queue.enqueue(4); }
	catch (const std::exception& e) { thrown = true; }
	assert(thrown);
	assert(queue.dequeue() == 1 && queue.dequeue() == 2 && queue.dequeue() == 3);
	thrown = false;
	try { queue.dequeue(); }
	catch (const std::exception& e) { thrown = true; }
	assert(thrown && queue.isEmpty());
	return 0;
}
