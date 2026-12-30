# The reference rungs by hand (K2-Q8 (a)'s ground, rungs-by-hand-1222)

K2-Q8 (a) took S as §15.2 defines it and left "the reference rungs after slice 3" (§15.2's "Rungs to come, by call graph",
§14.4's slices, out-parameters and struct references). This note is the ground for them: eight C functions of the samples'
shapes with their callers, each written by hand as the Rust (`&T`, `&mut T`, `&[T]`, `&mut [T]`) and the Go (slices,
out-parameters turned into results, struct pointers without unsafe) a good programmer would keep, with its call sites. For
each: what must be known about every caller, which fact of cfacts (`arbace.kernel.cfacts`, main's cfacts-1222) that is,
by name (§10), and what breaks it. Nothing here is built into c2r or cgo; it is what their printers would have to reach.

**The fixtures** (`test/core/kernel/rungs/`, the printed rungs' fixtures, its README): per shape the C (`c/rN_*.c`), the
Rust (`rust/rN_*.rs`, a bin crate, edition 2024; `rust/nN_*.rs` the negatives, libs; `rust/verdicts.txt` rustc's), the Go
(`go/rN_*/main.go`, one module `rbh`) and `expected/rN_*.out`, ci's run of the C (`bin/ci run`). **The C is the fixture's
own** (Arbace's): each function is written to the shape of a function of the samples, cited by file and line in its header
and below, and copies none of it (main's rule, 12-22: nothing vendored for these fixtures). Shape 5's `swap`, `second` and
`swapped` are test/core/kernel/pass2-sample.c's, Arbace's own. **Judged** (12-22; the slice's report has the times): ci
runs every C with status 0; the eight Go programs (TamaGo's go1.27.1, pinned) pass `go vet` and print ci's output byte for
byte; rustc 1.99.1 (main's host, `rust/verdicts.txt`) compiles all eight at -O and as libs with no error and no
warning but dead code in the lib form (`main` and what only `main` calls), and runs them with status 0, each printing ci's
output byte for byte. The three negatives are refused with exactly the errors their headers predict: `n4_self_ref` E0425,
`n5_swap_alias` E0499 twice, `n8_buffer_keep` E0502. clippy is not pinned yet (K2-Q10): no lint count.

## 0. The eight at a glance

| # | shape | the sample's function (cited) | the fixture's | Rust | Go | census's shape, measured |
|---|---|---|---|---|---|---|
| 1 | scan with a length | CompCert bisect.c:44 `sturm`, :319 `test_matrix` | `short_days`, `fill` | `&[f64]` ×3; `&mut [f64]` ×2, n folded | `[]float64` | `:slice` ×3; ×2 |
| 2 | two pointers to an end | torture 961125-1.c:2 `begfield` | `worth(p, end, ..)` | `&[u8]`, result an index | `string`, an index | `:other` ×2 (p moves) |
| 3 | out-parameters | bisect.c:34 `dallocvector`, :181 `dbisect`; musl frexp.c:4 | `alloc_vec`, `scan`, `halvings` | `Vec<f64>`; `(f64, i32)`; `&mut i32` | results; `*int32` | `:out`; `:out` ×2 `:slice` ×2; `:out` |
| 4 | struct walked by pointer | binary-trees.c:34 `ItemCheck`, :22, :42, :52 | `weigh`, `count`, `make`, `release` | `&Node`, `Option<&Node>`, fields `Option<Box<_>>` | `*node` | `:struct-ref`; `:other` (NULL test); `:other` (freed) |
| 5 | swap, maybe equal | pass2-sample.c:22 `swap`; CompCert qsort.c:16 | `pairs` | `&mut i32` ×2, or `&Cell<i32>` ×2 | `*int32` ×2 | `:out` ×2; pairs' base `:slice` |
| 6 | matrix by rows | torture pr38048-2.c:3 `inv_J`; mandelbrot-3.c:42 | `two_rows`, `rows` | `&[[i32; 2]]`; `chunks_exact_mut` | `[][2]int32`; subslices | `:slice`; `:other` (offset) |
| 7 | string to its 0 | musl src/stdlib/atoi.c:4 on argv[1] | `parse_int` | `&[u8]` | `string` | `:other` (s moves) |
| 8 | buffer written, returned | torture pr44852.c:2 `sf`; musl strcpy.c:3 | `carry`, `stamp` | `&mut [u8]`, an index; none | `[]byte`, an index; none | `:other` ×2; `:other` ×2 |

The last column is census's `ptr-param-shape` (arbace.kernel.cgo.census) measured on the fixtures' C (a stage-0 probe over
`run-one`'s `:params`, 12-22 18:31). It misses the rungs in four ways:
- **A pointer that moves** (2, 7, 8: `q++`, `s++`, `--p`) is `:other`: §14.4's slices rung admits a pointer "never assigned,
  offset", and C's commonest loops assign it. The cursor (F4) turns it into an index.
- **A pointer passed on** is `:other`: measured on an earlier copy of shapes 1 and 3 (bisect.c verbatim, 18:15), dbisect's
  `c`, `b`, `beta` go to `sturm`, whose parameters are `:slice`. The shape must flow through calls: a fixpoint over the
  call graph (F17), cfacts' step 4.
- **A NULL test** is `:other`: `count(const struct node *t)` tests `t == NULL` and is otherwise `->` only (`Option<&Node>`).
- **`:slice` does not see an element's address leave**: `pairs`' `base` is `:slice`, yet `&base[i]` and `&base[j]` go to
  `swap`, which is what needs F5 (§5). Nor does `:out` tell write-first from in-out: `halvings`' `e` is `:out` (§3).

## 1. A scan over an array with a length: `short_days`, `fill` (the shape of bisect.c:44 and :319)

The samples have three arrays read for `i < n` with one more number beside them (bisect.c:44), and two arrays written (:319), called with
the caller's own parameters and with allocations of n. The fixture's `short_days(n, shelf[], sold[], broken[], mark)` and
`fill(n, shelf, sold)` have those shapes with a task of their own (since 2026-12-28; how many days a shelf ends under a mark); its
`main` passes three arrays of 12, and a prefix of 5.

```rust
pub fn short_days(shelf: &[f64], sold: &[f64], broken: &[f64], mark: f64) -> i32       // n is shelf.len()
pub fn fill(shelf: &mut [f64], sold: &mut [f64])
fill(&mut shelf, &mut sold);  short_days(&shelf, &sold, &broken, mark);  short_days(&shelf[..5], &sold[..5], &broken[..5], 22.5);
```
```go
func shortDays(shelf, sold, broken []float64, mark float64) int        // for i, morning := range shelf
fill(shelf[:], sold[:]);  shortDays(shelf[:5], sold[:5], broken[:5], 22.5)
```
**Every caller:** passes for each array parameter the decay of an own array, a slice parameter of its own, or an
allocation whose length it knows (F2), at least n elements from the pointer (F1: the length known and true); the length
parameter is only the indices' bound (`i < n`, F3), so it folds into the slice (`&a[..n]` at the call, `c.len()` in the
callee); written arrays are distinct from every other argument (F5), read ones may alias each other; no pointer kept past
the call (F6). **What breaks it:** a length that lies (C reads past the array; Rust's slicing panics at the call, a run-time
refusal where C was undefined); `n` used as a value besides the bound (kept as `n: usize` then, the slices whole); an
array passed with an offset before its start (`&s[-1]`, §3).

## 2. A two-pointer loop to an end pointer: `worth` (the shape of torture 961125-1.c:2)

The sample walks a pointer toward an end pointer of the same array, never past it, reads through it and returns it; its caller
compares the result with a place of the array. The fixture's `worth(char *p, char *end, char zero, int least)` has a task of its own
(since 2026-12-28): `p` goes past a fraction's digits toward `end`, then back over the zeros at their end, not before a second
pointer `keep`, which is `p + least` when `end - p >= least`; `main` compares the result with `sum + 2`, and passes the windows
`line + 2 .. line + 8` and `line + 13 .. line + 24`.

```rust
pub fn worth(s: &[u8], zero: u8, least: usize) -> usize   // p, keep indices; end s.len()
if worth(sum, b'0', 1) != 2 { abort() }      13 + worth(&line[13..24], b'0', least)
```
```go
func worth(s string, zero byte, least int) int      // never written: a Go string
worth(sum, '0', 1) != 2;   13 + worth(line[13:24], '0', least)
```
**Every caller:** `p` and `end` point into one object, `p <= end` (F7, the pair); `end` is never dereferenced (F4: an
end, not a cursor); the result is compared only with pointers into the same object (an index then; the caller adds its own
offset, `13 + ..`); `least` never negative (F11, a range fact the per-parameter shape does not give: else
`isize` and signed compares). **What breaks it:** a result compared with a pointer into another object or turned into an
integer (test/core/kernel/cgo-frame.c:18 `depth_of`, `p - &here`, two objects' distance: refused, stays V/U); `end`
dereferenced or written (then a second cursor); `p + least` computed past `end + 1` (C's pointer out of its object: the
fixture tests `end - p >= least` first, and the index form needs the same order).

## 3. Out-parameters: `alloc_vec`, `scan`, `halvings` (bisect.c:34 `dallocvector`, :181 `dbisect`; musl frexp.c:4)

The samples (cited): `dallocvector(int n, double **V)` stores an allocation into `*V`, called `dallocvector(n, &D)`;
`dbisect(.., double *eps2, int *z, double x[])` writes `*eps2` and `*z` before reading them and is called with `&S[-1]`
for `x`, indexed 1..n (bisect.c:365); musl's `frexp(double x, int *e)` leaves `*e` unwritten for an infinity or a NaN and
does `*e -= 64` after its recursive call. The fixture's own: `alloc_vec(n, double **v)`, `scan(c, n, m1, m2, double
*bound, int *count, double x[])` called `scan(c, n, 1, n, &bound, &k, &s[-1])`, and `halvings(double x, int *e)` (`*e +=
1`, nothing for a NaN).

```rust
pub fn alloc_vec(n: usize) -> Vec<f64>                         // let mut c = alloc_vec(n);
pub fn scan(c: &[f64], m1: usize, m2: usize, x: &mut [f64]) -> (f64, i32)
let (bound, k) = scan(&c, 1, n, &mut s);                       // the C's x[k] is x[k - 1]
pub fn halvings(x: f64, e: &mut i32) -> i32                    // halvings(10.0, &mut e)
```
```go
func allocVec(n int) []float64 { return make([]float64, n) }
func scan(c []float64, m1, m2 int, x []float64) (bound float64, count int32)
func halvings(x float64, e *int32) int32
```
**Every caller:** passes `&x` of an own local (F8) not read between the call's start and the callee's first write; **the
callee** writes the pointee before reading it on every path that returns (F9, write-first; `exit` paths do not return) and
never keeps the pointer (F6): then the parameter is a result, the local assigned from it. A pointer to a calloc'd buffer of
`n` elements at its one allocation, freed once by its owner, is `Vec<T>` / `[]T` (F12, an allocation's length and owner:
beyond any parameter's shape). `&s[-1]`: the argument is its array minus a constant 1 at every call (F10, the constant
offset), so the callee's `x[e]` prints `x[e - 1]`, every index provably at least 1 (else a panic where C was undefined).
**What breaks it:** a read before the write, or a path that returns without writing (`halvings`, frexp): then `&mut T`,
the in-out form (also test/core/kernel/c2r-pointers.c:49 `bump(int *p, int by)`, `bump(&mut x, 5)`); the pointee a static
or a pointer to one (torture 20030913-1.c:7 `*q = &glob`: a `&'static mut` of a `static mut`, unsafe in edition 2024:
stays V); the out-pointer passed to a callee that keeps it; two out-parameters given one object (`f(&x, &x)`: two results
assigned in turn equal C's last write only when the callee's order of writes is known).

## 4. A struct walked by pointer: `weigh`, `count`, `make`, `release` (binary-trees.c:22-60)

The sample (cited): `NewTreeNode` mallocs a node and fills its two child pointers, `ItemCheck(tree)` reads `tree->left` and
recurses, `BottomUpTree` builds, `DeleteTree` recurses and frees. The fixture's `struct node { struct node *l, *r; int v;
}` with `make(depth, v)`, `weigh(const struct node *t)` (`->` only), `count(const struct node *t)` (NULL-tested) and
`release(struct node *t)` (frees).

```rust
pub struct Node { l: Option<Box<Node>>, r: Option<Box<Node>>, v: i32 }
pub fn weigh(t: &Node) -> i64          pub fn count(t: Option<&Node>) -> i32          // count(Some(&t))
let t = make(d, d + 1); .. weigh(&t) ..                                           // release(t): the drop at the block's end
```
```go
type node struct{ l, r *node; v int32 }
func weigh(t *node) int64              func count(t *node) int32       // release and its calls left out: the collector
```
**Every caller** of `weigh`: passes a non-null node it owns or borrows and keeps nothing past the call (F6): the
`:struct-ref` shape gives the parameter; `count`'s NULL test makes it `Option<&Node>` (F18, null-tested). The fields are
the hard part: `Option<Box<_>>` needs **F12 at the field**: every store into `l`/`r` is a fresh allocation or NULL, the
pointer never copied elsewhere (no two parents), freed once (`release`, which takes ownership: by value, Rust's drop). Go
needs none of this: `*node` is safe as it stands, `free` is nothing. **What breaks it:** a node shared by two parents (a
DAG: `Rc`), a cycle or a parent pointer (`Weak`, or refused); a pointer to a stack struct kept in another
(c2r-pointers.c:64, `n1 = {1, &n2, 8}`: `Option<&'a Node<'a>>` compiles, `n4_self_ref.rs`'s `caller`); a struct pointing
at itself (`self = {5, &self, 3}`: no reference form, E0425 in `n4_self_ref.rs`; stays U, `*mut Node`); `free` of a node
still referenced; `realloc` of an array holding nodes.

## 5. A swap of two pointers that may be equal: `swap` (pass2-sample.c:22), `pairs` (CompCert qsort.c:16's shape)

C: `swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }`, called `swap(&a, &b)` (pass2-sample.c:42, two locals). The
corpus's may-equal case is CompCert's qsort.c:16, which swaps `base[i]` and `base[hi]` with `i == hi` when the pivot is
the largest (cited). The fixture's `pairs(int *base, int n)` calls `swap(&base[i], &base[j])` for every `j >= i`, the equal
pair included; `main` calls `swap(&x, &x)` and `pairs(v + 2, 3)`.

```rust
fn swap(a: &mut i32, b: &mut i32)                swap(&mut a, &mut b);           // distinct locals: the reference rung
base.swap(i, j);                                                                 // one slice, indices may be equal
fn swap_cells(a: &Cell<i32>, b: &Cell<i32>)      swap_cells(&base[i], &base[j]);  // the general form
pairs_cells(Cell::from_mut(&mut v[2..5]).as_slice_of_cells());
```
```go
func swap(a, b *int32) { t := *a; *a = *b; *b = t }     swap(&base[i], &base[j]);  swap(&x, &x)
```
**Every caller** for `&mut`: its two arguments name distinct objects when either is written (F5: two own locals; two
elements of one array only with indices provably different). `swap(&mut base[i], &mut base[j])` and `swap(&mut x, &mut x)`
are E0499 (`n5_swap_alias.rs`, rustc's answer). When distinctness is unknown, the program-wide form is `&Cell<T>`: the
caller's array viewed as cells, the callee's reads and writes `get`/`set` in C's order, equal arguments allowed; or the
slice's method by indices when the callee is recognized as a swap. Go needs only that each pointee is a Go value (a local,
a Go slice's element): its pointers alias freely. **What breaks it:** the two pointers of different types over one object
(torture 20060930-2.c:28 `bar(&s, &s)` with a `struct S *` and a `struct T *` written through `memcpy`: type punning,
refused, stays V/U); a comparison of the two pointers (musl's memmove: `d == s`, `(uintptr_t)s - (uintptr_t)d - n`, an
integer from a pointer: refused); `memcpy` of overlapping elements (UB in C; CompCert's knucleotide.c:263 swaps `s[i]`,
`s[j]`, `j > i`, through memcpy: `s.swap(i, j)` needs F5 on the indices).

## 6. A matrix by rows: `two_rows`, `rows` (torture pr38048-2.c:3 `inv_J`; mandelbrot-3.c:42)

The samples (cited): `inv_J(int a[][2])` reads two rows of its caller's `int mat[2][2]`; mandelbrot-3.c:42's `row_bitmap
= bitmap + (bytes_per_row * y)` writes one row per `y`. The fixture's `two_rows(int a[][2])`, called with a local
`int m[2][2]`, `big` and `big + 1`; `rows(bitmap, bytes_per_row, n)` with `row = bitmap + bytes_per_row * y`.

```rust
fn two_rows(a: &[[i32; 2]]) -> i32          two_rows(&m); two_rows(&big[1..])
for (y, row) in bitmap.chunks_exact_mut(bytes_per_row).take(n).enumerate() { row[x >> 3] |= .. }
```
```go
func twoRows(a [][2]int32) int32            twoRows(m[:]); twoRows(big[1:])
row := bitmap[bytesPerRow*y : bytesPerRow*(y+1)]
```
**Every caller:** the pointee is an array type of constant length (`int (*)[2]`, F13); the rows read lie within the
argument's rows (F1, counted in rows: `big + 1` has 2). For the flat row pointer: a derived pointer `base + w * y` used only
for indexing below `w` (F14, the derived row: a range fact `x >> 3 < w`, else a bounds check), rows disjoint by
construction. **What breaks it:** a row pointer compared or kept (torture 20080424-1.c:11 `x != g[i + 8]`, rows' identities
compared: refused, stays V); a row length that varies at run time without a parameter (`a[i * n + j]` stays a flat
`&[T]`, n an integer); rows handed to threads (mandelbrot-3.c's workers write rows of a global from three threads:
`chunks_exact_mut` with scoped threads is a program-level rewrite, not a parameter rung; refused here).

## 7. A string to its 0: `parse_int` (musl src/stdlib/atoi.c:4)

The sample (cited): musl's `atoi(const char *s)` skips blanks, takes a sign, reads digits with `s++` until a non-digit (the
0 at the latest); called on `argv[1]` by fannkuchredux.c:82 and fft.c:154. The fixture's `parse_int(const char *s)` has
that shape (its digits summed unsigned, so an overflow wraps without undefined behaviour); `main` calls it on `argv[1]`, on
literals and on a written `char buf[8]`.

```rust
pub fn parse_int(s: &[u8]) -> i32       // let at = |i| s.get(i).copied().unwrap_or(0): past the end reads C's 0
parse_int(a.as_bytes())  /* argv */     parse_int(b"  -17x")        parse_int(&buf)  /* the 0 inside */
```
```go
func parseInt(s string) int32           parseInt(os.Args[1]); parseInt("  -17x"); parseInt(string(buf[:]))
```
**Every caller:** passes a 0-terminated string: a literal, an argument, or an array holding a 0 within its length (F15,
the terminator known: literals and `argv` by construction, an array's 0 by its initializer or a store the fact sees);
**the callee:** the pointer only moves forward by one (F4, the cursor), every read is `*s`, each loop stops on a byte the 0
does not pass (a blank, a sign, a digit), the string is never written or kept (F6): so reading the slice's end as 0 is C's
read of the 0. Rust's slice form takes the bytes with or without their 0, so `argv` needs no `CStr`; Go's `string` needs
an array's bytes copied once (`string(buf[:])`, legal since nothing writes them during the call). Kept from C: `'\v'` is a
blank (Rust's `is_ascii_whitespace` leaves it out, so the blank test is written out); `"99999999999"` wraps (`wrapping_*` on
`u32` in Rust, Go's `uint32` as it is). **What breaks it:** a string without its 0 in its object (`char b[3] = "abc"`:
C reads past it; Rust stops at the slice's end, an answer where C's was undefined); the callee keeping `s` (strtol's
`endptr` returns a pointer into the caller's string: a pair (index, value), F7); a write through the string while it is
read; musl's own `strlen` (src/string/strlen.c:10): words read through a `may_alias` cast past the 0 within an aligned word,
and `(uintptr_t)s % ALIGN`, an integer from a pointer: refused at V/U (its `for (; *s; s++)` tail alone is this rung).

## 8. A buffer that is written and returned: `carry`, `stamp` (torture pr44852.c:2 `sf`; musl strcpy.c:3)

The samples (cited): pr44852.c's `sf(char *s, char *s0)` writes the bytes from `s0` up to `s` backwards and returns a
pointer into them, which its caller (:18) compares with `s + 1`; musl's `strcpy` returns its destination. The fixture's
`carry(char *end, char *start)` increments a decimal string from `start` up to `end` and returns the pointer to the last
digit changed (`start` when all were nines); `stamp(char *dest, const char *tag, int n)` writes `dest` and `return dest;`,
and its caller keeps `p = stamp(b, ..)`, tests `p == b`, and prints `stamp(b + 4, ..) - 4`.

```rust
pub fn carry(s: &mut [u8]) -> usize        let r = carry(&mut s[..e]);                 // start = 0, end = e
fn stamp(dest: &mut [u8], tag: &[u8], n: i32)    stamp(&mut b, b"run", 47); stamp(&mut b[4..], b"x", 3); cstr(&b)
```
```go
func carry(s []byte) int                    r := carry(s[:e])
func stamp(dest []byte, tag string, n int32)     stamp(b[:], "run", 47); stamp(b[4:], "x", 3)
```
**Every caller:** `start <= end` into one object (F7, the pair); the result compared only with pointers into the same
object (an index). For `stamp`: the callee returns its parameter unchanged on every path (F16, returns-param), so the result
is dropped and the caller's uses of it become its own array (`p == b` folds to true, `p - 4` to `b`). **What breaks it:**
keeping the returned `&mut` beside the caller's own array (`let p = stamp(&mut b, ..); p.as_ptr() == b.as_ptr()`: E0502,
`n8_buffer_keep.rs`): Rust needs F16, or a caller that uses only the result; pointer arithmetic on the result that leaves
its slice (`- 4`: no slice form; with F16 it is the caller's own array); a result that is another object on some path (an
allocation, `NULL` on error: `Option<&mut [u8]>` or a `Vec`, another rung); sf's own first read `*--s` reads before `s0`
when `s == s0` (Rust panics on the empty slice where C was undefined; `carry` tests `p > start` first).

## 9. Across the eight

- **Go needs fewer facts than Rust.** Go's pointers alias, outlive their call and need no owner, so its rungs need: the
  pointee a Go value (not crt memory: §14.3), F1 for slices, F9 for results, F4 and F7 for cursors. Rust's add F5
  (distinctness under `&mut`), F6 (no pointer kept), F12 (ownership) and F16 at the callers.
- **Go's products feeding sums are converted, as cgo prints them.** The Go spec allows `x*y + z` as one rounding, across
  statements too (`h := k*a; c + h`); C as ci runs it rounds twice. cgo's printer already writes a float product as an
  explicit conversion (`rounded`, arbace/kernel/cgo.ae:926: `float64(x*y) + z`; a double product of two floats is left
  bare at line 1203, being exact), and the hand Go carries the same conversions (shape 1's `float64(b[i]*4.0)` and its
  harness's `float64(float64(j)*20.0) - 1.0`, shape 3's harness), so the hand form and the printed form agree on arm64.
  Measured on an earlier copy of shape 3 (bisect.c's dbisect, go1.27.1 arm64, `-gcflags=-S`): with the conversions, 2
  fused instructions, both a division by `0x1p-52` made an exact multiplication (harmless); without them, 8
  (FMADDD/FMSUBD); on that fixture's inputs both builds printed ci's bits, so the conversions are kept by the rule, not by
  a measured difference. Rust never contracts.
- **Pointers that move become indices** (2, 7, 8): `p++` an index's `+= 1`, `*p` `s[i]`, `p < end` `i < len`, `p >
  start` `p > 0`, a returned pointer an index the caller adds its base to. This is the commonest C loop, and census's
  `ptr-param-shape` calls it `:other` today (§0).
- **Lengths fold into slices** when the length parameter is only a bound (F3); kept as a parameter otherwise.
- **Overflow:** the hand Rust uses plain `+` where a range bounds the value (counts below a length, the fixtures' small
  values) and `wrapping_*` where C's inputs wrap (shape 7); rustc's run with overflow checks and debug assertions on (of an
  earlier copy of the eight) found no panic. c2r keeps K2-Q3's `wrapping_*` until a range fact (F11) exists.
- **The refusals by class:** an integer from a pointer (strlen, memmove, cgo-frame.c:18); pointers into two objects
  compared or subtracted (20080424-1.c:11; cgo-frame.c:27 `a - b` of two allocas); type punning through aliasing pointers
  (20060930-2.c); a pointer to a static kept or returned (20030913-1.c:7); a self-referencing struct (c2r-pointers.c:64);
  a byte view of another object (torture 20000801-1.c:32 `foo((char *)&one, sizeof(one))`, whose callee is shape 2: the
  caller's cast is the refusal, `i32::to_ne_bytes` a program rewrite); threads writing rows of a global (mandelbrot-3.c);
  a pointer before its object kept as a pointer (CompCert fft.c:27 `px = x - 1`: F10's constant offset prints it as
  `x[i - 1]`).

## 10. The facts asked of cfacts, by name (proposed)

Per pointer parameter, from the callee: census's **`:shape`** with **`:written`** (`&` or `&mut`); **F3 `:len-of`** (which
integer parameter bounds its indices, used for nothing else); **F4 `:cursor`** (assigned only by `p ± c` of itself,
compared only with pointers into its object: today's `:other`, split); **F6 `:kept`** (stored, returned, or passed to a
callee that keeps it: must be no); **F9 `:write-first`** (written before read on every returning path: `:out` split);
**F13 `:row-type`** (`T (*)[N]`); **F14 `:derived-rows`** (`p + w * y` only indexed below `w`); **F16 `:returns-param`**
(returns this parameter unchanged on every path); **F17 `:passes-to`** (passed on unchanged only to callees' parameters of
a reference shape: the shape kept by a fixpoint, else `:other`); **F18 `:null-tested`** (compared with NULL only:
`Option<&T>`, today `:other`); and the element addresses taken from a `:slice` (`&base[i]` passed on), which today's
`:slice` hides. Per call site, from each caller: **F1 `:extent`** (the argument's object and its element count from the
pointer), **F2 `:arg-object`** (own array, own local `&x`, a parameter, an allocation, a static, a literal), **F5
`:distinct`** (pairwise, for arguments either of which is written), **F7 `:pair`** (two arguments into one object,
ordered), **F8 `:fresh-local`** (`&x` of a local not read before the call), **F10 `:offset`** (the argument is its array
plus a constant, the same at every call), **F15 `:terminated`** (a 0 within the extent). Per type or field, program-wide:
**F12 `:owns`** (every store a fresh allocation or NULL, never copied, freed once). Not per parameter at all: **F11**
integer ranges (`fields >= 0`, overflow-freedom).

## 11. Open questions for the user

1. **Cursors as a rung of their own** (F4): §14.4's slices rung excludes a pointer "assigned, offset"; three of the eight
   shapes are exactly that. Take the cursor-to-index form into the reference rungs (recommended), or leave such functions
   at V/U?
2. **`&Cell<T>` for may-alias pointer pairs** (shape 5): a fifth Rust reference form beside the four, safe, needing no F5;
   or stay V when F5 fails? Recommended: Cell, since most swaps' arguments are one array's elements.
3. **Ownership (F12) is beyond the per-parameter shape**: `Option<Box<T>>` fields need a whole-program fact about the
   stores into a field. In scope of K2-Q8 (a)'s rungs, or a later rung (a "Box rung") with `*mut` fields until then?
4. **Folding a returned parameter (F16)** rewrites the caller's uses of the result (`p == b` to true): acceptable as a
   printer's rewrite, or should the function keep `-> &mut [u8]` and refuse callers that keep both?
5. **Passed-on and null-tested pointers** (F17, F18): census counts both `:other`; the rungs need the shape to flow
   through calls and NULL tests to become `Option`. In cfacts (its step 4 for F17), or the census's rule kept and these left
   at V?
6. **Signedness and ranges** (F11): narrowing C's `int fields` to `usize` needs range facts cfacts does not plan; keep
   C's types (`i32`, signed compares) in the rungs until a range analysis exists?
