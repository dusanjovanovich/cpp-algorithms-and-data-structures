# Linked lists

Code: [02 linked lists](topics/linked-lists.md): `linkedList.h`, `doublyLinkedList.h`, `skipList.h`, and the static lists in Lab-0206 and Lab-0207.

## The idea

An array keeps its elements side by side, so the i-th one is found by arithmetic, but inserting in the middle shifts everything after it. A linked list keeps each element in its own node, with a pointer to the next one. Inserting or removing next to a node you already hold is O(1), but reaching the i-th node means walking i links.

```
 array:        +---+---+---+---+          insert 5 at index 1: shift 7, 9, 2 right   O(n)
               | 3 | 7 | 9 | 2 |
               +---+---+---+---+

 linked list:  head
                |
                v
               [3|o]--->[7|o]--->[9|o]--->[2|/]
                     \
                      `->[5|o]--'           insert after 3: two pointer writes     O(1)
```

| | array | singly linked | doubly linked |
|---|---|---|---|
| i-th element | O(1) | O(i) | O(i) |
| insert/delete at the head | O(n) | O(1) | O(1) |
| insert at the tail (with a tail pointer) | O(1) amortized, if there is room | O(1) | O(1) |
| delete at the tail | O(1) | O(n): the predecessor must be found | O(1) |
| delete a node you hold | O(n) | O(n): its predecessor must be found | O(1) |
| extra space | none | one pointer per element | two pointers per element |

## Invariants

`LList` keeps `head` and `tail`:

- `head == nullptr` exactly when the list is empty, and then `tail == nullptr` too.
- `tail->next == nullptr`, and following `next` from `head` reaches `tail`.
- In a one-element list, `head == tail`.

Every operation's special cases come from keeping these true: adding to an empty list sets both ends, and removing the last element clears both. `DLList` adds one more: for every node `x` except the head, `x->prev->next == x`. Its `deleteElement` relies on that to unlink a node through its own two pointers.

## Worked example: a doubly linked delete

```
 list 3 7 9, delete 7

 before:  head -> [/|3|o] <-> [o|7|o] <-> [o|9|/] <- tail

 1. find 7 (walk from head)               O(n)
 2. 7.prev.next = 7.next      3 -> 9
 3. 7.next.prev = 7.prev      3 <- 9
 4. delete 7

 after:   head -> [/|3|o] <-> [o|9|/] <- tail
```

Deleting the head or the tail is the same, except that `head` or `tail` moves instead of a neighbour's pointer. The code handles each case separately.

## Static lists: pointers as indexes

A static list (Lab-0206, Lab-0207) stores its nodes in an array and uses array indexes as links, with 0 meaning "none". It needs no allocator: free slots are themselves a linked list, `lrmp`, and allocating a node means taking the head of that list.

```
 linkedList list(4);   slots 1..4 all free: lrmp = 1 -> 2 -> 3 -> 4 -> 0

 addToTail(9)    takes slot 1          head = 1, tail = 1     lrmp = 2
 addToTail(2)    takes slot 2          1 -> 2                 lrmp = 3
 deleteFromHead  frees slot 1          head = 2               lrmp = 1 -> 3 -> 4
 addToHead(5)    takes slot 1 again    head = 1 (5 -> 2)      lrmp = 3 -> 4
```

This is how lists were built before dynamic memory was common, and how memory pools work today. The nodes are contiguous (cache-friendly) and their number is bounded.

## Skip lists

A sorted linked list makes search O(n), because you can't jump to the middle. A skip list adds express lanes: every node is on level 0, about half are also on level 1, a quarter on level 2, and so on. The levels are chosen by coin flips. A search starts on the top lane, runs right while the next key is smaller, then drops a lane.

```
 level 2:  H -------------------------> 30 ------------------------> /
 level 1:  H -------> 10 -------------> 30 -------> 50 ------------> /
 level 0:  H -> 5 --> 10 --> 20 -----> 30 --> 40 -> 50 --> 60 -----> /

 search 40:  L2: 30 < 40 -> at 30; next is /: drop
             L1: 50 >= 40: drop
             L0: 40 >= 40: stop; next node is 40 -> found

 one jump on level 2 skipped 5, 10 and 20; level 0 alone would walk past all of them
```

With levels chosen this way, the expected number of links followed is O(log n). The same structure supports O(log n) expected insert and delete, by remembering the last node visited on each level and splicing the new node in there. `skipList.h` does exactly that: insert keeps the last node before the new key on each level and splices the new node in after each one, up to the node's random level.

## Pitfalls the code guards against

- Deleting from the middle of a doubly linked list must fix both neighbours. The 2017 version left a dangling `prev` link, and its static list's `deleteFromTail` never moved the tail (both fixed in ec0073b).
- A node destructor must not free what the list still uses. The skip list's node frees its array of links, never the nodes they point to.
- A list owns its nodes, so a shallow copy would free them twice. The newer classes delete their copy constructors for that reason.
