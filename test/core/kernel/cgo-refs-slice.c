// cgo's reference rungs, step 3 (doc/core/SPEC.md §15.7.2, refs-go-1222): :slice and :slice-mut printed as Go's []T, the
// caller's Go array (or slice) from an element on; the length parameter kept. What each parameter is expected to be beside it
// (cfacts' answer, cgo's printing); rowsum's and its array's stay crt's (a row of a two-dimensional array, :row-of-array).
#include <stdio.h>

struct pt { int x, y; };

static long sum(const int *a, int n) { long s = 0; for (int i = 0; i < n; i++) s += a[i]; return s; }  //: slice
static void fill(double *d, int n, double v) { for (int i = 0; i < n; i++) d[i] = v * i; }            //: slice-mut
static int first2(const int *p) { return p[0] * 10 + p[1]; }                                           //: slice
static void scale(int *a, int n, int k) { for (int i = 0; i < n; i++) a[i] *= k; }                     //: slice-mut
static long tail(const int *a, int n) { return sum(a + 1, n - 1); }                                    //: slice, passed on
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }                                      //: ref-mut ×2
static void sort(int *base, int n) {                                                                   //: slice-mut, its elements to swap
  for (int i = 0; i < n; i++) for (int j = n - 1; j > i; j--) if (base[j] < base[i]) swap(&base[i], &base[j]);
}
static int sumx(const struct pt *ps, int n) { int s = 0; for (int i = 0; i < n; i++) s += ps[i].x * ps[i].y; return s; }  //: slice
static long maybe(const int *p, int n) { return p ? sum(p, n) : -1; }                                  //: slice, null
static int head(const int *p) { return *p + p[2]; }                                                   //: slice, *p its element 0
static long rowsum(const int *r, int n) { long s = 0; for (int i = 0; i < n; i++) s += r[i]; return s; }  //: crt's (a row)

int main(void) {
  int a[6] = { 5, -3, 8, 1, 9, 2 }, m[2][3] = { { 1, 2, 3 }, { 40, 50, 60 } };
  double d[4];
  struct pt ps[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
  printf("sum %ld %ld %ld %ld\n", sum(a, 6), sum(a + 2, 3), sum(&a[1], 2), tail(a, 6));
  printf("first2 %d head %d row %ld\n", first2(a + 4), head(&a[1]), rowsum(m[1], 3));
  fill(d, 4, 1.5);
  printf("fill %.1f %.1f %.1f %.1f\n", d[0], d[1], d[2], d[3]);
  scale(a, 6, 2); scale(a + 4, 2, 10);
  printf("scale %d %d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4], a[5]);
  sort(a + 1, 4);
  printf("sort %d %d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4], a[5]);
  sort(a, 6);
  printf("sort %d %d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4], a[5]);
  printf("sumx %d %d maybe %ld %ld\n", sumx(ps, 3), sumx(&ps[1], 2), maybe(0, 0), maybe(a, 2));
  return 0;
}
