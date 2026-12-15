// chainedTable: insert, find, withdraw by key; the destructor frees records in every bucket.
#include <cassert>
#include "hash-tables/chainedHashTable.h"

int main() {
	{
		chainedTable<int, double> table(10);
		hashObject<int, double> a(1, new double(1.0));
		hashObject<int, double> b(11, new double(11.0));	// same bucket as 1
		hashObject<int, double> c(5, new double(5.0));
		table.insert(&a);
		table.insert(&b);
		table.insert(&c);
		assert(table.getLoadFactor() == 0.3);
		assert(table.find(11).isEqualKey(11));
		assert(table.find(1).isEqualKey(1));

		// a long chain is searched in one pass: every key of one bucket, found again
		chainedTable<int, double> chain(1);
		hashObject<int, double> objects[200];
		for (int key = 0; key < 200; key++) {
			objects[key] = hashObject<int, double>(key, nullptr);
			chain.insert(&objects[key]);
		}
		for (int key = 0; key < 200; key++)
			assert(chain.find(key).isEqualKey(key));

		bool emptyThrown = false;
		chainedTable<int, double> empty(4);
		try { empty.find(3); }		// an empty bucket
		catch (const std::exception&) { emptyThrown = true; }
		assert(emptyThrown);

		bool thrown = false;
		try { table.find(21); }		// same bucket, not in the table
		catch (const std::exception&) { thrown = true; }
		assert(thrown);

		table.withdraw(11);		// used to name an undeclared variable
		assert(table.getLoadFactor() == 0.2);
		assert(table.find(1).isEqualKey(1));
		b.deleteRecord();		// withdrawn, so ours to free
	}	// empty buckets used to loop forever here
	return 0;
}
