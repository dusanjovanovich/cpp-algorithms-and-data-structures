// Stack: push, pop, top and the full and empty errors.
#include <cassert>
#include "stacks-queues/Stack.h"

int main() {
	Stack<int> stack(3);
	assert(stack.isEmpty());
	stack.push(1);
	stack.push(2);
	stack.push(3);
	assert(stack.numberOfElements() == 3 && stack.getTop() == 3);

	bool thrown = false;
	try { stack.push(4); }
	catch (const std::exception& e) { thrown = true; }
	assert(thrown);

	assert(stack.pop() == 3 && stack.pop() == 2 && stack.pop() == 1);
	thrown = false;
	try { stack.pop(); }
	catch (const std::exception& e) { thrown = true; }
	assert(thrown);
	return 0;
}
