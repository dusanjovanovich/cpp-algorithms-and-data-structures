#include "hash-tables/hashObject.h"
#include "hash-tables/chainedHashTable.h"

int main()
{
	chainedTable<int, double> table(100);
	hashObject<int, double> hash1(11, new double(22.25));
	table.insert(&hash1);

    return 0;
}

