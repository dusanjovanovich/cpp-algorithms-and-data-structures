// Shannon-Fano: prefix-free codes, fresh codes for every text, one-symbol texts, bitsNeeded.
#include <cassert>
#include <sstream>
#include <string>
#include "compression/shannonFano.h"

bool prefixFree() {
	for (auto& a : dictionary)
		for (auto& b : dictionary)
			if (a.first != b.first && b.second.compare(0, a.second.length(), a.second) == 0)
				return false;
	return true;
}

std::string compress(const char* text) {
	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	shannonFanoCompress(text, true);
	std::cout.rdbuf(old);
	return out.str();
}

// the number after "Bits saved: " in what the compressor printed
int bitsSaved(const std::string& printed) {
	std::string label = "Bits saved: ";
	return std::stoi(printed.substr(printed.find(label) + label.length()));
}

int main() {
	assert(bitsNeeded(0) == 1 && bitsNeeded(1) == 1 && bitsNeeded(255) == 8);
	assert(bitsNeeded(256) == 9);		// the ceil of log2 used to give 8

	compress("TOBEORNOTTOBEORTOBEORNOT");
	assert(dictionary.size() == 6 && prefixFree());
	assert(dictionary['O'].length() == 2 && dictionary['N'].length() == 3);

	// three symbols, the case that used to give a code that is a prefix of another
	compress("AAAAABBBCC");
	assert(dictionary.size() == 3 && prefixFree());

	// codes used to keep growing from the previous text
	compress("AAAAABBBCC");
	assert(dictionary['A'].length() <= 2);

	compress("AB");				// two one-bit codes: used to loop forever
	assert(dictionary['A'] == "0" && dictionary['B'] == "1");

	compress("ZZZZ");			// a single symbol still gets a code
	assert(dictionary['Z'] == "0");

	// every code counts, 1-bit codes too: A=0 saves 7 bits five times, B and C 6 each
	assert(bitsSaved(compress("AAAAABC")) == 47);
	assert(dictionary['A'] == "0" && dictionary['B'].length() == 2);
	assert(bitsSaved(compress("AB")) == 14);

	compress("the quick brown fox jumps over the lazy dog");
	assert(prefixFree());
	return 0;
}
