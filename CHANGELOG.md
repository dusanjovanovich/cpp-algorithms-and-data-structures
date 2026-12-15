# Changelog

What changed since the collection was written in 2017, from the git history. Short hashes point to the commits, whose messages have the details.

## Unreleased: reorganized for GitHub

**Layout.** One library, with examples and labs next to it:

| Folder | Holds |
|---|---|
| `include/<topic>/` | one copy of each library header, included from one root as `"trees/avlTree.h"` |
| `examples/<topic>/main.cpp` | each topic's former base project demo |
| `labs/<topic>/<nn>-<slug>/` | a lab's `main.cpp` and only the headers that differ from the library |
| `starters/<topic>/` | exercise versions of eleven headers, with `// TODO` stubs |
| `tests/` | the tests, including from the same root |
| `docs/`, `docs/topics/` | the explainers, and the former topic READMEs |

The topics are `arrays`, `linked-lists`, `stacks-queues`, `hash-tables`, `trees`, `graphs`, `disjoint-sets`, `spanning-trees`, `sorting`, `compression`, `tries` and `segment-trees`. Files moved with `git mv`, so `git log --follow` shows their history. Duplicates are gone: `Queues.h` (05 and 06 had identical copies), 01's and 09's identical `arrayImplementation.h` and `sortingAlgorithms.h`, the labs' `Queues.h` copies that only lacked the section markers, and 10's empty `binaryTree.h`.

**Build.** CMake 3.20+ with `CMakePresets.json` (`default`, `debug-sanitize`, `msvc`), an INTERFACE target per topic, one executable per example and lab found by a glob, and CTest for the tests, with asserts on in Release too. The Makefile is a thin wrapper around the presets. GitHub Actions builds and tests on GCC and Clang (Linux), Clang (macOS) and MSVC (Windows), and runs the sanitizers on Linux and macOS. Visual Studio opens the folder with CMake.

**Removed.** Every `.sln`, `.vcxproj` and `.vcxproj.filters`, `stdafx.h` and `stdafx.cpp`, `targetver.h`, the generated `ReadMe.txt` files and `compat/`. Sources use `main` instead of `_tmain`, and no longer end with `system("pause")`.

**Renamed** (misspellings): `bredthTraversal` → `breadthTraversal`, `itterativePreorder`, `itterativeInorder`, `itterativePostorder` → `iterative…`, `addLinkes` → `addLinks`, `mstContructKruskal` → `mstConstructKruskal`, `shannonFanno` and `shannonFannoCompress` → `shannonFano…`, `addCoefficent` → `addCoefficient` (with `resultCoefficient`, `returnCoefficient`), `momentumOfTree` → `momentOfTree`, and typos in comments and sample strings.

**Fixed.**

- Shannon-Fano's bits saved counts 1-bit codes too: `AAAAABC` saves 47 bits, not 12.
- Kruskal in `graphAlgorithms.h` sorts its edges with a stable merge sort, O(E log E) instead of the O(E²) insertion sort, in the same tie order.
- `staticTree::insert` returns `false` for a key it can't store (the array is full or the key's slot is past its end) instead of dropping it silently.
- `skipList::insert` splices the node in on each level, O(log n) expected, instead of rebuilding every link recursively.
- `chainedTable::find` walks the chain once, O(L) instead of O(L²). The linked stack, queue and deque labs (03) are O(1) per operation, except the deque's `dequeueTail`.
- Union by rank in 07 (`disjointTree.h`, `disjointSets.h`, `disjointList.h`) breaks equal-rank ties as Graphed does: the first root goes under the second, whose rank grows by one. It used to be the other way round.
- The 07 benchmark builds its graphs in O(V) through an index of node pointers, uses `disjointTree.h`, and times each round; all six rounds, up to 1,000,000 nodes, finish in seconds.

## Unreleased: documentation

- Every topic README rewritten against the code: what each header contains, the public API, time and space per operation, plain-text diagrams and traces checked against the programs' output, a usage example, and the labs with what each one does. Fixed READMEs that named files or tasks the code doesn't have: 01's and 03's base projects, 02's Lab-0208 (a self-organizing list), 01's Lab-0102/0103 (multiply and subtract the other way round), 07's example forest, 08's "same graphs", 10's Shannon-Fano codes.
- Root README: all 12 topics, building and testing on any platform and in Visual Studio, the layout, the design rule, the `// @section` markers and the known quirks.
- `docs/`: a longer explainer per structure.
- This changelog.

## New structures and algorithms (2026)

| Commit | Topic | Added |
|---|---|---|
| bb4da9e | 05 | `dHeap`: d-ary min and max heaps on `siftUp` / `siftDown`; `heapAlgorithms.h` with `heapify` and `heapSort` |
| 4ed1e98 | 05 | `bTree`: a B-tree of any order m ≥ 3 with search, insert (splitting) and delete (borrowing and merging) |
| 47778c7 | 11 | `trie`: lowercase words with insert, search and an alphabetical prefix listing, as a new project |
| 8108947 | 06 | `graphAlgorithms.h`: BFS, DFS, topological sort, Dijkstra, Prim and Kruskal as free functions, with an indexed priority queue and union-find; `linkedGraph` keeps nodes and edges in insertion order |
| 93b996e | 05 | `treeAlgorithms.h`: pre-, in-, post- and level-order traversals and search as free functions; `binaryTree::deleteByCopyingSuccessor` |
| 8b75713 | 10 | Huffman coding (`huffmanTree.h`, `huffman.h`) with encoding and decoding, next to Shannon-Fano and LZW |
| 3cc429f | 12 | `segmentTree`: range sums, minimums and maximums with point updates, as a new project |
| bca6c08 | 05 | `avlTree`: height-balanced search tree with the four rotations |
| e2597ac | 05 | `redBlackTree`: insert and delete with their fix-ups, parent links |

Docs that came with them: d269aa5 (topics 11 and 12 in the map and table), 0f8f4cd (section markers in `disjointTree.h`), 9fa207e (the new headers in the 05 and 06 READMEs and demos).

## Fixes per topic (2026)

| Commit | Topic | Fixed |
|---|---|---|
| 43b2f3f | 01 arrays | `Array` constructor, copy and assignment; bubble sort lost elements, merge and quick sort were empty, bucket sort allocated one bucket per value, radix sort never wrote back; polynomial division and derivative; matrix copies and products |
| ec0073b | 02 linked lists | list templates that compile when used; the doubly linked list's empty check and middle delete; the skip list's links and a working insert; lab sorts that crash or never end |
| eaa8b12 | 03 stacks and queues | queues and deques that compile; dequeue checking full instead of empty; shared-array stacks running out of bounds; postfix evaluation of 0, 9 and multi-digit numbers; infix conversion with equal priorities |
| 02372e2 | 04 hash tables | a destructor that looped forever; string keys compared as pointers; withdrawn and deleted slots in chaining and open addressing; probes that never moved or ran past the table |
| 6746519 | 05 trees and heaps | `binaryTree` search and all three deletions; `staticTree` storing 0, its traversals and deletion; heap sort and heap merge; lab metrics that double-counted |
| 7500661 | 06 graphs | graphs that free their memory; `deleteNode` on a missing node; edge weights; Kahn's topological sort that detects a cycle; `staticGraph` lookups and deletion |
| 468dd60 | 07 disjoint sets | node values used as out-of-range indexes; both implementations behind one interface again; leaks and uninitialized representatives |
| 5c8c57e | 08 minimum spanning trees | Kruskal's comparator that left the edge order undefined; Prim's output order; leaks in both and in the benchmark |
| 2394f61 | 09 sorting | the same array and sort fixes as 01, where the headers came from |
| e1539d0 | 10 lossless compression | Shannon-Fano codes that weren't prefix-free and a bits-saved loop that never ended; LZW's dictionary copy per lookup and code 255; unsafe input and leaks in the program |

## Portable build (2026)

- 0ca2f0a: a Makefile that finds and builds every project and lab with clang or g++, `make test` running assert programs under AddressSanitizer and UndefinedBehaviorSanitizer, and `compat/` stand-ins for `<tchar.h>` and `<SDKDDKVer.h>`, so the Visual Studio sources build unchanged off Windows.

## 2017 baseline

- 2305bb7: the collection as written for the Data Structures course at the Faculty of Electronic Engineering in Niš: Visual Studio 2017 solutions for topics 01–10 (arrays, linked lists, stacks and queues, hash tables, trees and heaps, graphs, disjoint sets, minimum spanning trees, sorting, compression).
