#include "linkedList.h"

int main()
{
	linkedList list;
	list.addToHead(11);
	list.addToHead(12);
	list.addToHead(14);
	list.addToTail(9);
	list.addToTail(2);
	list.addToTail(88);
	list.addToTail(1);
	list.showAll();

	list.selectionSort();
	list.showAll();

	return 0;
}

