// hashObject: keys, record ownership and equality.
#include <cassert>
#include "hash-tables/hashObject.h"

int main() {
	hashObject<int, double> empty;
	assert(empty.getKey() == 0);

	hashObject<int, double> object(7, new double(1.5));
	assert(object.isEqualKey(7) && !object.isEqualKey(8));

	hashObject<int, double> copy;
	copy = object;
	assert(copy == object && copy.getKey() == 7);

	object.deleteRecord();		// frees the record once
	object.deleteRecord();		// and is safe to call again
	return 0;
}
