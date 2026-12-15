# 11 · Tries

A trie (prefix tree) of lowercase words, in [`trie.h`](../../include/tries/trie.h). Every node has a fixed array of 26 children, one per letter `a` to `z`, and a flag that marks the end of a word. The path from the root to a node spells a prefix, so words that start the same share their first nodes. A trie answers "is this a word?" and "which words start with this?" in time that depends on the word's length, not on how many words there are.

| File | Contents |
|---|---|
| [`trie.h`](../../include/tries/trie.h) | `trieNode` (26 child pointers and `isEnd`), `trie` |
| [`examples/tries/main.cpp`](../../examples/tries/main.cpp) | the demo |

The header carries `// @section` markers (`trie-insert`, `trie-search`, `trie-prefix`, …). The long-form explanation, with a comparison to hash tables and search trees, is in [docs/trie.md](../trie.md).

## Structure

```
 to tea ted ten in inn

            (root)
           /      \
          t        i
         / \       |
        o*  e      n*
          / | \    |
         a* d* n*  n*

 * a word ends here (isEnd)
```

Inside a node, a child is found by indexing, not by searching: `children[letter - 'a']`.

```
 node "te"
 +---+---+---+---+---+---+---+---+-----+---+---+---+-------+
 | a | b | c | d | e | … | m | n |  …  | t | … | z | isEnd |
 +-|-+---+---+-|-+---+---+---+-|-+-----+---+---+---+-------+
   v           v               v                     false
 "tea"*      "ted"*          "ten"*
```

## Operations

**`insert(word)`** follows the word's letters from the root while their nodes exist, adds a node for each letter that is missing, and marks the last node as an end. It returns false if the word was already there, and throws `std::invalid_argument` for anything but `a`–`z`.

```
 insert "tex" into the trie above
 root -t-> t -e-> e -x-> (missing: new node) -> mark isEnd        1 node added
 insert "te"
 root -t-> t -e-> e (exists) -> mark isEnd                        0 nodes added: a prefix becomes a word
```

**`search(word)`** follows the letters from the root. A missing letter (`tx`), or a final node where no word ends (`te` above), means the word is not there.

**`wordsWithPrefix(prefix, words, capacity)`** walks down to the prefix's node, then visits everything under it depth first, with the letters in order. A word is recorded before the children of its node, so a word comes before the longer words it starts, and the whole list comes out alphabetical. It fills up to `capacity` slots and returns how many words there are in all, so the caller can tell when the array was too small.

```
 wordsWithPrefix("te"):  find "te" -> e
   e: not an end
   a -> "tea"*   d -> "ted"*   n -> "ten"*         -> tea ted ten
```

## API and costs

L is the length of the word or prefix, and m the number of nodes under the prefix's node.

| Member | What it does | Time |
|---|---|---|
| `insert(word)` | adds the word. False if it was there | O(L) |
| `search(word)` | is it a word | O(L) |
| `find(prefix)` | the node the prefix leads to, or `nullptr` | O(L) |
| `wordsWithPrefix(prefix, words, capacity)` | the words under the prefix, alphabetical | O(L + 26·m + total output length) |
| `print()` | every word, alphabetical | O(26 · nodes) |
| `size()`, `isEmpty()`, `returnRoot()` | queries | O(1) |

**Space.** Each node holds 26 pointers whether it uses them or not, about 216 bytes on a 64-bit machine. The six demo words need 10 nodes (root included), about 2 KB. The array buys O(1) child lookup and alphabetical order for free. A map or a sorted list of children per node would save memory, and a compressed (radix) trie would also merge chains of single children.

```cpp
#include "tries/trie.h"

trie words;
for (const string& w : { "to", "tea", "ted", "ten", "in", "inn" })
	words.insert(w);
bool found = words.search("ted");          // true
bool prefix = words.search("te");          // false: only a prefix

string list[10];
long n = words.wordsWithPrefix("te", list, 10);   // 3: tea ted ten
```

## What the program does

[`examples/tries/main.cpp`](../../examples/tries/main.cpp) builds the trie above and prints its six words. It searches for a word (`tea`), a prefix that is no word (`te`), a missing word (`tex`) and `inn`, lists the words under `te`, `i` and `tx`, then adds `te` as a word of its own and lists `te` again: `te tea ted ten`.

## Running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/example-tries
ctest --preset default -R '^test_trie$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
