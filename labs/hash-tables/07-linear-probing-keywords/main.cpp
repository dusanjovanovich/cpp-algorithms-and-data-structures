#include "hashTable.h"

int main()
{
	scatteredTable table(100);
	hashObject forObj("for", "iterative for loop");
	hashObject whileObj("while", "iterative while loop");
	hashObject repeatObj("repeat-until", "iterative repetitive loop until event happens");
	hashObject breakObj("break", "breaks loops");

	table.insert(forObj);
	table.insert(forObj);
	table.insert(forObj);
	table.insert(whileObj);
	table.insert(repeatObj);
	table.insert(breakObj);
	table.showAll();

	table.withdraw("for");

	cout << endl;
	table.find("while").showHashObject();

	return 0;
}

