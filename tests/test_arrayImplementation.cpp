// Array: indexing with a base, bounds, copying and resizing.
#include <cassert>
#include <stdexcept>
#include "arrays/arrayImplementation.h"

int main() {
	Array<int> a(5);
	for (int i = 0; i < 5; i++)
		a[i] = i * 10;
	assert(a.getLength() == 5);
	assert(a[4] == 40);

	bool thrown = false;
	try { a[5]; }
	catch (const std::exception&) { thrown = true; }
	assert(thrown);

	// the two-argument constructor used to set an undeclared member
	Array<int> based(3, 10);
	assert(based.getLength() == 3 && based.getBase() == 10);
	based[10] = 1;
	based[12] = 3;
	assert(based[12] == 3);

	// assigning from a temporary, as the benchmark does
	a = Array<int>(2);
	assert(a.getLength() == 2);

	Array<int> b(3);
	b[0] = 7;
	Array<int> c(b);
	c[0] = 8;
	assert(b[0] == 7 && c[0] == 8);

	// changeLength keeps the elements and the new length
	b.changeLength(6);
	assert(b.getLength() == 6 && b[0] == 7);
	b[5] = 1;
	return 0;
}
