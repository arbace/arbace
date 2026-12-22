// The reference rungs (K2-Q8 (a), doc/core/SPEC.md §15.7.2): Arbace's own C, each pointer parameter in a shape c2r prints as a Rust
// reference (C2R_REFS=1) or one it must leave as a raw pointer. A line `c2r-ref: F.P WORD` pins what c2r says of a parameter.
#include <stdio.h>
#include <stdlib.h>

// c2r-ref-safe: norm move total bump weight outer same sames tally fill ignore length wide weigh add both put inner step rows copy
struct point { int x, y; };
struct shape { struct point at; int side[4]; struct shape *next; unsigned kind : 3, level : 5; union { int i; float f; } u; };

// c2r-ref: norm.p ref
// c2r-ref: move.p ref-mut
// c2r-ref: move.by ref
static int norm(const struct point *p) { return p->x * p->x + (*p).y * (*p).y; }
static void move(struct point *p, const struct point *by) { p->x += by->x; p->y = p->y + by->y; }

// members of what a reference points at lent on: a struct, an element, the rest of an array; a chain through a pointer read
// c2r-ref: grow.s ref-mut
// c2r-ref: total.v slice
// c2r-ref: bump.n ref-mut
// c2r-ref: chain.s ref
static int total(const int *v, int n) { int t = 0; for (int i = 0; i < n; i++) t += v[i]; return t; }
static void bump(int *n) { ++*n; }
static int grow(struct shape *s, int k) {
  struct point d = {1, k};
  move(&s->at, &d);
  bump(&s->side[k]);
  bump(&s->at.x);
  s->kind = 5; s->level += 9; s->u.i = k; s->u.i += 2;
  return total(s->side, 4) + total(s->side + 1, 2) + total(&s->side[k], 1) + norm(&s->at) + s->kind + s->level + s->u.i;
}
static int chain(const struct shape *s) { return s->next->at.y + s->next->next->side[1] + (s->next->next->next == 0); }

// an object behind a pointer read on the way: no reference can be made of it, so its callee keeps the raw pointer
// c2r-ref: reach.p - declined
// c2r-ref: far.s - passed-to reach
static int reach(const struct point *p) { return p->x * 3 + p->y; }
static int far(const struct shape *s) { return reach(&s->next->at) - reach(&s->at); }

// null given, tested, passed on
// c2r-ref: weight.p ref null
// c2r-ref: outer.p ref null
// c2r-ref: same.p ref null
// c2r-ref: fill.v slice-mut null
// c2r-ref: sames.v slice-mut null
// c2r-ref: tally.count ref-mut null
static int weight(const struct point *p) { if (!p) return -1; return p->x + p->y; }
static int outer(const struct point *p) { return p != NULL ? weight(p) + p->x : 100 + weight(p); }
static int same(const struct point *p) { return weight(&*p) + weight(&p[0]) + weight(p + 0); }
static int tally(int *count, int by) { if (count) { *count += by; return *count; } return 0; }
static int fill(int *v, int n, int with) { if (v == 0) return n; for (int i = 0; i < n; i++) v[i] = with + i; return v[n - 1]; }

// dropped: read nowhere; an argument with an effect still evaluated
// c2r-ref: ignore.p unused
static int calls;
static int next(void) { return ++calls; }
static int sames(int *v) { return fill(&v[0], 2, 5) + fill(v + 0, 1, 6) + fill(&*v, 3, 1); }
static int ignore(int a, int *p, int b) { (void) p; return a - b; }

// strings, compound literals, one object as a slice of one, a wide string
// c2r-ref: length.s slice
// c2r-ref: wide.s slice
static int length(const char *s) { int n = 0; while (s[n]) n++; return n; }
static int wide(const int *s) { int n = 0; for (int i = 0; s[i]; i++) n += s[i]; return n; }

// a static lent & alone is a Rust static; one written a static mut, its reference made of its address
// c2r-ref: weigh.t slice
// c2r-ref: add.to ref-mut
static const int table[3] = {7, 8, 9};
static int ones[3] = {1, 1, 1};
static int sum, cells[5];
static int weigh(const int *t, int i) { return t[i] * t[2 - i]; }
static void add(int *to, int n) { *to += n; }

// what an argument computes beside a borrow of the object it names
// c2r-ref: both.a ref-mut
// c2r-ref: both.b ref
// c2r-ref: put.v slice-mut
static int both(int *a, const int *b, int n) { *a = *a * 2 + n; return *a + *b; }
static int put(int *v, unsigned at, int x) { v[at] = x; return v[0]; }

// an element's place evaluated once, an index moved with it, a constant offset, a pointer into the middle
// c2r-ref: step.v slice-mut
// c2r-ref: inner.v slice
static int inner(const int *v) { return v[0] + 10 * v[1]; }
static int step(int *v, int n) {
  int i = 0, k = 0;
  while (i < n) v[i++] += 3;
  k = *(v + 1) + (v + 1)[1] + inner(v + 2) + inner(&v[n - 2]);
  v[2]--;
  *v = v[2]++;
  return k + *v;
}

// a matrix by rows; a struct copied whole through references; a state machine of gotos
// c2r-ref: rows.m slice
// c2r-ref: copy.to out
// c2r-ref: copy.from ref
// c2r-ref: scan.v slice
static int rows(int m[][3], int n) { int t = 0; for (int i = 0; i < n; i++) t += m[i][0] * 2 + m[i][i % 3]; return t; }
static void copy(struct shape *to, const struct shape *from) { *to = *from; to->side[0] = from->side[3]; }
static int scan(const int *v, int n) {
  int i = 0, t = 0;
  if (n > 3) goto middle;
again:
  if (i >= n) goto done;
  t += v[i];
middle:
  t = t * 2 + v[i];
  i++;
  goto again;
done:
  return t;
}

// left as raw pointers: one object by two names that a call through a pointer takes too (without that, a Cell: c2r-refs-cell.c),
// a pointer read from memory, one kept, an address taken
// c2r-ref: two.a - borrow two-names main also address-kept
// c2r-ref: read.p - source
// c2r-ref: row.v - row-of-array
// c2r-ref: keep.p - stored
// c2r-ref: called.p - address-taken
static int two(int *a, int *b) { *a = 1; *b = 2; return *a; }
static int read(int *p) { return *p; }
static int row(const int *v, int n) { int t = 0; while (n-- > 0) t += v[n]; return t; }
static int *kept;
static void keep(int *p) { kept = p; }
static int called(int *p) { return *p + 1; }

int main(void) {
  struct point p = {3, 4}, q = {10, 20};
  struct shape c = {{1, 2}, {1, 2, 3, 4}, 0, 0, 0, {0}}, b = {{5, 6}, {5, 6, 7, 8}, &c, 1, 2, {0}}, a = {{7, 8}, {9, 10, 11, 12}, &b, 0, 0, {0}}, d,
    e = {{2, 3}, {0}, &c, 0, 0, {0}};
  int n = 5, m = 6, i = 1, z, v[6] = {1, 2, 3, 4, 5, 6}, w[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  move(&p, &q);
  printf("%d %d %d\n", p.x, p.y, norm(&p));
  printf("%d\n", grow(&a, 2));
  printf("%d %d %d %d %d %d\n", a.at.x, a.at.y, a.side[2], a.kind, a.level, chain(&a) + 1000 * far(&e));
  printf("%d %d %d %d\n", outer(&p), outer(0), weight(&q) + same(&q) + same(0), tally(0, 3));
  printf("%d %d\n", sames(0), sames(v));
  z = tally(&n, 3);
  printf("%d %d %d %d\n", z, n, fill(0, 4, 1), fill(v, 6, 2));
  z = ignore(9, malloc(next()), 2) + ignore(1, &v[next()], 1) + ignore(4, &m, 1);
  printf("%d %d\n", z, calls);
  printf("%d %d %d %d\n", length("four"), length("more"), wide(L"ab"), length((char[]) {'x', 'y', 0}));
  printf("%d %d %d\n", total((int[]) {4, 5, 6}, 3), norm(&(struct point) {6, 7}), total(&m, 1));
  printf("%d %d\n", weigh(table, 0), weigh(ones, 1));
  for (int k = 0; k < 4; k++) { static int seen; add(&sum, k); add(&seen, 2); add(&cells[k], seen); add(cells + 4, k); }
  printf("%d %d %d %d\n", sum, cells[3], cells[4], total(cells + 1, 4));
  z = both(&n, &m, n + 1);
  z += both(&m, &n, n = 3);
  z += put(v, v[1], v[2]) + put(v + 1, i++, i * 0 + 7) + put(&v[v[0] - v[0] + 2], 0, v[3]);
  printf("%d %d %d %d\n", z, n, m, i);
  printf("%d\n", step(v, 6));
  for (int k = 0; k < 6; k++) printf("%d ", v[k]);
  copy(&d, &a);
  printf("%d %d %d\n", rows(w, 3), d.side[0], d.at.y);
  printf("%d %d %d\n", scan(v, 3), scan(v, 6), rows(w + 1, 1));
  int out = 11, own = 5, grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
  keep(&out);
  int (*f)(int *) = called;
  printf("%d %d %d %d %d\n", two(&own, &own), read(kept), f(&own), *kept, row(grid[1], 3));
  return 0;
}
