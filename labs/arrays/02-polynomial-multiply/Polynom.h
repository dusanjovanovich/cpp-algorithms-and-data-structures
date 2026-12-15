#pragma once
#include <iostream>
#include <cmath>
#include <stdexcept>
using namespace std;

class Poly {
protected:
	double coefficient;
	int exponent;
public:
	Poly() {
		coefficient = 0;
		exponent = 0;
	}

	Poly(double coef, int exp) {
		coefficient = coef;
		exponent = exp;
	}

	~Poly() {

	}

	void show() {
		if (coefficient == 0)
			return;
		if(coefficient > 0)
			cout << " + " << coefficient << "x^" << exponent << " ";
		else
			cout << " - " << fabs(coefficient) << "x^" << exponent << " ";
	}

	bool isZero() {
		return exponent == 0;
	}

	double returnCoefficient() {
		return coefficient;
	}

	void enlarge(double coef, int exp) {
		coefficient += coef;
		exponent = exp;
	}
};

class Polynom
{
protected:
	Poly* data;
	unsigned long length;
	long base;
public:

	Polynom(long newBase, long newLength) {
		length = newLength;
		data = new Poly[length];
		base = newBase;
	}

	Polynom(long newLength) {	// newLength: Polynom order
		length = newLength;
		data = new Poly[length];
		base = 0;
	}

	Polynom(const Polynom& object) {
		length = object.length;
		base = object.base;
		data = new Poly[length];
		for (unsigned long i = 0; i < length; i++)
			data[i] = object.data[i];
	}

	~Polynom() {
		delete[] data;
	}

	void showAll() {
		for (unsigned long i = 0; i < length; i++)
			data[i].show();
		cout << endl;
	}

	Poly& operator[](int index) {
		unsigned long offset = index - base;
		if (offset >= length)
			throw std::runtime_error("Offset outside of bounds.");
		return data[offset];
	}

	Polynom& operator=(const Polynom& object) {
		if (&object != this) {
			if (length != object.length) {
				if (data != nullptr)
					delete[] data;
				length = object.length;
				data = new Poly[length];
			}
			base = object.base;
			for (unsigned long i = 0; i < length; i++)
				data[i] = object.data[i];
		}
		return *this;
	}

	void addCoefficient(int exp, double coefficient) {
		if (exp >= length)
			return;
		if (data[exp].isZero())
			data[exp] = Poly(coefficient, exp);
	}

	void addArray(int* exp, double* coef, int no) {
		if (no != length)
			return;
		for (unsigned long i = 0; i < length; i++)
			this->addCoefficient(exp[i], coef[i]);
	}

	Polynom Multiply(Polynom poly1, Polynom poly2) {
		long resultingLength = poly1.length + poly2.length - 1;
		Polynom result(resultingLength);
		for (long i = poly1.length - 1; i >= 0; i--) {
			int exponent = i;
			for (long j = poly2.length - 1; j >= 0; j--) {
				int resultExponent = exponent + j;
				double resultCoefficient = poly1.data[i].returnCoefficient() * poly2.data[j].returnCoefficient();
				result.data[resultExponent].enlarge(resultCoefficient, resultExponent);
			}
		}
		return result;
	}
};

