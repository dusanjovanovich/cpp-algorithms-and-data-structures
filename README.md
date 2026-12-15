# C++ algorithms and data structures

<!-- CI badge, once the repository is on GitHub (replace OWNER):
[![CI](https://github.com/OWNER/cpp-algorithms-and-data-structures/actions/workflows/ci.yml/badge.svg)](https://github.com/OWNER/cpp-algorithms-and-data-structures/actions/workflows/ci.yml)
-->

Header-only C++17 templates of the classic data structures and algorithms, written from scratch without the STL containers, each with tests, a runnable example and a page that explains it.

## Tour

| # | Topic | Headers | Explainer | Tests | Example |
|---|---|---|---|---|---|
| 01 | [Arrays](docs/topics/arrays.md) | [`arrayImplementation.h`](include/arrays/arrayImplementation.h) | — | [arrayImplementation](tests/test_arrayImplementation.cpp) | [`main.cpp`](examples/arrays/main.cpp) |
| 02 | [Linked lists](docs/topics/linked-lists.md) | [`linkedList.h`](include/linked-lists/linkedList.h), [`doublyLinkedList.h`](include/linked-lists/doublyLinkedList.h), [`skipList.h`](include/linked-lists/skipList.h) | [linked lists](docs/linked-lists.md) | [linkedList](tests/test_linkedList.cpp), [doublyLinkedList](tests/test_doublyLinkedList.cpp), [skipList](tests/test_skipList.cpp) | [`main.cpp`](examples/linked-lists/main.cpp) |
| 03 | [Stacks and queues](docs/topics/stacks-queues.md) | [`Stack.h`](include/stacks-queues/Stack.h), [`Queue.h`](include/stacks-queues/Queue.h), [`Deque.h`](include/stacks-queues/Deque.h), [`Queues.h`](include/stacks-queues/Queues.h) | [stacks and queues](docs/stacks-queues.md) | [Stack](tests/test_Stack.cpp), [Queue](tests/test_Queue.cpp), [Deque](tests/test_Deque.cpp), [Queues](tests/test_Queues.cpp), [stackList](tests/test_stackList.cpp), [queueList](tests/test_queueList.cpp), [dequeueList](tests/test_dequeueList.cpp) | [`main.cpp`](examples/stacks-queues/main.cpp) |
| 04 | [Hash tables](docs/topics/hash-tables.md) | [`hashObject.h`](include/hash-tables/hashObject.h), [`hashTable.h`](include/hash-tables/hashTable.h), [`chainedHashTable.h`](include/hash-tables/chainedHashTable.h), [`scatterTable.h`](include/hash-tables/scatterTable.h), [`linkedList.h`](include/hash-tables/linkedList.h) | [hash tables](docs/hash-tables.md) | [hashObject](tests/test_hashObject.cpp), [hashTable](tests/test_hashTable.cpp), [chainedHashTable](tests/test_chainedHashTable.cpp), [scatterTable](tests/test_scatterTable.cpp), [hashLinkedList](tests/test_hashLinkedList.cpp) | [`main.cpp`](examples/hash-tables/main.cpp) |
| 05 | [Trees and heaps](docs/topics/trees.md) | [`binaryTree.h`](include/trees/binaryTree.h), [`staticTree.h`](include/trees/staticTree.h), [`treeAlgorithms.h`](include/trees/treeAlgorithms.h), [`avlTree.h`](include/trees/avlTree.h), [`redBlackTree.h`](include/trees/redBlackTree.h), [`bTree.h`](include/trees/bTree.h), [`heapTree.h`](include/trees/heapTree.h), [`heapAlgorithms.h`](include/trees/heapAlgorithms.h) | [search trees](docs/binary-search-tree.md), [AVL](docs/avl-tree.md), [red-black](docs/red-black-tree.md), [B-trees](docs/b-tree.md), [heaps](docs/heaps.md) | [binaryTree](tests/test_binaryTree.cpp), [staticTree](tests/test_staticTree.cpp), [treeAlgorithms](tests/test_treeAlgorithms.cpp), [avlTree](tests/test_avlTree.cpp), [redBlackTree](tests/test_redBlackTree.cpp), [bTree](tests/test_bTree.cpp), [heapTree](tests/test_heapTree.cpp), [heapAlgorithms](tests/test_heapAlgorithms.cpp) | [`main.cpp`](examples/trees/main.cpp) |
| 06 | [Graphs](docs/topics/graphs.md) | [`linkedGraph.h`](include/graphs/linkedGraph.h), [`graphAlgorithms.h`](include/graphs/graphAlgorithms.h) | [graph algorithms](docs/graph-algorithms.md), [spanning trees](docs/minimum-spanning-trees.md) | [linkedGraph](tests/test_linkedGraph.cpp), [graphAlgorithms](tests/test_graphAlgorithms.cpp), [staticGraph](tests/test_staticGraph.cpp) | [`main.cpp`](examples/graphs/main.cpp) |
| 07 | [Disjoint sets](docs/topics/disjoint-sets.md) | [`disjointTree.h`](include/disjoint-sets/disjointTree.h), [`disjointList.h`](include/disjoint-sets/disjointList.h), [`disjointSets.h`](include/disjoint-sets/disjointSets.h), [`graphImplementation.h`](include/disjoint-sets/graphImplementation.h) | [disjoint sets](docs/disjoint-sets.md) | [disjointTree](tests/test_disjointTree.cpp), [disjointList](tests/test_disjointList.cpp), [disjointSets](tests/test_disjointSets.cpp), [graphImplementation](tests/test_graphImplementation.cpp) | [`main.cpp`](examples/disjoint-sets/main.cpp) |
| 08 | [Minimum spanning trees](docs/topics/spanning-trees.md) | [`primAlgorithm.h`](include/spanning-trees/primAlgorithm.h), [`kruskalAlgorithm.h`](include/spanning-trees/kruskalAlgorithm.h) | [spanning trees](docs/minimum-spanning-trees.md) | [primAlgorithm](tests/test_primAlgorithm.cpp), [kruskalAlgorithm](tests/test_kruskalAlgorithm.cpp) | [`main.cpp`](examples/spanning-trees/main.cpp) |
| 09 | [Sorting](docs/topics/sorting.md) | [`sortingAlgorithms.h`](include/sorting/sortingAlgorithms.h) | [sorting](docs/sorting.md) | [sortingAlgorithms](tests/test_sortingAlgorithms.cpp) | [`main.cpp`](examples/sorting/main.cpp) |
| 10 | [Lossless compression](docs/topics/compression.md) | [`shannonFano.h`](include/compression/shannonFano.h), [`huffmanTree.h`](include/compression/huffmanTree.h), [`huffman.h`](include/compression/huffman.h), [`LZW.h`](include/compression/LZW.h) | [compression](docs/compression.md) | [shannonFano](tests/test_shannonFano.cpp), [huffman](tests/test_huffman.cpp), [LZW](tests/test_LZW.cpp) | [`main.cpp`](examples/compression/main.cpp) |
| 11 | [Tries](docs/topics/tries.md) | [`trie.h`](include/tries/trie.h) | [tries](docs/trie.md) | [trie](tests/test_trie.cpp) | [`main.cpp`](examples/tries/main.cpp) |
| 12 | [Segment trees](docs/topics/segment-trees.md) | [`segmentTree.h`](include/segment-trees/segmentTree.h) | [segment trees](docs/segment-tree.md) | [segmentTree](tests/test_segmentTree.cpp) | [`main.cpp`](examples/segment-trees/main.cpp) |

Headers are in [`include/`](include), one folder per topic, and code includes them from there: `#include "trees/avlTree.h"`. The course's lab tasks are in [`labs/`](labs), [`starters/`](starters) has exercise versions of some headers, and [`docs/`](docs) the long explanations. Build everything with `cmake --preset default && cmake --build --preset default`, or just `make`.

## About

Classic data structures and algorithms in C++, built from scratch without the STL containers: lists, stacks and queues, hash tables, search trees (plain, AVL, red-black, B-tree), heaps, graphs and their algorithms, union-find, minimum spanning trees, sorting, compression, tries and segment trees.

Most of this started as lab work for the Data Structures course (*Strukture podataka*) at the Faculty of Electronic Engineering in Niš, in 2017. Since then it has been made portable (CMake, tests and CI in place of the original Visual Studio solutions), fixed topic by topic, reorganized into a library with examples and labs, and extended with the newer structures. [CHANGELOG.md](CHANGELOG.md) has the history.

Each topic has a page in [docs/topics/](docs/topics) with what each header contains, the public API, the time and space cost of every operation, worked examples drawn in plain text, a usage snippet and the list of lab tasks. Longer explanations of each structure (how it works, its invariants, a fully worked example) are in [docs/](docs).

## Topics

```
 linear structures           hashing        hierarchical
 -----------------           -------        ------------
 01 arrays                   04 hash        05 trees & heaps ---+
 02 linked lists                tables          |               |
 03 stacks & queues                             v               v
        |                                   06 graphs       11 tries
        |                                       |           12 segment trees
        |                         +-------------+------------+
        v                         v                          v
 09 sorting              07 disjoint sets  -->  08 minimum spanning
 10 lossless compression                          trees
```

| # | Topic | What's inside |
|---|---|---|
| 01 | [01 arrays](docs/topics/arrays.md) | An array with a chosen first index, polynomials as coefficient arrays (add, subtract, multiply, divide, derive), 3D vectors, matrices, a radix sort of numbers stored digit by digit |
| 02 | [02 linked lists](docs/topics/linked-lists.md) | Singly and doubly linked lists, a skip list, static (array-backed) lists, list sorts, polynomials as term lists, a self-organizing list |
| 03 | [03 stacks and queues](docs/topics/stacks-queues.md) | Array and linked stacks, circular queues and deques, two stacks in one array, postfix evaluation, infix to postfix and prefix |
| 04 | [04 hash tables](docs/topics/hash-tables.md) | External chaining, chaining inside the table (with and without a synonym area), open addressing with linear and quadratic probing |
| 05 | [05 trees and heaps](docs/topics/trees.md) | Binary search trees (pointer and array based), three deletions, traversals, AVL, red-black and B-trees, binary and d-ary heaps, heapify and heap sort |
| 06 | [06 graphs](docs/topics/graphs.md) | Adjacency lists and matrices, degrees, strong connectivity, BFS, DFS, topological sort, Dijkstra, Prim, Kruskal |
| 07 | [07 disjoint sets](docs/topics/disjoint-sets.md) | Union-find with union by rank and path compression (array and linked versions), connected components |
| 08 | [08 minimum spanning trees](docs/topics/spanning-trees.md) | Prim's (binary heap, decrease-key) and Kruskal's (sorted edges, union-find) algorithms, timed |
| 09 | [09 sorting](docs/topics/sorting.md) | Bubble, selection, insertion, merge, quick, counting, bucket and radix sort, benchmarked from 10 to 10 million elements |
| 10 | [10 lossless compression](docs/topics/compression.md) | Shannon-Fano, Huffman (with decoding) and LZW on the same texts |
| 11 | [11 tries](docs/topics/tries.md) | A trie of lowercase words: insert, search, the words with a prefix in alphabetical order |
| 12 | [12 segment trees](docs/topics/segment-trees.md) | Range sums, minimums and maximums with point updates in O(log n) |

## Building and testing

There are no dependencies beyond a C++17 compiler and CMake 3.21 or newer.

### CMake presets

```bash
cmake --preset default                # configure a Release build in build/default/
cmake --build --preset default        # build the examples, labs, tests and starters
ctest --preset default                # run the tests

cmake --preset debug-sanitize         # the same in Debug under AddressSanitizer and UndefinedBehaviorSanitizer
cmake --build --preset debug-sanitize
ctest --preset debug-sanitize
```

Every program lands in `build/<preset>/bin/`: `example-<topic>` for each example (`example-trees`, `example-graphs`, …), `lab-<topic>-<lab>` for each lab (`lab-trees-11-mirror-tree`), and `test_<name>` for each test. CMake finds them by itself: any `examples/<topic>/main.cpp` and `labs/<topic>/<lab>/main.cpp` is one program, so a new lab needs no build file. Pick the compiler with `CXX=g++ cmake --preset default` on a fresh build folder.

Each library topic is also an INTERFACE target, `cppads::trees`, `cppads::graphs` and so on, for a project that adds this one with `add_subdirectory` (which then builds only those targets; `CPPADS_BUILD_PROGRAMS` turns the rest on).

### Make

`make` is a thin wrapper around the presets:

```bash
make                         # cmake --preset default, then build
make test                    # build, then ctest
make sanitize                # build and test with the debug-sanitize preset
make check-starter-trees     # build a starter's check and run it (see Starters and solutions)
make clean                   # remove build/
```

`make test PRESET=debug-sanitize` picks another preset.

### Visual Studio

Open the repository folder in Visual Studio 2022 or newer (File > Open > Folder). It reads `CMakePresets.json`: pick the `msvc` preset (or `default`), then any example, lab or test from the target list, and run it with `Ctrl+F5`. From a Developer Command Prompt the same preset works on the command line:

```bat
cmake --preset msvc
cmake --build --preset msvc
ctest --preset msvc
```

The programs are then in `build\msvc\bin\Release\`.

### Continuous integration

[`.github/workflows/ci.yml`](.github/workflows/ci.yml) builds and tests on Linux (GCC and Clang) and Windows (MSVC) on every push, and repeats the Linux runs under the sanitizers. macOS (Clang, with the sanitizers too) runs only when the workflow is started by hand, because GitHub's free macOS runners are often unavailable; on a Mac, `make test` and `make sanitize` are the same check. A docs job runs [`scripts/check_links.py`](scripts/check_links.py) (every relative link and anchor in the Markdown resolves) and [`scripts/check_snippets.py`](scripts/check_snippets.py) (the usage snippets compile); both run locally too.

## Layout

```
include/<topic>/            the library: one copy of each header, included as "<topic>/<header>.h"
examples/<topic>/main.cpp   each topic's demo or benchmark
labs/<topic>/<nn>-<slug>/   a lab task: its main.cpp, plus the headers it changes
starters/<topic>/           exercise versions of some library headers
tests/                      one assert program per header, plus three helpers
docs/                       the explainers, and docs/topics/ with one reference page per topic
```

The topics are `arrays`, `linked-lists`, `stacks-queues`, `hash-tables`, `trees` (trees and heaps), `graphs`, `disjoint-sets`, `spanning-trees`, `sorting`, `compression`, `tries` and `segment-trees`.

- **A library next to the labs.** `include/` holds the generic structures (`linkedGraph.h`, `binaryTree.h`, …). In the course every lab was its own small solution with a *copy* of those headers, extended for that task. A lab folder keeps only the copies that differ from the library, and includes everything else from `include/`. The topic pages list each lab's own headers.
- **Header-only templates.** The structures are class templates (`binaryTree<type>`, `linkedGraph<type, weight>`, `dHeap<type>`, …) defined entirely in their headers. A program includes the header and nothing needs linking.
- **`tests/`** has one `assert`-based program per header, `test_<header>.cpp`. The tests include the headers from the include root, check hand-computed cases and, for the newer structures, random sequences against `std::set` or a brute force. The asserts stay on in Release builds too. The helpers are `capture.h` (captures what a function prints), `graphOf.h` (builds a graph from `"A-B A-C:4"`) and `treeSpec.h` (writes a tree's shape as `"8(4,12)"`).

## Starters and solutions

[`starters/`](starters) has exercise versions of eleven library headers, for practice (and for Graphed's exercise pages). Each is a copy of the library header with some functions replaced by a `// TODO <section>` stub that says what to write, gives a one-line hint and returns a placeholder, so the file compiles as it is. The library header in `include/` is the solution.

| Starter | To write |
|---|---|
| [`graphs/graphAlgorithms.h`](starters/graphs/graphAlgorithms.h) | `dfs`; the drain loop and cycle report of `topologicalSort` |
| [`graphs/linkedGraph.h`](starters/graphs/linkedGraph.h) | `deleteNode` |
| [`trees/binaryTree.h`](starters/trees/binaryTree.h) | `deleteByCopyingSuccessor` |
| [`trees/avlTree.h`](starters/trees/avlTree.h) | `remove` |
| [`trees/redBlackTree.h`](starters/trees/redBlackTree.h) | the delete fix-up, `removeFixup` |
| [`trees/heapAlgorithms.h`](starters/trees/heapAlgorithms.h) | `heapify`, `heapSort` |
| [`trees/bTree.h`](starters/trees/bTree.h) | `deleteFrom` with `borrowFromLeft`, `borrowFromRight`, `merge` and `fixChild` |
| [`tries/trie.h`](starters/tries/trie.h) | `wordsWithPrefix`, and a `remove` the library doesn't have |
| [`compression/huffman.h`](starters/compression/huffman.h) | `huffmanEncode`, `huffmanDecode` |
| [`disjoint-sets/disjointTree.h`](starters/disjoint-sets/disjointTree.h) | `Union`, by rank |
| [`segment-trees/segmentTree.h`](starters/segment-trees/segmentTree.h) | `update` |

The default build compiles every starter (the `starters` target). To check one, build the topic's library tests against it: `make check-starter-<topic>`, with the topic `graphs`, `trees`, `tries`, `compression`, `disjoint-sets` or `segment-trees`. That builds `tests/` with `starters/` ahead of `include/` on the include path and runs them, and it passes once the TODOs are done. `ctest --test-dir build/default -L starters` runs all six. The ordinary test run leaves them out, since they fail until completed.

## Design rule

**A structure's defining operations are class members, and the algorithms that use a structure are free function templates in `<name>Algorithms.h`.**

So `linkedGraph` has `addNode`, `addEdge`, `findNode` and `deleteNode`, and `bfs`, `dfs`, `topologicalSort`, `dijkstra`, `prim` and `kruskal` live in [`graphAlgorithms.h`](include/graphs/graphAlgorithms.h). In the same way, `binaryTree`, `avlTree` and `redBlackTree` keep insert and delete, and the traversals and search are in [`treeAlgorithms.h`](include/trees/treeAlgorithms.h). `dHeap` keeps insert and extract, and `heapify` and `heapSort` on a plain array are in [`heapAlgorithms.h`](include/trees/heapAlgorithms.h). The sorts over `Array` are in [`sortingAlgorithms.h`](include/sorting/sortingAlgorithms.h).

This is how the STL separates containers from `<algorithm>`. The classes stay small and each one keeps its own invariant. An algorithm uses only the public interface (`returnRoot()`, `firstNode()`, …), so one `inOrder` serves all three pointer trees. The 2017 code predates the rule in places (`linkedGraph` still has its original traversal members), and those are kept as they were.

## Section markers

Some headers carry comment lines of the form

```cpp
// @section rb-insert
```

Each marker names the code that follows it, up to the next marker. Some files end with an `end` marker. They are there for **Graphed**, a separate app that copies these headers and splits them into sections by the markers. To the compiler they are ordinary comments.

They are in the headers that Graphed uses: `include/trees/` (`binaryTree.h`, `treeAlgorithms.h`, `avlTree.h`, `redBlackTree.h`, `bTree.h`, `heapTree.h`, `heapAlgorithms.h`), `include/stacks-queues/Queues.h` (used by the trees and the graphs), `include/graphs/` (`linkedGraph.h`, `graphAlgorithms.h`), `include/disjoint-sets/disjointTree.h`, `include/compression/` (`huffman.h`, `huffmanTree.h`), `include/tries/trie.h` and `include/segment-trees/segmentTree.h`. The starters keep the markers of the headers they copy. **Keep every marker line exactly as it is**: renaming, moving or removing one changes what Graphed copies. Changes that leave the marker lines alone (comments elsewhere, docs, tests) need nothing on the Graphed side.

## Known quirks

These are documented where they apply, and are not bugs in the data structures themselves:

- **Counting sort allocates its whole value range** (the sorting benchmark, in `examples/arrays` and `examples/sorting`). The benchmark's last round asks for a billion counters, 8 GB on 64-bit macOS and Linux. See [09](docs/topics/sorting.md#quirks).
- **`binaryTree::insert` puts a duplicate key on the left.** The AVL, red-black and B-trees ignore duplicates instead. See [05](docs/topics/trees.md#quirks).
- **`disjointTree.h` breaks equal-rank ties by hanging the first root under the second**, as Graphed does. See [07](docs/topics/disjoint-sets.md#how-it-works).

## Notes

- Code comments are partly in Serbian, the language of the course.
- The lab handouts aren't included, since they belong to the course. Each topic page has an English summary of every task.

## License

MIT, see [LICENSE](LICENSE).
