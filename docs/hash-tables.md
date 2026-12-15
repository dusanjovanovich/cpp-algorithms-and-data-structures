# Hash tables

Code: [04 hash tables](topics/hash-tables.md): the template `chainedTable` and the hash functions in the library, and the coalesced-chaining and open-addressing tables in the labs.

## The idea

A search tree finds a key in O(log n) by comparing. A hash table finds it in O(1) on average by *computing* where it should be: a hash function `h` maps each key to one of `m` slots. Two keys can land in the same slot (a *collision*), and the three families of hash tables differ only in what they do then.

```
 key ---f---> a number ---mod m---> a slot

 "for"  ->  'f'·1 + 'o'·2 + 'r'·4 = 780  ->  780 mod 100 = 80
```

## What makes a good hash function

It should spread the keys evenly over the slots, and for the keys you actually have, not for random ones. The labs show both halves of that:

- **Keywords** (`Σ key[i] · 2^i`): weighting each character by its position means anagrams such as `"on"` and `"no"` don't collide. A plain sum of character codes would send them to the same slot.
- **Phone numbers** (`key mod 1000 + key / 1000`, Lab-0402 and others): *folding* adds the last three digits to the first four, so every digit affects the slot. `key mod 1000` alone would ignore the first four digits, and all numbers of one exchange would share their endings' slots.

The table size matters too. With `mod m` and m a power of two, only the low bits of the number count. A prime m away from powers of two mixes better.

## Separate (external) chaining

Each slot holds a linked list of the keys that hash to it. Insert adds to the front of the list. Search and delete walk one list.

```
 m = 5, keys 7 12 3 17 (h = key mod 5)

 0: /
 1: /
 2: 17 -> 12 -> 7 -> /        three collisions: one list
 3: 3 -> /
 4: /
```

With n keys in m slots, the **load factor** is α = n / m, the average list length. If the hash spreads keys evenly, a search inspects 1 + α nodes on average, so keeping α bounded (by growing m when α gets large) keeps every operation O(1) on average. Chaining tolerates α > 1 well, since lists just get longer.

## Chaining inside the table (coalesced hashing)

Labs 0403–0406 avoid separate list nodes: each slot holds a key *and* the index of the next key in its chain. A colliding key walks to the end of its chain, takes a free slot (the next one, `g(i) = i + 1`) and links it in.

```
 m = 7, h = key mod 7: insert 14 (0), 21 (0), 1 (1), 8 (1)

 slot  key  next
  0    14    1        the chain from 0: 0 -> 1 -> 2 -> 3
  1    21    2        21's home 0 is taken: slot 1, linked from 0
  2     1    3        1's home 1 is taken (by 21): follow 1's chain to its end, take slot 2
  3     8   -1        8's home 1: follow the chain 1 -> 2, take slot 3

 the chains of 0 and 1 have merged ("coalesced"): a search for 8 starts at 1 and walks 1 -> 2 -> 3
```

Merged chains make searches longer. Labs 0405–0406 prevent that by sending every colliding key to a separate *synonym area* behind the main table, so the main slots hold only keys that are at home.

## Open addressing

Every key lives in the table itself, and a collision sends the key along a *probe sequence* `h(k, 0), h(k, 1), h(k, 2), …` until it finds a free slot. A search follows the same sequence until it finds the key or an empty slot.

```
 linear probing, step 1:      h(k, i) = (h(k) + i) mod m
 linear, step 7 (Lab-0407):   h(k, i) = (h(k) + 7i) mod m
 quadratic (Lab-0409):        h(k, i) = (h(k) + 3i²) mod m
```

**Deleting needs a tombstone.** Emptying a slot would break the searches that passed through it:

```
 m = 10, linear step 1:  insert 5, 15, 25 (all h = 5)     slots 5, 6, 7

 delete 15 by emptying slot 6:     5 [ ] 25      search 25: 5 (no), 6 (empty) -> "not found"   wrong
 delete 15 with a tombstone:       5 [x] 25      search 25: 5 (no), 6 (deleted, go on), 7 -> found
```

So the labs' slots have three states: empty (0), deleted (1) and taken (2). Insert may reuse a deleted slot, but search continues past one.

**Clustering.** Linear probing with step 1 builds long runs of taken slots, and any key that hashes into a run extends it (*primary clustering*). A step of 7 spreads the probes, but keys with the same home still follow the same path. Quadratic probing breaks the runs apart quickly. Its catch is that it may not visit every slot: with `3i²` and m = 100, the offsets mod 100 repeat, so a nearly full table can fail to find a free slot that exists. `findUnoccupied` throws after m attempts.

Open addressing needs α < 1, and its cost climbs steeply as α approaches 1. With uniform hashing, an unsuccessful search takes about 1 / (1 − α) probes: 2 at α = 0.5 and 10 at α = 0.9.

## Choosing

| | chaining | coalesced | open addressing |
|---|---|---|---|
| memory | a node per key + m heads | m slots with a link | m slots |
| α > 1 | fine | no | no |
| delete | unlink | relink the chain | tombstone |
| cache behaviour | list nodes are scattered | in the table | in the table, linear probing best |
| worst case (all keys collide) | O(n) per operation | O(n) | O(n) |

Every variant is O(n) in the worst case, when the hash is bad or adversarial. Their speed rests entirely on the hash spreading the keys.
