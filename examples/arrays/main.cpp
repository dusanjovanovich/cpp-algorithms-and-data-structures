#include "arrays/arrayImplementation.h"

#include <iostream>
#include <stdexcept>

// A short tour of the one-dimensional array: indexing from a chosen base,
// copying, resizing and the bounds check. The sorting benchmark is the
// sorting example.
int main()
{
	// an array of five indexed from 1, the way many textbooks count
	Array<int> squares(5, 1);
	for (unsigned long i = 1; i <= 5; i++)
		squares[i] = i * i;
	std::cout << "length " << squares.getLength() << ", base " << squares.getBase() << std::endl;
	squares.printArray();

	// a copy is deep: changing it leaves the original as it was
	Array<int> copy(squares);
	copy[1] = 100;
	std::cout << std::endl << "squares[1] = " << squares[1] << ", copy[1] = " << copy[1] << std::endl;

	// growing keeps the values that fit
	squares.changeLength(7);
	squares[6] = 36;
	squares[7] = 49;
	std::cout << std::endl << "after growing to 7:" << std::endl;
	squares.printArray();

	// an index outside base .. base + length - 1 is refused
	try {
		squares[0] = 0;
	}
	catch (const std::exception& e) {
		std::cout << std::endl << "squares[0]: " << e.what() << std::endl;
	}
	return 0;
}
