// An effect in the place an argument names happens once, whatever becomes of the argument: dropped, one Cell for two, a temporary
// (SPEC.md §15.7.2). From the review of refs-rust-1222.
// c2r-ref: ignore.p unused
// c2r-ref: skip.v unused
// c2r-ref: two.a - declined an object given twice at an index with an effect (a Cell)
// c2r-ref: pair.a cell
// c2r-ref: beside.a ref-mut
// c2r-ref: sum.v - row-of-array main
// c2r-ref: step.v slice-mut
#include <stdio.h>
static int calls;
static int nx(void) { return calls++ % 3; }
static int same(void) { calls++; return 1; } // the same row in whatever order the arguments go
static int ignore(const int *p, int k) { return k + 1; }
static int skip(const int *v, int k) { return k * 2; }
static int two(int *a, int *b) { *a += 1; *b += 2; return *a * 10 + *b; }
static int pair(int *a, int *b) { *a += 1; *b += 2; return *a * 10 + *b; }
static int beside(int *a, int k) { *a += k; return *a; }
static int sum(const int *v, int n) { int t = 0; for (int i = 0; i < n; i++) t += v[i]; return t; }
static int step(int (*v)[2], int n) { v[nx()][1] += n; return v[0][1] * 100 + v[1][1] * 10 + v[2][1]; }
int main(void) {
  int m[3][2] = {{1, 2}, {3, 4}, {5, 6}}, w[3][2] = {{1, 1}, {1, 1}, {1, 1}}, z[3][2] = {{1, 1}, {2, 2}, {3, 3}}, s[3][2] = {{0}}, q[3][2] = {{1, 1}, {2, 2}, {3, 3}}, x = 1, i = 1;
  int r = ignore(&m[nx()][1], 5); printf("%d %d\n", r, calls);
  r = skip(m[nx()], 4) + skip(&m[nx()][0], 1); printf("%d %d\n", r, calls);
  r = two(&m[same()][0], &m[same()][1]); printf("%d %d | %d %d %d %d %d %d\n", r, calls, m[0][0], m[0][1], m[1][0], m[1][1], m[2][0], m[2][1]);
  r = pair(&w[i][0], &w[i][1]) + pair(&x, &x); printf("%d | %d %d %d\n", r, w[1][0], w[1][1], x);
  r = beside(&q[nx()][1], 7); printf("%d %d | %d %d %d\n", r, calls, q[0][1], q[1][1], q[2][1]);
  r = sum(z[nx()], 2); r += sum(&z[nx()][1], 1); printf("%d %d\n", r, calls);
  r = step(s, 4); r += step(s, 5); printf("%d %d\n", r, calls);
  return 0;
}
