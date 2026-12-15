#include "compression/shannonFano.h"
#include "compression/LZW.h"
#include "compression/huffman.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

// Huffman coding of the text: the bits saved against 8 bits a character, like the other two
void huffmanCompress(const char* toCompress, bool output) {
	string text = toCompress;
	huffmanNode* root = buildHuffmanTree(text);
	string* codes = new string[256];
	huffmanCodes(root, codes);
	string bits = huffmanEncode(text, codes);

	cout << endl << "Bits saved: " << (long)text.length() * 8 - (long)bits.length();
	if (output) {
		cout << endl << bits << endl;
		for (int c = 0; c < 256; c++)
			if (!codes[c].empty())
				cout << endl << (char)c << " :: " << codes[c];
		cout << endl << (huffmanDecode(root, bits) == text ? "Decoded back to the text" : "Decoding failed") << endl;
	}
	cout << endl;

	delete[] codes;
	deleteHuffmanTree(root);
}

// opens a sample file by its name, or else next to the program (where the build copies them)
FILE* openSample(const std::string& fileName, const char* program) {
	FILE* f = fopen(fileName.c_str(), "rb");
	std::string dir = program;
	size_t slash = dir.find_last_of("/\\");
	if (f == NULL && slash != std::string::npos)
		f = fopen((dir.substr(0, slash + 1) + fileName).c_str(), "rb");
	return f;
}

int main(int argc, char* argv[])
{
	const char *string = "TOBEORNOTTOBEORTOBEORNOT";
	lzwCompress(string, true);
	shannonFanoCompress(string, true);
	huffmanCompress(string, true);

	std::string fileName = "100000.txt";
	std::clock_t start;
	double duration;

	while (fileName != "end") {
		cout << endl << "Input filename" << endl;
		if (!(cin >> fileName) || fileName == "end")	// "end" ili kraj ulaza
			break;
		bool output = false;
		FILE *f = openSample(fileName, argc > 0 ? argv[0] : "");
		if (f == NULL) {
			cout << "Cannot open " << fileName << endl;
			continue;
		}
		fseek(f, 0, SEEK_END);
		long fsize = ftell(f);
		fseek(f, 0, SEEK_SET);
		char *string = (char *)malloc(fsize + 1);
		fsize = (long)fread(string, 1, fsize, f);
		fclose(f);
		string[fsize] = 0;

		if (fileName == "100.txt") {
			output = true;
		}

		std::fflush(stdout);
		start = std::clock();

		lzwCompress(string, output);

		duration = (std::clock() - start) / (double)CLOCKS_PER_SEC;
		std::cout << endl << "LZW time: " << duration << '\n';

		std::fflush(stdout);
		start = std::clock();

		shannonFanoCompress(string, output);

		duration = (std::clock() - start) / (double)CLOCKS_PER_SEC;
		std::cout << "Shannon-fano time: " << duration << '\n';

		std::fflush(stdout);
		start = std::clock();

		huffmanCompress(string, output);

		duration = (std::clock() - start) / (double)CLOCKS_PER_SEC;
		std::cout << "Huffman time: " << duration << '\n';

		free(string);
	}

    return 0;
}