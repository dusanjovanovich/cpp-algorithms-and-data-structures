#pragma  once
#include <iostream>
#include <cstring>
using namespace std;

class hashObject {
protected:
	const char* key;
	const char* record;
public:
	int status;
	int next;	/* linking elements */
public:
	hashObject() {
		key = 0;
		next = -1;
		status = 0;
		record = nullptr;
	}

	hashObject(const char* newKey) {
		key = newKey;
		next = -1;
		status = 0;
		record = nullptr;
	}

	hashObject(const char* newKey, const char* newRecord) {
		key = newKey;
		record = newRecord;
		status = 0;
		next = -1;
	}

	hashObject(const char* newKey, const char* newRecord, int newNext) {
		key = newKey;
		record = newRecord;
		status = 0;
		next = newNext;
	}

	~hashObject() {
		//delete record;
	}

	bool operator==(hashObject const& object) {
		return record == object.record;
	}

	hashObject& operator=(hashObject const& object) {
		key = object.key;
		record = object.record;
		return *this;
	}

	void deleteRecord() {

	}

	bool free() {
		return status != 2;	/* never used or deleted */
	}

	bool isEqualKey(const char* keyEqual) {
		return key != nullptr && strcmp(key, keyEqual) == 0;
	}

	const char* getKey() {
		return key;
	}

	void showHashObject() {
		cout << " > " << key << " | " << record << " ";
	}
};