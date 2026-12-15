# 10 · Lossless compression

Three classic lossless compression algorithms, applied to the same texts and timed against each other. Two are *statistical* (a shorter code for a more frequent character): Shannon-Fano and Huffman. One is *dictionary-based* (a single code for a repeated phrase): Lempel-Ziv-Welch.

| File | Contents |
|---|---|
| [`shannonFano.h`](../../include/compression/shannonFano.h) | `shannonFanoCompress(text, print)`: frequencies, the recursive split `shannonFano(left, right)`, the codes in a `map<char, string>` |
| [`LZW.h`](../../include/compression/LZW.h) | `lzwCompress(text, print)`: a `map<string, int>` dictionary that starts with the 256 single characters |
| [`huffmanTree.h`](../../include/compression/huffmanTree.h) | `huffmanNode` (a leaf with a letter and count, or an inner node), `huffmanQueue` (trees waiting to be joined, smallest count first), `deleteHuffmanTree` |
| [`huffman.h`](../../include/compression/huffman.h) | `buildHuffmanTree(text)`, `huffmanCodes(root, codes)`, `huffmanEncode(text, codes)`, `huffmanDecode(root, bits)` |
| [`examples/compression/main.cpp`](../../examples/compression/main.cpp) | `huffmanCompress` (bits saved and output, like the other two) and the program |

The Huffman headers carry `// @section` markers. The long-form explanations, including why Huffman's codes are optimal, are in [docs/compression.md](../compression.md).

All three report **bits saved** against 8 bits per character. Shannon-Fano and Huffman don't count the code table a decoder would also need, and LZW counts only the codes that stand for two or more characters, so the figures are idealized.

## Shannon-Fano

Count each character, sort by frequency (most frequent first), then split the list recursively. Every character in the first part gets a `0` appended and every character in the second part a `1`. A part of two characters gets `0` and `1`, and a part of one is done.

This implementation splits where the running sum first passes half of the part's total. The character that crosses the halfway point still goes to the first part:

```
 A:15 B:7 C:6 D:6 E:5       total 39, half 19.5

 {A B C D E}     running sum: A 15 (<= 19.5)   B 22 (crosses: still first part)
   /       \
 {A B}0   {C D E}1          {C D E}: total 17, half 8.5: C 6, D 12 (crosses)
  / \       /    \
 A   B   {C D}0   E 1
 00  01   /  \    11
         C    D
        100  101

 bits: 15·2 + 7·2 + 6·3 + 6·3 + 5·2 = 90 instead of 39·8 = 312   -> 222 saved
```

Every code is a prefix of no other code (a *prefix code*), so a bit string decodes unambiguously. Shannon-Fano is not always optimal. On `abracadabra` it needs 25 bits where Huffman needs 23.

## Huffman

Count each character and queue one single-leaf tree per character, smallest count first. Then repeatedly dequeue the two smallest trees and join them under a new node whose count is their sum. The first one goes left. When one tree is left, a character's code is its path from the root, `0` for left and `1` for right. Equal counts leave the queue in character order, and a joined tree waits behind the trees with the same count, so the codes are deterministic.

Huffman's codes are optimal: no prefix code with one code per character gives a shorter encoding. The proof is an exchange argument: the two rarest characters can always be siblings at the deepest level.

`abracadabra` (a:5 b:2 r:2 c:1 d:1):

```
 queue, smallest first          the tree             codes
 c:1 d:1 b:2 r:2 a:5                 11              a = 0
 b:2 r:2 cd:2 a:5                  /    \            c = 100
 cd:2 br:4 a:5                  a:5      6           d = 101
 a:5 cdbr:6                             /  \         b = 110
 acdbr:11                            cd:2  br:4      r = 111
                                     /  \  /  \
                                    c   d b    r     23 bits instead of 88

 encoded: 0 110 111 0 100 0 101 0 110 111 0
```

**Decoding** reads the bits from the root down: `0` goes left, `1` goes right, and a leaf yields its character and sends the reader back to the root. A text of one distinct character gets the code `0`.

## LZW

Start with a dictionary of the 256 single characters (codes 0–255). Read the text, extending the current phrase `w` while `w + c` is still in the dictionary. When it isn't, output the code of `w`, add `w + c` as the next code (256, 257, …) and start again from `c`. Repeated phrases get longer and longer codes in the dictionary, and each one is output as a single number. The decoder can rebuild the same dictionary from the codes, so it is never sent.

```
 LZW on "ABABABA"

 w     c    w+c in dict?   output   add
 -     A    yes (A)
 A     B    no             A        AB  = 256
 B     A    no             B        BA  = 257
 A     B    yes (256)
 AB    A    no             256      ABA = 258
 A     B    yes
 AB    A    yes (258)
 ABA   end                 258

 output: A B <256> <258>     4 codes for 7 characters
```

## Costs

n is the text length and k the number of distinct characters (at most 256).

| Step | Shannon-Fano | Huffman | LZW |
|---|---|---|---|
| model | count in a `map`: O(n log k) | count in an array: O(n) | — |
| codes | sort O(k log k), splits O(k²) worst | k − 1 joins into a sorted array: O(k²) | — |
| encode | O(n log k) map lookups | O(n) table lookups, output O(bits) | O(n · L · log D): `map` lookups of phrases of length L in a dictionary of D entries |
| decode | not implemented | O(bits) | not implemented |
| bits saved | O(n) | O(1) | O(codes · D): `searchMap` scans the whole dictionary for each code |

Huffman's tables are bounded by 256 characters, so it is effectively O(n). LZW's dictionary grows with the text and is never reset, and its bits-saved count dominates its time on large files.

## What the program does

[`examples/compression/main.cpp`](../../examples/compression/main.cpp) first compresses `TOBEORNOTTOBEORTOBEORNOT` with all three and prints the encoded output and the codes. Then it asks for file names in a loop. For each file it prints every algorithm's bits saved and time, and for `100.txt` the encoded output as well (Huffman also checks that it decodes back to the text). Type `end`, or end the input, to quit.

Four sample inputs of Lorem-ipsum text are included, next to the program in [`examples/compression/`](../../examples/compression): `100.txt`, `1000.txt`, `10000.txt` and `100000.txt`. The number is the size in characters (the last one is 99,999). The bits saved, from one run:

| File | bits | LZW | Shannon-Fano | Huffman |
|---|---|---|---|---|
| `1000.txt` | 8,000 | 3,279 | 3,568 | 3,733 |
| `10000.txt` | 80,000 | 47,446 | 35,757 | 37,166 |
| `100000.txt` | 799,992 | 588,940 | 357,701 | 371,734 |

On short texts the per-character codes win. On long, repetitive texts LZW pulls ahead (with the caveat about its count above), because its phrases keep getting longer.

```cpp
#include "compression/huffman.h"

huffmanNode* root = buildHuffmanTree("abracadabra");
string codes[256];
huffmanCodes(root, codes);                      // codes['a'] == "0", codes['r'] == "111"
string bits = huffmanEncode("abracadabra", codes);   // 23 bits
string text = huffmanDecode(root, bits);        // "abracadabra"
deleteHuffmanTree(root);
```

## Quirks


## Running

The build copies the sample files next to the program, and the program looks there when a name isn't in the working directory. From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
printf '100.txt\n10000.txt\nend\n' | ./build/default/bin/example-compression
ctest --preset default -R '^test_(shannonFano|LZW|huffman)$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
