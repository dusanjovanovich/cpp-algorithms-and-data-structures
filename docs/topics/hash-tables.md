# 04 · Hash tables

Lab 4: three ways to resolve collisions (external chaining, chaining inside the table, and open addressing), each tried on two kinds of keys: C++ keywords (strings) and phone subscribers (7-digit numbers, up to 1000 of them). Every task also needs a hash function that spreads its keys well.

The library, [`include/hash-tables/`](../../include/hash-tables), is a generic version: a template key/record pair, the shared hash functions and a complete chained table. Each lab has its own non-template `hashObject.h` and `hashTable.h` written for its key type and collision strategy:

```
include/hash-tables/          library: hashObject.h, hashTable.h, chainedHashTable.h, scatterTable.h, linkedList.h
examples/hash-tables/main.cpp the chained table on int keys
labs/hash-tables/
├── 01-chaining-keywords, 02-chaining-subscribers/                  external chaining         (strings, numbers)
├── 03-coalesced-keywords, 04-coalesced-subscribers/                chaining inside the table (strings, numbers)
├── 05-synonym-area-keywords, 06-synonym-area-subscribers/          chaining into a separate synonym area
├── 07-linear-probing-keywords, 08-linear-probing-subscribers/      open addressing, linear probing with step 7
└── 09-quadratic-probing-keywords, 10-quadratic-probing-subscribers/ open addressing, quadratic probing
```

The long-form explanation (good hash functions, load factor, tombstones, clustering) is in [docs/hash-tables.md](../hash-tables.md).

## Headers (library)

| File | Contents |
|---|---|
| [`hashObject.h`](../../include/hash-tables/hashObject.h) | `hashObject<key, record>`: a key and a pointer to its record. `==` compares the record pointers |
| [`hashTable.h`](../../include/hash-tables/hashTable.h) | `hashTable<key, record>`: the hash functions shared by the tables (`h`, `f` for `int`, `double` and `const char*`, the probe step `g`), `getLength`, `getLoadFactor`. No insert or find of its own |
| [`chainedHashTable.h`](../../include/hash-tables/chainedHashTable.h) | `chainedTable<key, record>`: an array of linked lists, the complete table of the library |
| [`scatterTable.h`](../../include/hash-tables/scatterTable.h) | `scatterObject<key, record>`: a slot with a status (empty / deleted / taken), the building block of the open-addressing labs. The table itself is in the labs |
| [`linkedList.h`](../../include/hash-tables/linkedList.h) | `LList<type>`: the chains, with `getHeadNode()` (and the older `getHead()`, `getNext(element)`) for walking them from outside |

## Hash functions

The primary transformation is `h(key) = f(key) mod length`, where `f` turns a key into an unsigned number:

| Key | `f` | Where |
|---|---|---|
| `int` | `abs(i)` | base |
| `double` | the mantissa from `frexp`, stretched from `[0.5, 1)` over the whole `unsigned` range | base |
| `const char*` | `result = (result << 7) ^ c` for each character | base |
| keyword | `Σ key[i] · 2^i` | labs 0401, 0403, 0405, 0407, 0409 |
| phone number | `key mod 1000 + key / 1000`, folding the 7 digits into a 3-digit and a 4-digit part | labs 0402, 0404, 0406, 0408, 0410 |

```
 "for":     'f'·1 + 'o'·2 + 'r'·4 = 102 + 222 + 456 = 780      780 mod 100 = 80
 1234567:   567 + 1234 = 1801                                   1801 mod 1000 = 801
 1000111:   111 + 1000 = 1111  -> 111
 1001110:   110 + 1001 = 1111  -> 111     a collision, used on purpose in the labs
```

## External chaining (`chainedTable`, Lab-0401, 0402)

Every slot is a linked list of the keys that hash to it. A new key goes to the head of its list.

```
 h("int") = 2
 +---+
 | 0 |
 +---+
 | 1 |
 +---+    +-----+   +-------+
 | 2 |--->| int |-->| while |
 +---+    +-----+   +-------+
 | 3 |
 +---+
```

| Member | What it does | Time |
|---|---|---|
| `chainedTable(length)` | `length` empty lists | O(length) |
| `insert(&object)` | adds to the head of list `h(key)` | O(1) |
| `find(key)` | walks list `h(key)` once. Throws `std::runtime_error` if the key isn't there | O(L) for a chain of length L |
| `withdraw(key)` / `withdraw(object)` | finds and unlinks it. The record stays the caller's | O(L) |
| `getLoadFactor()` | α = count / length, the average chain length | O(1) |

The destructor deletes every record still in the table. Space: `length` list heads plus one node per key.

With a good hash the average chain has α keys, so the operations take O(1 + α). `find` walks the chain's nodes once (`LList::getHeadNode`).

```cpp
#include "hash-tables/chainedHashTable.h"

chainedTable<int, double> table(10);
hashObject<int, double> a(1, new double(1.5));
hashObject<int, double> b(11, new double(11.5));   // same slot as 1
table.insert(&a);
table.insert(&b);
double load = table.getLoadFactor();               // 0.2
bool there = table.find(11).isEqualKey(11);        // true
table.withdraw(11);
b.deleteRecord();                                  // withdrawn, so the caller frees it
```

## Chaining inside the table (Lab-0403 to Lab-0406)

No lists: every slot holds one key and the index of the next synonym (`next`, -1 at the end of a chain).

**Without a separate area (0403, 0404).** A key whose home slot is taken walks to the end of that chain, then looks for a free slot with `g(i) = i + 1` and links it in. Chains of different home slots can merge (coalesced hashing):

```
 insert A (h=2), B (h=2), C (h=3)

 slot  key  next
  2    A     3        A's chain: 2 -> 3 -> 4
  3    B     4        C's home 3 holds B, so C follows B's chain to its end
  4    C    -1        and takes the next free slot
```

**With a separate synonym area (0405, 0406).** The table has `2 · length` slots. A key whose home is taken goes to the first free slot of the overflow half `[length, 2·length)`, so the primary area holds only keys in their home slot:

```
 primary area             synonym area
 0 ... 80: for -> 100     100: for -> 101     101: for -> -1      (Lab-0405 inserts "for" three times)
```

| Operation | Time |
|---|---|
| insert | O(L) to reach the chain's end, plus the search for a free slot: O(length) in the worst case |
| find | O(L) along the chain |
| withdraw | O(L). It unlinks a middle synonym, or moves the second synonym into the head slot so the chain still starts at home |

Deleted slots get status 1 and are reused by later inserts.

## Open addressing (Lab-0407 to Lab-0410)

Every key lives in the table itself. On a collision the probe sequence decides where to look next. Slots have three states, and the third matters: a deleted slot (1) must not stop a search, because keys inserted after it may sit further along the sequence.

```
 status: 0 empty   1 deleted   2 taken

 insert: the first slot of the sequence with status < 2
 find:   go along the sequence until the key (status 2), or an empty slot (status 0) = not there
```

| Lab | Probe sequence | Notes |
|---|---|---|
| 0407, 0408 | `p, p+7, p+14, …  (mod length)` | modified linear probing: step 7 instead of 1, so a cluster isn't extended one slot at a time |
| 0409, 0410 | `p, p+3·1², p+3·2², …  (mod length)` | quadratic probing: synonyms jump apart quickly |

```
 Lab-0409: "for" inserted three times, h = 80, length 100

 attempt 0: 80                 taken by the first "for"
 attempt 1: 80 + 3·1 = 83      the second
 attempt 2: 80 + 3·4 = 92      the third
```

| Operation | Time |
|---|---|
| insert, find, withdraw | O(1) expected at a low load factor. In the worst case, O(length) probes |

Linear probing with a step that shares no factor with the length visits every slot. Quadratic probing may visit only part of the table, so an insert into a nearly full table can fail (`findUnoccupied` throws after `length` attempts).

## Tasks

| Folder | Task | What `main` does | Own headers |
|---|---|---|---|
| [Lab-0401](../../labs/hash-tables/01-chaining-keywords) | External chaining, C++ keywords | inserts four keywords, prints the table | `hashObject.h`, `hashTable.h` |
| [Lab-0402](../../labs/hash-tables/02-chaining-subscribers) | External chaining, phone subscribers | five subscribers (two collide in slot 111), withdraws two, finds one | `hashObject.h`, `hashTable.h` |
| [Lab-0403](../../labs/hash-tables/03-coalesced-keywords) | Chaining in the table without a separate synonym area, C++ keywords | inserts, withdraws `for`, finds `while` | `hashObject.h`, `hashTable.h` |
| [Lab-0404](../../labs/hash-tables/04-coalesced-subscribers) | The same, phone subscribers | withdraws a colliding number twice (the second time finds nothing) | `hashObject.h`, `hashTable.h` |
| [Lab-0405](../../labs/hash-tables/05-synonym-area-keywords) | Chaining with a separate synonym area, C++ keywords | `for` three times: the extra copies go to slots 100 and 101 | `hashObject.h`, `hashTable.h` |
| [Lab-0406](../../labs/hash-tables/06-synonym-area-subscribers) | The same, phone subscribers | repeated inserts, two withdrawals | `hashObject.h`, `hashTable.h` |
| [Lab-0407](../../labs/hash-tables/07-linear-probing-keywords) | Open addressing with modified linear probing (step 7), C++ keywords | repeated `for`, withdraw, find | `hashObject.h`, `hashTable.h` |
| [Lab-0408](../../labs/hash-tables/08-linear-probing-subscribers) | The same, phone subscribers | repeated inserts, two withdrawals | `hashObject.h`, `hashTable.h` |
| [Lab-0409](../../labs/hash-tables/09-quadratic-probing-keywords) | Open addressing with quadratic probing, C++ keywords | `for` at 80, 83, 92 | `hashObject.h`, `hashTable.h` |
| [Lab-0410](../../labs/hash-tables/10-quadratic-probing-subscribers) | The same, phone subscribers | repeated inserts, two withdrawals | `hashObject.h`, `hashTable.h` |

**Own headers** are the copies in the lab's folder. Each differs from the library's (the task's code is in it), so the lab includes it from its folder, and everything else from [`include/`](../../include).

Every table supports insert, search, withdraw and printing its current contents.

The tasks are summarized from the course's lab handout (in Serbian).

## Quirks

- The tables don't reject duplicate keys. Inserting the same key again stores another copy (the labs do this on purpose to make collisions).

## Building and running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/lab-hash-tables-09-quadratic-probing-keywords
ctest --preset default -R '^test_(hashObject|hashTable|chainedHashTable|scatterTable|hashLinkedList)$'
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
