// What a guard of the reference rungs holds back, a function each (SPEC.md §15.7.2): without the guard the answer or the text is wrong.
// c2r-ref: three.p - declined an object at a computed index beside an effect
// c2r-ref: tri.r cell
// c2r-ref: grid.m - declined two computed indexes in one updated place
// c2r-ref: last.v slice
// c2r-ref: jump.p ref-mut null
// c2r-ref: soft.p ref-mut null
#include <stdio.h>
static int k;
static int nx(void) { return ++k; }
static int back(void) { return --k; }
// an object at a computed index given twice beside an effect on the index
static int three(int *p, int *q, int n) { *p += n; *q += n; return *p * 10 + *q; }
// one element given twice, another beside them
static int tri(int *p, int *q, const int *r) { *p += *r; *q += *r; return *p + *q; }
// two computed indexes in one updated place
static int grid(int (*m)[3]) { m[nx() & 1][nx() % 3] += 5; return m[0][1] * 100 + m[1][0] * 10 + m[1][2]; }
// an element counted back from a computed one
static int one(const int *p) { return *p; }
static int last(const int *v, int n) { return one(v + n - 1); }
// an index with an effect beside a value that reads what it changes
static int times(const int *p, int n) { return *p * n; }
// a jump out of the test's block, past its return
static int jump(int *p, int c) {
  if (!p) { if (c) goto in; return 1; in:; }
  if (c) return 7;
  *p += *p + 1; return *p;
}
// a test that does not leave
static int soft(int *p) { int r = 0; if (!p) r = 5; if (p) { *p += *p; r = *p; } return r; }
int main(void) {
  int m[4][2] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}}, a[3] = {1, 2, 3}, v[4] = {4, 5, 6, 7}, x = 2, y = 3, g[2][3] = {{0}};
  printf("%d", three(&m[k][0], &m[k][0], nx())); printf(" %d %d %d\n", m[0][0], m[1][0], k);
  printf("%d", tri(&a[0], &a[0], &a[1])); printf(" %d\n", a[0]);
  k = 0; printf("%d\n", grid(g));
  printf("%d\n", last(v, 3));
  k = 0; printf("%d\n", times(&v[nx()], k)); printf("%d\n", times(&v[back()], k));
  printf("%d %d %d %d\n", jump(&x, 0), jump(0, 0), jump(0, 1), jump(&x, 1));
  printf("%d %d\n", soft(&y), soft(0));
  return 0;
}
