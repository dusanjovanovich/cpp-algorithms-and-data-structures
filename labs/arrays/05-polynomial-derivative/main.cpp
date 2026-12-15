#include "Polynom.h"

int main()
{
	Polynom poly1(4);
	Polynom poly2(3);

	poly1.addCoefficient(0, 14);
	poly1.addCoefficient(1, 0);
	poly1.addCoefficient(2, 4);
	poly1.addCoefficient(3, 2);

	poly1.showAll();

	Polynom poly3 = poly1.Derivative(&poly1, 2);		// Recursive derivative returned
	poly3.showAll();

	return 0;
}

