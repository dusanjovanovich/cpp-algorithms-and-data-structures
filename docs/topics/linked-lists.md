# 02 · Linked lists

Lab 2: singly linked, doubly linked and static (array-backed) lists, list sorts, polynomials as lists of terms and a self-organizing list. The library, [`include/linked-lists/`](../../include/linked-lists), holds three generic templates. The example, [`examples/linked-lists/main.cpp`](../../examples/linked-lists/main.cpp), is an empty `main`, so the templates are exercised by the tests in [`tests/`](../../tests). Every lab has its own non-template `linkedList.h`, written for that task:

```
include/linked-lists/          library: linkedList.h, doublyLinkedList.h, skipList.h
labs/linked-lists/
├── 01-polynomial-add, 02-polynomial-multiply/                polynomial as a list of terms
├── 03-bubble-sort, 04-selection-sort, 05-insertion-sort/     sorts on a singly linked list
├── 06-static-list-sort, 07-static-doubly-list-sort/          bubble sort on a static singly / doubly linked list
└── 08-self-organizing-list/                                  self-organizing doubly linked list
```

The long-form explanation (invariants, static lists, how a skip list search works) is in [docs/linked-lists.md](../linked-lists.md).

## Headers

| File | Contents |
|---|---|
| [`linkedList.h`](../../include/linked-lists/linkedList.h) | `Node<type>`, `LList<type>`: singly linked list with head and tail pointers |
| [`doublyLinkedList.h`](../../include/linked-lists/doublyLinkedList.h) | `Node<type>`, `DLList<type>`: doubly linked list |
| [`skipList.h`](../../include/linked-lists/skipList.h) | `Node<type>`, `skipList<type>`: sorted skip list with random levels |

Each header defines its own `Node<type>`, so include only one of them per program.

## Singly linked list: `LList<type>`

```
 head                          tail
  |                             |
  v                             v
 +---+---+    +---+---+    +---+---+
 | 3 | o-+--->| 7 | o-+--->| 9 | / |
 +---+---+    +---+---+    +---+---+
 info next
```

| Member | What it does | Time |
|---|---|---|
| `addToHead(x)` | new first node | O(1) |
| `addToTail(x)` | new last node, through the tail pointer | O(1) |
| `deleteFromHead()` | removes and returns the first element. Throws `std::runtime_error` if empty | O(1) |
| `deleteFromTail()` | removes and returns the last element. It walks from the head to the tail's predecessor | O(n) |
| `deleteElement(x)` | removes the first node equal to `x`, if any. Throws if the list is empty | O(n) |
| `isEmpty()`, `showAll()` | empty check, print one element per line | O(1), O(n) |

The destructor frees every node. Space: one node (element + pointer) per element.

`deleteFromTail` is the operation a singly linked list is bad at. The tail pointer finds the last node at once, but its predecessor is reached only by walking from the head:

```
 deleteFromTail()
 search: 3 -> 7 -> (7.next == tail) stop
 +---+---+    +---+---+    +---+---+
 | 3 | o-+--->| 7 | / |    | 9 |   |  <- deleted, tail = 7
 +---+---+    +---+---+    +---+---+
```

```cpp
#include "linked-lists/linkedList.h"

LList<int> list;
list.addToTail(7);
list.addToTail(9);
list.addToHead(3);           // 3 7 9
list.deleteElement(7);       // 3 9
int last = list.deleteFromTail();   // 9, list is 3
```

## Doubly linked list: `DLList<type>`

```
 head                                     tail
  |                                        |
  v                                        v
 +---+---+---+    +---+---+---+    +---+---+---+
 | / | 3 | o-+--->| o | 7 | o-+--->| o | 9 | / |
 |   |   |   |<---+-o |   |   |<---+-o |   |   |
 +---+---+---+    +---+---+---+    +---+---+---+
 prev info next
```

| Member | What it does | Time |
|---|---|---|
| `addToHead(x)`, `addToTail(x)` | new first / last node, fixing the neighbour's back link | O(1) |
| `deleteElement(x)` | unlinks the first node equal to `x` by its own `prev` and `next`, with no predecessor search. Throws if empty | O(n) to find, O(1) to unlink |
| `returnHead()` | the first node, for walking the list from outside | O(1) |
| `isEmpty()` | empty check | O(1) |

Unlinking a middle node touches only its two neighbours:

```
 delete 7:   3.next = 7.next (9)      9.prev = 7.prev (3)

 +---+          +---+          +---+
 | 3 | -------------------------> 9 |
 |   | <------------------------- |  |
 +---+          +---+          +---+
                | 7 |  freed
                +---+
```

## Skip list: `skipList<type>`

A sorted list with extra "express" links. `skipList(maxLevel)` creates a header node with `maxLevel` links. Each inserted node gets level 1, plus one more level for every coin flip that comes up heads (`rand() % 2 == 0`), up to `maxLevel`. On level `k` a node links to the next node that is taller than `k`:

```
 level 2:  H ----------------------> 9 -------------------> /
 level 1:  H --------> 4 ----------> 9 -------------------> /
 level 0:  H --> 1 --> 4 --> 6 ----> 9 --> 12 ------------> /

 isInList(6): level 2: 9 >= 6, drop    level 1: 4 < 6 -> at 4; 9 >= 6, drop
              level 0: 6 >= 6, stop -> next node is 6: found
```

| Member | What it does | Time |
|---|---|---|
| `insert(x)` | searches from the top level down, keeping the last node before `x` on each level, and splices `x` in after each of them up to its random level | O(log n) expected |
| `isInList(x)` | searches from the top level down, moving right while the next element is smaller | O(log n) expected |
| `isEmpty()` | empty check | O(1) |
| `numberOfElements()` | how many elements were inserted | O(1) |
| `valuesOnLevel(k, out)` | writes the elements linked on level `k` into `out`, in order, and returns how many | O(n) |

There is no delete. Space: on average two links per node (`n + n/2 + n/4 + …`), plus the header's `maxLevel`.

Insert is the textbook one: it keeps the predecessors on every level during the search and splices the new node in at each level, which makes it O(log n) expected, as long as `maxLevel` is about log₂ n or more. An equal key goes before the ones already there.

```cpp
#include "linked-lists/skipList.h"

skipList<int> list(4);           // up to 4 levels
for (int x : { 9, 1, 6, 4, 12 })
	list.insert(x);
bool found = list.isInList(6);   // true
```

## Static lists (Lab-0206, Lab-0207)

A static list keeps its nodes in a fixed array, and the `next` (and `prev`) fields are array indexes. Slot 0 is never used, so index 0 means "no node". Free slots are chained into a second list, `lrmp` (*lista raspoloživih mesta*, the list of free places):

```
 linkedList list(5);  then addToTail(9), addToTail(2), addToHead(11)

 slot:     0     1     2     3     4     5
         +----++-----++-----++-----++-----++-----+
 info    |    ||  9  ||  2  || 11  ||     ||     |
 next    |    ||  2  ||  0  ||  1  ||  5  ||  0  |
         +----++-----++-----++-----++-----++-----+
 head = 3 (11 -> 9 -> 2)   tail = 2   lrmp = 4 (4 -> 5)
```

Adding takes the first free slot from `lrmp`, and deleting gives the slot back. Both are O(1) at the head. Deleting at the tail of the singly linked version walks from the head, which is O(n). The doubly linked version (Lab-0207) adds a `prev` index and a `showAllFromTail()`. A list made with the default constructor has no slots and ignores every add.

## Tasks

| Folder | Task | How it is done | Own headers |
|---|---|---|---|
| [Lab-0201](../../labs/linked-lists/01-polynomial-add) | Polynomial as a list of `(exponent, coefficient)` terms, addition | for each term, search the other list for the same exponent. O(n·m) | `linkedList.h` |
| [Lab-0202](../../labs/linked-lists/02-polynomial-multiply) | Polynomial multiplication | every pair of terms, added into the result's term of the same exponent. O(n·m·k), with k result terms | `linkedList.h` |
| [Lab-0203](../../labs/linked-lists/03-bubble-sort) | Bubble sort on a singly linked list | swaps adjacent **nodes** by relinking them (`swapNodes(pred, cur, succ)`). O(n²) | `linkedList.h` |
| [Lab-0204](../../labs/linked-lists/04-selection-sort) | Selection sort | finds the minimum of the rest and swaps the **values**. O(n²) | `linkedList.h` |
| [Lab-0205](../../labs/linked-lists/05-insertion-sort) | Insertion sort | shifts larger values one node to the right, each step through a predecessor search from the head. O(n³) | `linkedList.h` |
| [Lab-0206](../../labs/linked-lists/06-static-list-sort) | Bubble sort on a static singly linked list | value swaps. Each pass stops before the part already sorted. O(n²) | `linkedList.h` |
| [Lab-0207](../../labs/linked-lists/07-static-doubly-list-sort) | Bubble sort on a static doubly linked list | the same on the doubly linked static list. O(n²) | `linkedList.h` |
| [Lab-0208](../../labs/linked-lists/08-self-organizing-list) | Self-organizing doubly linked list | `getToStart(x)` moves a found element to the head (move to front), `getTransp(x)` swaps it with its predecessor (transposition). O(n) each | `linkedList.h` |

**Own headers** are the copies in the lab's folder. Each differs from the library's (the task's code is in it), so the lab includes it from its folder, and everything else from [`include/`](../../include).

All sorts are ascending, and they print the list after every pass (it's the lab's debug output). Polynomial terms are kept in the order they were added, not sorted by exponent.

Bubble sort by relinking (Lab-0203) moves the larger node one step right, without copying values:

```
 pred      cur       succ                pred      succ      cur
 +---+    +----+    +---+                +---+    +---+    +----+
 | 2 |--->| 11 |--->| 1 |--->...   =>    | 2 |--->| 1 |--->| 11 |--->...
 +---+    +----+    +---+                +---+    +---+    +----+
 pred.next = succ    succ.next = cur    cur.next = old succ.next
```

The two self-organizing strategies of Lab-0208, on the list `13 12 11 22 24 26` after reading 22:

```
 move to front (getToStart(22)):   22 13 12 11 24 26
 transposition (getTransp(22)):    13 12 22 11 24 26      <- what main runs
```

Move to front reacts at once to a change in what is read often. Transposition moves an element up one step per read, so it needs many reads but a rare read barely disturbs the order.

The tasks are summarized from the course's lab handout (in Serbian). The handout also has a sparse-matrix task that isn't in this folder.

## Quirks

- The example, `examples/linked-lists/main.cpp`, has an empty `main`.
- The skip list's level comes from `rand()` without a seed, so a run builds the same levels every time.

## Building and running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/lab-linked-lists-08-self-organizing-list
ctest --preset default -R '^test_(linkedList|doublyLinkedList|skipList)$'   # the library headers
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
