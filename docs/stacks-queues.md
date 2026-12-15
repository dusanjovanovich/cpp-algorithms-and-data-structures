# Stacks and queues

Code: [03 stacks queues](topics/stacks-queues.md): `Stack.h`, `Queue.h`, `Deque.h` in the library, and the lab classes built on one another.

## Three access disciplines

A stack, a queue and a deque are all sequences that restrict where you may add and remove:

```
 stack (LIFO)              queue (FIFO)                 deque
 push/pop at one end       enqueue at the tail,         both ends
                           dequeue at the head
   |  ^                                                  <-> [ a b c ] <->
   v  |                    in -> [ d c b a ] -> out
 [ c ]  top
 [ b ]
 [ a ]
```

The restriction is the point. Because only one or two positions are touched, every operation is O(1) in both the array and the linked version, and the structure itself documents how the data is used: undo history and call frames are stacks, print jobs and BFS frontiers are queues, sliding windows are deques.

## The circular array

A queue in an array has a problem: `dequeue` removes from the front, and shifting everything left is O(n). The fix is to let the front move instead. Both indexes advance and wrap around modulo the capacity, so the occupied part is a contiguous arc of a circle:

```
 capacity 5          enqueue a b c       dequeue (a)        enqueue d e f
                     head 0, tail 2      head 1             tail wraps: 3, 4, 0

 0 1 2 3 4           0 1 2 3 4           0 1 2 3 4          0 1 2 3 4
 . . . . .           a b c . .           . b c . .          f b c d e
                     h   t                 h t              t h
                                                            count = 5: full
```

When `head == tail` the queue may hold one element or, after wrapping, be completely full. `Queue.h` keeps an explicit count to tell them apart. Another common way is to leave one slot always empty.

**Invariant:** the elements are `array[head], array[head+1], …, array[tail]` (indexes mod capacity), there are `count` of them, and `0 ≤ count ≤ capacity`. Every operation updates one index and the count.

`Deque.h` uses the same circle and adds the two missing moves: `enqueueHead` steps `head` back (from 0 to `capacity − 1`), and `dequeueTail` steps `tail` back.

## Building one structure from another

Labs 0301, 0302 and 0304 build the structures from each other, which shows which operations each one actually needs:

```
 dequeArray  --(only enqueue at the tail, dequeue at the head)-->  queueArray      (Lab-0304)
 dequeArray  --(push and pop at the same end)------------------->  stackArray      (Lab-0302)
 queueArray  --(enqueue, then take back from the tail)---------->  stackArray      (Lab-0301)
```

A deque can play either role, since it is the most general of the three. A queue can't become a stack through its public interface alone (it can only remove the oldest element), so Lab-0301's stack reaches into the queue's protected `tail` to pop the newest.

## Worked example: evaluating an expression

Infix `(5 + 6) * 7 / 11` is easy for people and awkward for a machine, which has to look ahead for precedence and parentheses. Postfix puts each operator after its operands, `5 6 + 7 * 11 /`, and needs no parentheses at all. Evaluating it takes one stack: push numbers, and let each operator pop two operands and push its result.

```
 token   stack
 5       5
 6       5 6
 +       11           pops 6 then 5: 5 + 6
 7       11 7
 *       77
 11      77 11
 /       7            pops 11 then 77: 77 / 11 (the first pop is the right operand)
```

Converting infix to postfix takes one stack too, of operators (Dijkstra's *shunting-yard* algorithm, Lab-0311). The stack holds operators still waiting for their right operand. An incoming operator first releases every waiting operator that binds at least as tightly, then waits itself:

```
 a + b * c - d

 token  output        stack
 a      a
 +      a             +
 b      a b           +
 *      a b           + *        * binds tighter than +: + keeps waiting
 c      a b c         + *
 -      a b c * +     -          - releases * and + (each binds at least as tightly)
 d      a b c * + d   -
 end    a b c * + d -
```

`^` is right-associative (`a ^ b ^ c` is `a ^ (b ^ c)`), so an incoming `^` doesn't release a waiting `^`.

## Costs

| | array version | linked version |
|---|---|---|
| push / pop, enqueue / dequeue | O(1), but a fixed capacity | O(1) with the right end choices, no capacity |
| space | the whole capacity, always | one node per element |
| memory layout | contiguous | scattered |

The lab's linked versions match this table: the stack pushes and pops at the head of a singly linked list, and the queue adds at the tail and removes at the head. Only the deque's `dequeueTail` is O(n), since a singly linked list can't step back from its tail. [03's topic page](topics/stacks-queues.md) lists the exact costs.
