# Lossless compression

Code: [10 lossless compression](topics/compression.md): `shannonFano.h`, `huffman.h` and `huffmanTree.h`, `LZW.h`.

Lossless means the original comes back bit for bit. There are two ways to save space. A **statistical** coder gives frequent symbols short codes and rare ones long codes (Shannon-Fano, Huffman). A **dictionary** coder replaces repeated phrases with references to earlier ones (LZW, and the LZ77 inside zip, gzip and PNG). All examples below were run through the repository's code.

## Prefix codes

A variable-length code is only decodable if no code is the beginning of another: with `a = 0` and `b = 01`, the bits `01` could be `b` or `a` followed by something. In a *prefix code*, reading bits from the start is unambiguous. Prefix codes are exactly the leaves of a binary tree (left = 0, right = 1), with the symbols at the leaves:

```
           *
         0/ \1
         s   *              s = 0
           0/ \1            m = 100
           *   i            p = 101
         0/ \1              i = 11
         m   p
                            decode 100110: 100 -> m, 11 -> i, 0 -> s
```

## Entropy: the limit

If symbol x appears with probability p(x), no prefix code can average fewer than

```
 H = − Σ p(x) · log₂ p(x)   bits per symbol
```

(Shannon's source coding theorem). For `mississippi` (i 4, s 4, p 2, m 1 out of 11), H ≈ 1.82 bits per symbol, about 20 bits in total. Huffman, below, uses 21.

## Shannon-Fano (top down)

Sort the symbols by frequency and split the list in two parts of nearly equal total. The first part's codes get `0`, the second's `1`, and each part is split again. `shannonFano.h` puts the split where the running total first passes half, and the symbol that crosses the halfway point still goes to the first part.

```
 mississippi: i 4, s 4, p 2, m 1      total 11, half 5.5

 [i s p m]       running: i 4, s 8 (crosses)   ->   [i s] 0    [p m] 1
 [i s]           two symbols                   ->   i 00   s 01
 [p m]                                         ->   p 10   m 11

 22 bits
```

Splitting top down doesn't always give the best tree, because the even split at the top fixes choices too early.

## Huffman (bottom up)

Start with one single-leaf tree per symbol. Repeatedly join the **two lightest** trees under a new node whose weight is their sum, until one tree is left.

```
 mississippi: m 1, p 2, i 4, s 4

 queue (lightest first)       join
 m:1 p:2 i:4 s:4              m + p = 3
 mp:3 i:4 s:4                 mp + i = 7
 s:4 mpi:7                    s + mpi = 11

            11
          0/  \1
          s:4   7               s = 0      4 · 1 = 4
              0/ \1             i = 11     4 · 2 = 8
             3    i:4           p = 101    2 · 3 = 6
           0/ \1                m = 100    1 · 3 = 3
          m:1  p:2                                    21 bits (88 uncompressed)
```

**Why it is optimal.** In some optimal tree, the two rarest symbols are siblings at the deepest level: swapping a deeper but more frequent symbol up never makes the total worse. Joining them into one symbol of their combined weight leaves a smaller problem of the same kind, and an optimal tree for it, with the joined symbol split back into two, is optimal for the original. Induction on the number of symbols finishes the proof. So Huffman matches or beats Shannon-Fano on every input: 21 bits against 22 here, 23 against 25 on `abracadabra`.

**Ties.** When two trees have the same weight, any choice is optimal, but different choices give different codes. `huffmanQueue` makes the codes deterministic: leaves enter in character order, and a joined tree goes behind the trees of the same weight.

**Decoding** walks the tree: start at the root, go left on `0` and right on `1`, output the symbol at a leaf, return to the root. That is O(1) per bit.

Huffman's limit is that every symbol costs a whole number of bits. A symbol with probability 0.9 still costs 1 bit, against its 0.15-bit entropy. Arithmetic coding removes that limit.

## LZW (dictionary)

LZW needs no statistics and sends no table. Both sides start with the 256 single characters (codes 0–255). The encoder extends the current phrase while it is still in the dictionary. When it falls out, the encoder outputs the code of the phrase so far and adds the extended phrase as a new code. The decoder sees the same codes in the same order and builds the same dictionary itself.

```
 "aaaaaaaa" (8 a's)

 phrase   next   in dict?   output   add
 a        a      no         a        aa   = 256
 a        a      yes (256)
 aa       a      no         256      aaa  = 257
 a        a      yes
 aa       a      yes (257)
 aaa      a      no         257      aaaa = 258
 a        a      yes
 aa       end               256

 output: a <256> <257> <256>      8 characters in 4 codes
```

Each new code is one character longer than a code already in the dictionary, so on repetitive text the phrases grow and a single code covers more and more characters. On short or varied text there is little to reuse. In the sample files LZW saves the least of the three on 1,000 characters and the most on 100,000 (see the [10 topic page](topics/compression.md#what-the-program-does)). Real implementations write the codes with a growing bit width (9 bits, then 10, …) and reset the dictionary when it is full. `LZW.h` estimates the savings rather than writing the bits.

## Side by side

| | Shannon-Fano | Huffman | LZW |
|---|---|---|---|
| models | symbol frequencies | symbol frequencies | repeated phrases |
| passes over the input | 2 (count, encode) | 2 | 1 |
| must send | the code table | the code table (or the counts) | nothing |
| optimal prefix code | no | yes | — |
| good at | — | skewed symbol distributions | long repetitive texts |
| used in | historical | DEFLATE (zip, gzip, PNG), JPEG | GIF, early `compress`, TIFF |
