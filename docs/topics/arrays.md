# 01 · Arrays

Lab 1 of the Data Structures course: small classes built directly on C++ arrays, without the STL containers. There are polynomials, 3D vectors and matrices, plus a digit-by-digit sort of large numbers stored in a matrix.

The library holds the generic array template, in [`include/arrays/`](../../include/arrays), and the sorting algorithms that run on it, in [`include/sorting/`](../../include/sorting). The example, [`examples/arrays/main.cpp`](../../examples/arrays/main.cpp), walks through the array itself: indexing from a chosen base, a deep copy, growing and the bounds check. The sorting benchmark is [09](sorting.md)'s example; in the course both projects carried identical copies of the two headers, and the repository keeps one. The polynomial, vector and matrix classes are written inside the labs and are not in the library:

```
include/arrays/arrayImplementation.h   library: Array<type>
include/sorting/sortingAlgorithms.h    library: the sorts (see 09)
examples/arrays/main.cpp               a tour of the array: base, copy, resize, bounds
labs/arrays/
├── 01-polynomial-add … 05-polynomial-derivative/   Polynom.h   (one copy per lab, each with that task's operation)
├── 06-vector-products/                             3DVector.h
└── 07-matrix-radix-sort … 09-matrix-vector/        Matrix.h    (Lab-0109's copy also holds the 3D vector)
```

## Headers

| File | Where | Contents |
|---|---|---|
| [`arrayImplementation.h`](../../include/arrays/arrayImplementation.h) | library | `Array<type>`: a fixed-length array with a chosen first index (its *base*) and checked indexing |
| [`sortingAlgorithms.h`](../../include/sorting/sortingAlgorithms.h) | library | eight sorts as free function templates over `Array<type>` (documented in [09](sorting.md)) |
| `Polynom.h` | Lab-0101 … 0105 | `Poly` (one term: coefficient and exponent) and `Polynom` (an array of terms indexed by exponent) |
| [`3DVector.h`](../../labs/arrays/06-vector-products/3DVector.h) | Lab-0106 | `multiDim`: a vector of three doubles |
| `Matrix.h` | Lab-0107 … 0109 | `Matrix`: a row-major matrix of doubles |

## `Array<type>`

The elements sit in one block of `length` slots. An index is turned into an offset by subtracting the base, so an array with base 10 is indexed 10, 11, 12, …:

```
 Array<int> a(3, 10);            // length 3, base 10

 index used:   a[10]  a[11]  a[12]
 offset:         0      1      2
              +------+------+------+
 data:        |  .   |  .   |  .   |
              +------+------+------+
 a[13] -> offset 3 >= length -> std::runtime_error("index out of bounds")
```

The offset is unsigned, so an index *below* the base wraps around to a huge offset and is caught by the same check.

| Member | What it does | Time |
|---|---|---|
| `Array(length)` / `Array(length, base)` | allocates `length` slots, base 0 or the given one | O(n) |
| `Array(const Array&)`, `operator=` | deep copy. Assignment reallocates only when the lengths differ | O(n) |
| `operator[](index)` | reference to the element at `index - base`. Throws `std::runtime_error` outside the bounds | O(1) |
| `getLength()`, `getBase()` | length and base | O(1) |
| `changeLength(n)` | reallocates to `n` slots and keeps the first `min(old, n)` elements | O(n) |
| `printArray()` | prints `data[i]: value` per line | O(n) |

Space: `length` elements.

```cpp
#include "arrays/arrayImplementation.h"
#include "sorting/sortingAlgorithms.h"

Array<int> a(5);
int values[] = { 9, 4, 7, 1, 3 };
for (int i = 0; i < 5; i++)
	a[i] = values[i];
quickSort(a, false);        // a is now 1 3 4 7 9; true would also print it
a.changeLength(6);          // keeps 1 3 4 7 9, adds one slot
```

## Polynomials (Lab-0101 to Lab-0105)

A `Polynom` of length n holds the terms of exponents `0 … n-1`, so the coefficient of `x^i` sits at index i:

```
 3x^4 + 2x^2 - x + 5            Polynom p(5);

 index:   0    1    2    3    4
        +----+----+----+----+----+
 coef:  | 5  | -1 | 2  | 0  | 3  |
        +----+----+----+----+----+
```

Every lab starts from the same class and adds one operation:

| Member | Lab | What it does | Time |
|---|---|---|---|
| `addCoefficient(exp, c)` | all | sets the term of `x^exp` while that slot still holds its default term, and ignores exponents past the end | O(1) |
| `addArray(exps, coefs, n)` | 0102, 0104, 0105 | `addCoefficient` for n pairs, only when n equals the length | O(n) |
| `Add(p, q)` | 0101 | coefficient by coefficient. The result has the longer length | O(max(n, m)) |
| `Multiply(p, q)` | 0102 | every term times every term, added into exponent `i + j`. Length `n + m - 1` | O(n·m) |
| `Subtract(p, q)` | 0103 | like `Add` with `p - q` | O(max(n, m)) |
| `Divide(p, q)` | 0104 | long division: returns the quotient. Throws on a zero divisor | O((n − m + 1)·m) |
| `Derivative(&p, k)` | 0105 | the k-th derivative, one recursive step per derivative: `c·x^i` becomes `i·c·x^(i-1)` | O(k·n) |
| `showAll()`, `operator[]` | all | print the terms, checked access to a term | O(n) / O(1) |

`Divide` keeps a running remainder and works from the top degree down:

```
 (2x^3 + 4x^2 + 14) / (4x^2 + 7x + 12)

            x^3 x^2  x^1  x^0
 remainder   2   4     0   14     top term 2x^3 / 4x^2 = 0.5x    -> quotient[1] = 0.5
 - 0.5x·q    2   3.5   6    0
            --------------------
             0   0.5  -6   14     top term 0.5x^2 / 4x^2 = 0.125 -> quotient[0] = 0.125
 - 0.125·q       0.5   0.875 1.5
            --------------------
                 0    -6.875 12.5  degree below the divisor's: stop

 quotient: 0.5x + 0.125   (the remainder is dropped)
```

## 3D vectors (Lab-0106)

`multiDim(x, y, z)` holds three doubles. `dot(v)` returns `x·x' + y·y' + z·z'`, and `cross(v)` returns the vector at right angles to both:

```
 a × b = ( a.y·b.z − a.z·b.y ,  a.z·b.x − a.x·b.z ,  a.x·b.y − a.y·b.x )

 (1, 8, 22) × (11, 9, 33) = (66, 209, -79)       (1, 8, 22) · (11, 9, 33) = 809
```

`reinitialize()` sets it to zero. All operations are O(1).

## Matrices (Lab-0107 to Lab-0109)

`Matrix(rows, columns)` stores the cells row after row in one zeroed block, so cell `(i, j)` is at offset `columns · i + j`:

```
 Matrix m(2, 3)                    data: [ m00 m01 m02 | m10 m11 m12 ]
   [ m00 m01 m02 ]                          row 0         row 1
   [ m10 m11 m12 ]                 getAt(1, 2) -> offset 3·1 + 2 = 5
```

| Member | Lab | What it does | Time |
|---|---|---|---|
| `getAt(i, j)`, `setAt(i, j, v)` | all | read or write a cell (unchecked) | O(1) |
| `addRow(values, n)`, `addColumn(values, n)` | all | fill the first row (column) whose first cell is still 0 | O(rows + n) |
| `addRowDecreasing(values, n)` | 0107 | the same, right to left: `values[0]` goes to the last column | O(rows + n) |
| `changeRows(a, b)` | 0107 | swap two rows | O(columns) |
| `sortMatrix()` | 0107 | sort the rows as numbers, one digit column at a time from the last column to the first (radix sort) | O(columns² · rows²) |
| `multiplyTwo(B)` | 0108 | matrix product. Throws if `columns != B.rows` | O(rows · columns · B.columns) |
| `addRowWhole(values, n)` | 0109 | pours `n` values into the rows, wrapping at the end of each row | O(rows + n) |
| `multiplyVector(v)` | 0109 | matrix times a `multiDim` column vector, giving a `rows × 1` matrix | O(rows · columns) |

`sortMatrix` is radix sort on rows: every row is a number with one digit per column. It sorts by the last (least significant) column first, with a stable bubble pass, then the column before it, and so on. Because each pass is stable, rows that tie on the current digit keep the order the earlier passes gave them:

```
 three 3-digit rows    by column 2      by column 1      by column 0
 (column 0 1 2)        (last digit)     (middle)         (first digit)
   3 2 9                 1 2 1            3 1 1            1 2 1
   1 2 1                 3 1 1            1 2 1            3 1 1
   3 1 1                 3 2 9            3 2 9            3 2 9

 by column 1, 121 and 329 tie on 2: 121 stays first, as column 2 left them
 by column 0, 311 and 329 tie on 3: 311 stays first, as column 1 left them
```

Lab-0107 builds its rows with `addRowDecreasing`, so each input array lists the digits least significant first:

```
 input arrays           rows after addRowDecreasing      after sortMatrix
 {0,1,2,3,4}       ->   4 3 2 1 0                        1 0 0 0 8
 {1,2,2,2,2}       ->   2 2 2 2 1                        2 2 2 2 1
 {0,0,5,9,6}       ->   6 9 5 0 0                        3 3 3 3 0
 {0,3,3,3,3}       ->   3 3 3 3 0                        4 3 2 1 0
 {8,0,0,0,1}       ->   1 0 0 0 8                        6 9 5 0 0
```

## Tasks

| Folder | Task | What `main` does | Own headers |
|---|---|---|---|
| [Lab-0101](../../labs/arrays/01-polynomial-add) | `Polynom`: set a coefficient, add two polynomials | `(14.1 + 4x² + 2.8x³) + (11 + 4x + 18x² + x⁴)` | `Polynom.h` |
| [Lab-0102](../../labs/arrays/02-polynomial-multiply) | `Polynom`: set several coefficients at once (`addArray`), multiply two polynomials | builds the second polynomial with `addArray`, prints the product | `Polynom.h` |
| [Lab-0103](../../labs/arrays/03-polynomial-subtract) | `Polynom`: subtract two polynomials | the same two polynomials as Lab-0101, subtracted | `Polynom.h` |
| [Lab-0104](../../labs/arrays/04-polynomial-divide) | `Polynom`: divide two polynomials | `(14 + 4x² + 2x³) / (12 + 7x + 4x²)` | `Polynom.h` |
| [Lab-0105](../../labs/arrays/05-polynomial-derivative) | `Polynom`: n-th derivative | the second derivative of `14 + 4x² + 2x³` | `Polynom.h` |
| [Lab-0106](../../labs/arrays/06-vector-products) | `multiDim`: dot and cross product of 3D vectors | `(1, 8, 22)` and `(11, 9, 33)` | `3DVector.h` |
| [Lab-0107](../../labs/arrays/07-matrix-radix-sort) | `Matrix`: sort large numbers stored digit by digit in a matrix, one digit position per pass, least significant first (radix sort) | five 5-digit numbers: printed, with rows 0 and 1 swapped (`changeRows`), then sorted | `Matrix.h` |
| [Lab-0108](../../labs/arrays/08-matrix-multiply) | `Matrix`: set elements by cell, row or column, and multiply two matrices | a 2×3 times a 3×4 matrix | `Matrix.h` |
| [Lab-0109](../../labs/arrays/09-matrix-vector) | `Matrix` and `multiDim`: matrix-vector multiplication | a 3×3 matrix times `(1, 8, 22)` | `Matrix.h` |

**Own headers** are the copies in the lab's folder. Each differs from the library's (the task's code is in it), so the lab includes it from its folder, and everything else from [`include/`](../../include).

The tasks are summarized from the course's lab handout (in Serbian).

## Quirks

- `addCoefficient` decides that a slot is free by its exponent being 0, which is what an unset term holds. A term already set at a higher exponent is never overwritten, but the `x^0` slot can be set again.
- `addRow` and `addColumn` treat a row (column) whose first cell is 0 as empty. So in Lab-0107 a number whose most significant digit is 0 can be overwritten by the next row added.

## Building and running

From the repository root (`make` and `make test` run the same steps):

```bash
cmake --preset default && cmake --build --preset default
./build/default/bin/lab-arrays-06-vector-products
./build/default/bin/example-arrays            # a tour of the array
ctest --preset default -R '^test_(arrayImplementation|sortingAlgorithms)$'   # the library headers
```

In Visual Studio, open the repository folder (File > Open > Folder): it reads `CMakePresets.json`, and every example, lab and test is a target to run. The [root README](../../README.md#building-and-testing) has the details.
