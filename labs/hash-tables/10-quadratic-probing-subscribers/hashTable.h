#pragma once
#include <cmath>
#include "hashObject.h"

class scatteredTable {
protected:
	unsigned int length;
	unsigned int count;

	hashObject* array;
	//hashObject* hashed;

	unsigned int f(int key) {
		unsigned long lower = key % 1000;
		unsigned long higher = key / 1000;
		return lower + higher;
	}

	/* primary transformation */
	unsigned int h(hashObject object) {
		return f(object.getKey()) % length;
	}

	/* secondary transformation */
	unsigned int g(unsigned int hash, unsigned int attempt) {
		return (hash + 7 * attempt * attempt) % length;
	}
public:
	scatteredTable(int newLength) {
		length = newLength;
		count = 0;
		array = new hashObject[length];
		//hashed = new hashObject[length];
	}

	~scatteredTable() {
		delete[] array;
	}

	unsigned int findUnoccupied(hashObject object) {
		unsigned int hash = h(object);
		unsigned int probe = hash;
		for (unsigned int i = 0; i < length; i++) {
			if (array[probe].status < 2)
				return probe;
			probe = g(hash, i + 1);
		}
		throw std::exception();
	}

	long findMatch(int key) {
		unsigned int hash = f(key) % length;
		unsigned int probe = hash;
		for (unsigned int i = 0; i < length; i++) {
			if (array[probe].status == 0)
				return -1;
			else if (array[probe].status == 2 && array[probe].isEqualKey(key))
				return probe;
			probe = g(hash, i + 1);
		}
		return -1;
	}

	hashObject find(int key) {
		long offset = findMatch(key);
		if (offset != -1)
			return array[offset];
		else
			throw std::exception();
	}

	void insert(hashObject object) {
		if (count == length)
			return;
		unsigned int offset = findUnoccupied(object);
		array[offset] = object;
		array[offset].status = 2;
		count++;
	}

	void withdraw(hashObject object) {
		if (count == 0)
			return;
		long offset = findMatch(object.getKey());
		if (offset != -1) {
			array[offset].deleteRecord();
			array[offset].status = 1;
			count--;
		}
	}

	unsigned int getLength() {
		return length;
	}

	double getLoadFactor() {
		return (double)count / (double)length;
	}

	void showAll() {
		for (unsigned int i = 0; i < length; i++)
			if (array[i].status == 2) {
				cout << ":" << i << " ";
				array[i].showHashObject();
				cout << endl;
			}
		cout << endl;
	}
};