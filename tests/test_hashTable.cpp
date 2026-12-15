// hashTable: the primary transformations for int, double and string keys, and the load factor.
#include <cassert>
#include "hash-tables/hashTable.h"

class probe : public hashTable<int, double> {
public:
	probe(unsigned int newLength) {
		length = newLength;
		count = 3;
	}
	unsigned int intHash(int i) { return f(i); }
	unsigned int doubleHash(double d) { return f(d); }
	unsigned int stringHash(const char* s) { return f(s); }
	unsigned int next(unsigned int i) { return g(i); }
};

int main() {
	probe table(10);
	assert(table.getLength() == 10);
	assert(table.getLoadFactor() == 0.3);
	assert(table.intHash(-5) == 5);
	assert(table.doubleHash(0) == 0);
	assert(table.doubleHash(0.75) == table.doubleHash(0.75));
	assert(table.next(9) == 0);

	// the string hash used to shift by the character code, which is undefined
	assert(table.stringHash("") == 0);
	assert(table.stringHash("ab") == (((unsigned)'a' << 7) ^ 'b'));
	assert(table.stringHash("ab") != table.stringHash("ba"));
	return 0;
}
