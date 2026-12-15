#include "hashTable.h"

int main()
{
	chainedTable table(30);
	const char* forRecord = "iterative for loop";
	hashObject forObj("for", forRecord);
	hashObject whileObj("while", "iterative while loop");
	hashObject repeatObj("repeat-until", "iterative repetitive loop until event happens");
	hashObject breakObj("break", "breaks loops");

	table.insert(forObj);
	table.insert(whileObj);
	table.insert(repeatObj);
	table.insert(breakObj);
	table.showAll();

    return 0;
}

