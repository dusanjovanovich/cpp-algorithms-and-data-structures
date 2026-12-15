#pragma once
#include <iostream>
using namespace std;

class Matrix {
protected:
	long noRows;
	long noColumns;
	double* data;
public:
	Matrix(long rows, long columns) {
		noRows = rows;
		noColumns = columns;
		data = new double[noRows*noColumns];
		for (long i = 0; i < noRows*noColumns; i++)
			data[i] = 0;
	}

	Matrix(const Matrix& matrix) {
		noRows = matrix.noRows;
		noColumns = matrix.noColumns;
		data = new double[noRows*noColumns];
		for (long i = 0; i < noRows*noColumns; i++)
			data[i] = matrix.data[i];
	}

	Matrix& operator=(const Matrix& matrix) = delete;

	~Matrix() {
		delete[] data;
	}

	double getAt(long i, long j) {
		long offset = noColumns * i + j;
		return data[offset];
	}

	void setAt(long i, long j, double object) {
		long offset = noColumns * i + j;
		data[offset] = object;
	}

	void showAll() {
		for (long i = 0; i < noRows; i++) {
			for (long j = 0; j < noColumns; j++)
				cout << getAt(i, j) << " ";
			cout << endl;
		}
		cout << endl;
	}

	void addRow(double* args, int length) {
		if (length != noColumns)
			return;
		long position;
		for (position = 0; position < noRows; position++)
			if (getAt(position, 0) == 0)
				break;
		if (position < noRows) {
			for (long j = 0; j < length; j++)
				setAt(position, j, args[j]);
		}
	}

	void addRowDecreasing(double* args, int length) {
		if (length != noColumns)
			return;
		long position;
		for (position = 0; position < noRows; position++)
			if (getAt(position, 0) == 0)
				break;
		if (position < noRows) {
			for (long j = noColumns - 1, i = 0; j >= 0; j--, i++)
				setAt(position, j, args[i]);
		}
	}

	void addColumn(double* args, int length) {
		if (length != noRows)
			return;
		long position;
		for (position = 0; position < noColumns; position++)
			if (getAt(0, position) == 0)
				break;
		if (position < noColumns) {
			for (long j = 0; j < length; j++)
				setAt(j, position, args[j]);
		}
	}

	void changeRows(long first, long second) {
		double* tmp = new double[noColumns];
		for (long i = 0; i < noColumns; i++)
			tmp[i] = getAt(first, i);
		for (long i = 0; i < noColumns; i++) {
			setAt(first, i, getAt(second, i));
			setAt(second, i, tmp[i]);
		}
		delete[] tmp;
	}

	void sortMatrix() {
		for (long i = noColumns - 1; i >= 0; i--) {
			for (long j = 0; j < noRows; j++)
				for (long k = noRows - 1; k > j; k--)
					if (getAt(k - 1, i) > getAt(k, i))	// neighbours only: every pass must be stable
						changeRows(k - 1, k);
		}
	}
};