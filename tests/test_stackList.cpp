// stackList (03, Lab-0303): last in, first out on a linked list, O(1) per operation.
#include <cassert>
#include "../labs/stacks-queues/03-linked-stack/stackList.h"

int main() {
	stackList stack;
	assert(stack.isEmpty() && stack.numberOfElements() == 0);
	stack.push(1);
	stack.push(2);
	stack.push(3);
	assert(stack.numberOfElements() == 3 && stack.getTop() == 3);
	assert(stack.pop() == 3 && stack.getTop() == 2);
	assert(stack.pop() == 2);
	stack.push(11);
	assert(stack.getTop() == 11 && stack.numberOfElements() == 2);
	assert(stack.pop() == 11 && stack.pop() == 1 && stack.isEmpty());

	bool thrown = false;
	try { stack.pop(); }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);

	// O(n) per pop made this a few billion steps; O(1) makes it instant
	const long n = 200000;
	for (long i = 0; i < n; i++)
		stack.push((double)i);
	assert(stack.numberOfElements() == n);
	for (long i = n - 1; i >= 0; i--)
		assert(stack.pop() == (double)i);
	assert(stack.isEmpty());
	return 0;
}
