#pragma once
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include "hash-tables/hashObject.h"
#include "hash-tables/linkedList.h"

template <typename type, typename typeRecord>
class chainedTable {
protected:
	unsigned int length;
	unsigned int count;

	LList<hashObject<type, typeRecord>>* array;

	/* primary transformation */
	unsigned int h(hashObject<type, typeRecord> object) {
		return f(object.getKey()) % length;
	}

	unsigned int f(int i) {
		return abs(i);
	}

	unsigned int f(double d) {
		if (d == 0)
			return 0;
		int exponent;
		double mantissa = frexp(d, &exponent);
		return (unsigned int)((2 * fabs(mantissa) - 1) * ~0U);
	}

	unsigned int f(const char* string) {
		unsigned int result = 0;
		unsigned int i = 0;
		while (string[i] != 0) {
			result = result << 7 ^ string[i];
			i++;
		}
		return result;
	}

	/* secondary transformation */
	unsigned int g(unsigned int i) {
		return (i + 1) % length;
	}

public:
	chainedTable(unsigned int newLength) {
		length = newLength;
		count = 0;
		array = new LList<hashObject<type, typeRecord>>[length];
	}

	~chainedTable() {
		hashObject<type, typeRecord> object;
		unsigned int i = 0;
		while (i < length) {
			while (!array[i].isEmpty()) {
				object = array[i].deleteFromHead();
				object.deleteRecord();
			}
			i++;
		}
		delete[] array;
	}

	void insert(hashObject<type, typeRecord>* object) {
		array[h(*object)].addToHead(*object);
		count++;
	}

	void withdraw(hashObject<type, typeRecord> object) {
		array[h(object)].deleteElement(object);
		count--;
	}

	void withdraw(type key) {
		hashObject<type, typeRecord> found = find(key);
		withdraw(found);
	}

	hashObject<type, typeRecord> find(type key) {
		// one pass along the chain: O(L) for a chain of L objects
		Node<hashObject<type, typeRecord>>* node = array[f(key) % length].getHeadNode();
		while (node != nullptr && !node->info.isEqualKey(key))
			node = node->next;
		if (node == nullptr)
			throw std::runtime_error("Key not found.");
		return node->info;
	}

	unsigned int getLength() {
		return length;
	}

	double getLoadFactor() {
		return (double)count / (double)length;
	}
};