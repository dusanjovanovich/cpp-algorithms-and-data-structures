// The Stack and Queue the trees and graphs use for their traversals.
#include <cassert>
#include "stacks-queues/Queues.h"

int main() {
	Stack<int> stack(2);
	stack.push(1);
	stack.push(2);
	assert(stack.getTop() == 2 && stack.pop() == 2 && stack.pop() == 1 && stack.isEmpty());
	bool thrown = false;
	try { stack.pop(); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);

	Queue<int> queue(2);
	for (int i = 0; i < 5; i++) {
		queue.enqueue(i);
		assert(queue.getHead() == i && queue.dequeue() == i);
	}
	queue.enqueue(1);
	queue.enqueue(2);
	thrown = false;
	try { queue.enqueue(3); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown && queue.numberOfElements() == 2);
	return 0;
}
