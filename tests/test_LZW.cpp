// LZW: the codes for the classic example, the bits saved, and the dictionary lookups.
#include <cassert>
#include <sstream>
#include "compression/LZW.h"

std::string compress(const char* text, bool output) {
	std::ostringstream out;
	std::streambuf* old = std::cout.rdbuf(out.rdbuf());
	lzwCompress(text, output);
	std::cout.rdbuf(old);
	return out.str();
}

int main() {
	assert(bitsNeededL(255) == 8 && bitsNeededL(256) == 9 && bitsNeededL(0) == 1);

	map<string, int> dictionary;
	dictionary["A"] = 65;
	assert(searchMap(dictionary, 65) == "A");
	assert(searchMap(dictionary, 300).empty());	// used to fall off the end without a return

	std::string printed = compress("TOBEORNOTTOBEORTOBEORNOT", true);
	assert(printed.find("T O B E O R N O T <256> <258> <260> <265> <259> <261> <263> ") != std::string::npos);
	// seven codes of 9 bits stand for 15 characters of 8 bits: 120 - 63
	assert(printed.find("Bits saved: 57") != std::string::npos);

	// code 255 is a single character: it used to be printed as a sequence code
	char high[] = { (char)255, (char)255, (char)255, 0 };
	printed = compress(high, true);
	assert(printed.find("<255>") == std::string::npos && printed.find("<256>") != std::string::npos);
	assert(printed.find("Bits saved: 7") != std::string::npos);	// 2 characters in one 9-bit code
	return 0;
}
