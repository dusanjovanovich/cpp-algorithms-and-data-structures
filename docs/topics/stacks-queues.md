# 03 · Stacks, queues and deques

Lab 3: stacks, queues and double-ended queues, each in an array version and a linked-list version, plus their classic uses: evaluating postfix expressions and converting infix to postfix and prefix.

The library, [`include/stacks-queues/`](../../include/stacks-queues), holds three generic array-backed templates: `Stack.h`, `Queue.h` and `Deque.h`, and `Queues.h`, the stack and queue that [05](trees.md) and [06](graphs.md) use. The example, [`examples/stacks-queues/main.cpp`](../../examples/stacks-queues/main.cpp), is an empty `main`, and the tests in [`tests/`](../../tests) exercise the templates. The labs don't include the library headers. Each lab carries its own non-template classes of doubles (`stackArray`, `queueArray`, `dequeArray`, `stackList`, `queueList`, `dequeueList`), built for that task:

```
include/stacks-queues/    library: Stack.h, Queue.h, Deque.h (templates), Queues.h
labs/stacks-queues/
├── 01-stack-from-queue, 02-stack-from-deque, 04-queue-from-deque/
│                         array stack/queue/deque built on one another (stackQueue.h, stackDeque.h, queueArray.h, dequeArray.h)
├── 03-linked-stack, 05-linked-queue, 06-linked-deque/
│                         stack, queue and deque on a linked list (stackList.h, queueList.h, dequeueList.h + linkedList.h)
├── 07-two-stacks/        two stacks in one array (stackMerged.h)
└── 08-postfix-evaluation … 11-infix-conversion/
                          stack applications (each in its own stackArray.h)
```

The long-form explanation (the circular array, building one structure from another, expression evaluation) is in [docs/stacks-queues.md](../stacks-queues.md).

## Headers

| File | Where | Contents |
|---|---|---|
| [`Stack.h`](../../include/stacks-queues/Stack.h) | library | `Stack<type>`: array stack of fixed capacity |
| [`Queue.h`](../../include/stacks-queues/Queue.h) | library | `Queue<type>`: circular-array queue |
| [`Deque.h`](../../include/stacks-queues/Deque.h) | library |
| [`Queues.h`](../../include/stacks-queues/Queues.h) | library | `Stack<type>` and `Queue<type>` in one header, for the trees and graphs | `Deque<type>`: circular-array double-ended queue |
| `dequeArray.h`, `queueArray.h`, `stackArray.h` | Lab-0301, 0302, 0304 | the same three structures for `double`, written so that one can be built on another |
| `stackQueue.h`, `stackDeque.h` | Lab-0301, 0302 | a stack derived from the array queue / deque |
| `linkedList.h` + `stackList.h`, `queueList.h`, `dequeueList.h` | Lab-0303, 0305, 0306 | the linked versions, on top of an `LList` like [02's](linked-lists.md) |
| `stackMerged.h` | Lab-0307 | two stacks sharing one array |

## Stack (LIFO)

```
 Stack<int> s(4);  push 1, 2, 3

   push  pop                index:  0   1   2   3
    |     ^                       +---+---+---+---+
    v     |                       | 1 | 2 | 3 |   |
  +---------+                     +---+---+---+---+
  |    3    | <- top = 2                    ^
  |    2    |                              top
  |    1    |
  +---------+
```

| Member | What it does | Time |
|---|---|---|
| `Stack(capacity)` | an empty stack, `top = -1` | O(1) |
| `push(x)` | `array[++top] = x`. Throws `std::runtime_error` when full | O(1) |
| `pop()` | returns `array[top--]`. Throws when empty | O(1) |
| `getTop()` | the top element without removing it. Throws when empty | O(1) |
| `isEmpty()`, `numberOfElements()` | `top == -1`, `top + 1` | O(1) |

## Queue (FIFO) as a circular array

`head` is the oldest element and `tail` the newest. Both move forward and wrap around to 0 at the end of the array, so the queue uses every slot without ever shifting elements. A separate count tells a full queue from an empty one, since `head` and `tail` look the same in both cases:

```
 Queue<char> q(5): enqueue a b c d, dequeue twice, enqueue e f

 index:   0   1   2   3   4
        +---+---+---+---+---+
        | f |   | c | d | e |      count = 4
        +---+---+---+---+---+
          ^       ^
         tail    head             next dequeue -> c
                                  next enqueue -> index 1
```

| Member | What it does | Time |
|---|---|---|
| `enqueue(x)` | `tail = (tail + 1) mod size`, store. Throws when full | O(1) |
| `dequeue()` | return `array[head]`, `head = (head + 1) mod size`. Throws when empty | O(1) |
| `getHead()` | the oldest element. Throws when empty | O(1) |
| `isEmpty()`, `numberOfElements()` | from the count | O(1) |

## Deque

The same circular array, with both ends open. `enqueueHead` steps the head *back* (wrapping from 0 to `size - 1`), and `dequeueTail` steps the tail back:

```
   enqueueHead  dequeueHead          enqueueTail  dequeueTail
          \      ^                         |      ^
           v    /                          v     /
         +---+---+---+---+---+---+
         |   | a | b | c |   |   |
         +---+---+---+---+---+---+
               ^       ^
              head    tail
```

| Member | What it does | Time |
|---|---|---|
| `enqueueHead(x)`, `enqueueTail(x)` | add at either end. Throws when full | O(1) |
| `dequeueHead()`, `dequeueTail()` | remove from either end. Throws when empty | O(1) |

Space for all three: the fixed `capacity` slots, whatever the number of elements.

```cpp
#include "stacks-queues/Stack.h"
#include "stacks-queues/Queue.h"

Stack<int> s(10);
s.push(1); s.push(2);
int top = s.pop();          // 2

Queue<int> q(3);
q.enqueue(1); q.enqueue(2); q.enqueue(3);
q.dequeue();                // 1
q.enqueue(4);               // wraps around to index 0
```

The linked versions (Lab-0303, 0305, 0306) have no capacity limit:

| Operation | Lab | Time | How |
|---|---|---|---|
| `push`, `pop`, `getTop`, `numberOfElements` | 0303 | O(1) | the top is the list's head (`addToHead`, `deleteFromHead`), and the stack keeps its own count |
| `enqueue`, `dequeue` | 0305 | O(1) | adds at the tail, removes at the head, and tests for empty with the head pointer instead of counting the list |
| `enqueue`, `enqueueHead`, `dequeue` | 0306 | O(1) | the same |
| `dequeueTail` | 0306 | O(n) | `deleteFromTail` walks to the tail's predecessor; a doubly linked list would make it O(1) |

## Applications

**Postfix evaluation (Lab-0308).** Read the expression left to right. A number is pushed, and an operator pops its two operands (the second operand comes off first), applies itself and pushes the result. Multi-digit numbers are read whole. O(n).

```
 5 6 + 7 * 11 /

 read:   5     6      +      7       *      11       /
 stack: [5]  [5 6]  [11]  [11 7]  [77]  [77 11]   [7]    -> 7
```

**Infix to postfix (Lab-0311)**, Dijkstra's shunting-yard algorithm. Operands go straight to the output. `(` is pushed, and `)` pops to the output down to its `(`. An operator first pops every operator of higher priority, and of equal priority unless it is the right-associative `^`, then is pushed itself. Priorities: `^` 3, `* /` 2, `+ -` 1. O(n).

```
 ((a+b)*c/d+e^f)/g

 read  stack     output
 ( (   ( (
 a     ( (       a
 +     ( ( +     a
 b     ( ( +     a b
 )     (         a b +
 *     ( *       a b +
 c     ( *       a b + c
 /     ( /       a b + c *              / pops * (equal priority)
 d     ( /       a b + c * d
 +     ( +       a b + c * d /          + pops / (higher)
 e     ( +       a b + c * d / e
 ^     ( + ^     a b + c * d / e        ^ is above +: pushed
 f     ( + ^     a b + c * d / e f
 )               a b + c * d / e f ^ +
 /     /         a b + c * d / e f ^ +
 g     /         a b + c * d / e f ^ + g
 end             a b + c * d / e f ^ + g /
```

`infixToPrefix` reverses the expression, swaps the parentheses, runs the same conversion (keeping equal priorities on the stack this time) and prints the result backwards: `/ + / * + a b c d ^ e f g`.

**Two stacks in one array (Lab-0307).** The stacks don't grow from the two ends. A second array records which stack owns each slot (0 free, 1 first, 2 second), and each push takes the next free slot above its own stack's top. So the stacks interleave and one array serves both until it is full. A push scans for a free slot: O(size).

```
 pushFirst 1, pushFirst 2, pushSecond 3, pushFirst 4

 index:  0   1   2   3   4 ...
 value:  1   2   3   4
 owner:  1   1   2   1   0       topFirst = 3, topSecond = 2
```

## Tasks

| Folder | Task | What `main` does | Own headers |
|---|---|---|---|
| [Lab-0301](../../labs/stacks-queues/01-stack-from-queue) | `stackArray` derived from `queueArray` (push = enqueue, pop takes from the tail) | push 1–5, pop and peek twice | `dequeArray.h`, `queueArray.h`, `stackArray.h`, `stackQueue.h` |
| [Lab-0302](../../labs/stacks-queues/02-stack-from-deque) | `stackArray` derived from `dequeArray` | the same | `dequeArray.h`, `stackDeque.h` |
| [Lab-0303](../../labs/stacks-queues/03-linked-stack) | `stackList`: stack on a linked list | push, pop and peek | `linkedList.h`, `stackList.h` |
| [Lab-0304](../../labs/stacks-queues/04-queue-from-deque) | `queueArray` as a specialization of `dequeArray` (private inheritance, only the queue operations public) | empty `main`: the task is the class | `dequeArray.h`, `queueArray.h` |
| [Lab-0305](../../labs/stacks-queues/05-linked-queue) | `queueList`: queue on a linked list | enqueue 3, dequeue until the exception | `linkedList.h`, `queueList.h` |
| [Lab-0306](../../labs/stacks-queues/06-linked-deque) | `dequeueList`: deque on a linked list | operations at both ends until empty | `dequeueList.h`, `linkedList.h` |
| [Lab-0307](../../labs/stacks-queues/07-two-stacks) | Two stacks sharing one array | interleaved pushes and pops, both tops printed | `stackMerged.h` |
| [Lab-0308](../../labs/stacks-queues/08-postfix-evaluation) | Postfix evaluation with `+ - * /` and multi-digit numbers | `5 6 + 7 * 11 /` = 7 | `stackArray.h` |
| [Lab-0309](../../labs/stacks-queues/09-reverse-stack) | Reverse a stack, using a second stack (`reverseStack`) or a queue (`reverseQueue`) | reverses `11 33 1 2 3` through the queue | `stackArray.h` |
| [Lab-0310](../../labs/stacks-queues/10-copy-stack) | `copyStackContent`: copy a stack with a helper stack, keeping the order and the original | copies `1 2 3` | `stackArray.h` |
| [Lab-0311](../../labs/stacks-queues/11-infix-conversion) | `infixToPostfix` and `infixToPrefix` with `+ - * / ^` and parentheses | `((a+b)*c/d+e^f)/g` both ways | `stackArray.h` |

**Own headers** are the copies in the lab's folder. Each differs from the library's (the task's code is in it), so the lab includes it from its folder, and everything else from [`include/`](../../include).

The tasks are summarized from the course's lab handout (in Serbian).

## Quirks

- `Lab-0311`'s converter takes single-letter operands `a`–`z` only, and `Lab-0308`'s evaluator takes non-negative integers.

## Building and running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/lab-stacks-queues-11-infix-conversion
ctest --preset default -R '^test_(Stack|Queue|Deque|Queues)$'               # the library templates
ctest --preset default -R '^test_(stackList|queueList|dequeueList)$'        # the linked labs
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
