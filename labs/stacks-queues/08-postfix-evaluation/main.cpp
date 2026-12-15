#include "stackArray.h"

int main()
{
	stackArray stack(20);

	cout << stack.postfixNotation("5 6 + 7 * 11 /", 14) << endl;

    return 0;
}

