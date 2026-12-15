# Tries

Code: [`include/tries/trie.h`](../include/tries/trie.h).

## The idea

A search tree stores a whole key in every node and compares whole keys on the way down. A trie (from re*trie*val, also called a prefix tree) stores one **character per edge**. A key is the path from the root to a node, and a flag marks the nodes where a key ends. Keys that share a prefix share that part of the path.

```
 car cart care cat dog do

            (root)
            /     \
           c       d
           |       |
           a       o*
          / \      |
         r*  t*    g*
        / \
       t*  e*

 * a word ends here
```

## Invariants

- Each node has at most one child per letter. In `trie.h` that is `children[26]`, indexed by `letter - 'a'`.
- A node exists only if some word passes through it. Words are only ever added, so this holds automatically, and there is no delete.
- `isEnd` is true exactly at the last node of each inserted word.

## Operations

**Insert** walks the word's letters, creating any missing node, then sets `isEnd` on the last one. **Search** walks the letters and fails at the first missing child. Reaching the end means the word is there only if `isEnd` is set:

```
 search "car"    c -> a -> r, isEnd     found
 search "ca"     c -> a, no isEnd       not a word (only a prefix)
 search "cab"    c -> a -> (no b)       not found
```

**Prefix listing** walks to the prefix's node, then collects every word below it depth first. Children are visited in letter order, and a node's own word is recorded before its children's, so the output is sorted:

```
 wordsWithPrefix("car"):  r is an end -> car
                          then its children in letter order: e -> care, t -> cart

                          car care cart
```

All three operations cost O(L) for a word of length L (plus the output size for the listing), **whatever the number of words**. A balanced search tree needs O(L · log n): log n comparisons, each up to L characters long. A hash table needs O(L) to hash the word, but can't list the words with a prefix, or list words in order, without looking at all of them.

## Space

The price is memory. Every node in `trie.h` holds 26 pointers and a flag, 216 bytes on a 64-bit machine, used or not. For the six words above that is 10 nodes (with the root), about 2.2 KB for 19 characters of text.

```
 the root of the example, as stored:

 [a][b][c][d][e] … [z]     26 slots, 2 in use
        |  |
        c  d
```

Common ways to cut that:

| variant | per node | child lookup |
|---|---|---|
| array of 26 (this one) | 26 pointers | O(1) |
| sorted list or small map of children | only the children present | O(log 26) or O(26) |
| ternary search tree | 3 pointers + a character | like a BST over the letters |
| radix (compressed) trie | merges chains of single children into one edge labelled with a string | fewer nodes |

## Where tries are used

Autocomplete and spell checking (all words with a prefix), IP routing tables (longest prefix match on bit strings), dictionaries for word games, and as the core of string algorithms such as Aho-Corasick multi-pattern search.
