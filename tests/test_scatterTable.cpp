// scatterObject: the header used to have an invalid template parameter list.
#include <cassert>
#include "hash-tables/scatterTable.h"

int main() {
	scatterObject<int, double> empty;
	scatterObject<int, double> keyed(3);
	assert(keyed.isEqualKey(3) && !empty.isEqualKey(3));
	return 0;
}
