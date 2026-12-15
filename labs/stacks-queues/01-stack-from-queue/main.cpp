#include "stackQueue.h"

int main()
{
	stackArray stack(20);

	stack.push(1);
	stack.push(2);
	stack.push(3);
	stack.push(4);
	stack.push(5);
	
	cout << stack.pop() << endl;
	cout << stack.getTop() << endl;
	cout << endl;
	cout << stack.pop() << endl;
	cout << stack.getTop() << endl;


    return 0;
}

