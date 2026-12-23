// Two pointers that may name one object (SPEC.md §15.7.2): each a `&Cell<T>`, read whole and written whole; every answer here turns
// on what the second name sees.
#include <stdio.h>
struct pt { int x, y; };
struct box { struct pt at, to; int v[4]; };

// c2r-ref: swap.a cell
// c2r-ref: swap.b cell
// c2r-ref: twice.a cell
// c2r-ref: twice.b cell
// c2r-ref: steps.a cell
// c2r-ref: steps.b cell
// c2r-ref-safe: swap twice steps both flip shift shift3 near mixed turn
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
static int twice(int *a, const int *b) { *a = 5; int r = *b; *a = 6; return r * 10 + *b; }
static int steps(int *a, int *b) { *a += 3; ++*b; int r = (*a)++; r = r * 100 + (*b -= 2); return r * 100 + (*a = *b * 2); }

// passed on, and a scalar that reads the object beside
// c2r-ref: both.p cell
// c2r-ref: both.q cell
static int both(int *p, int *q, int n) { swap(p, q); return twice(q, p) + n + *p; }

// a structure whole; one read by its members; one written by a member keeps the raw pointer
// c2r-ref: flip.p cell
// c2r-ref: flip.q cell
// c2r-ref: poke.p -
// c2r-ref: poke.q -
static int flip(struct pt *p, struct pt *q) { struct pt t = *p; *p = *q; *q = t; return p->x * 10 + (*q).y; }
static int poke(struct pt *p, const struct pt *q) { p->x = 9; return q->x; }

// a slice of Cells: two windows of one array, one element and the array
// c2r-ref: shift.to slice-cell
// c2r-ref: shift.from slice-cell
// c2r-ref: near.v slice-cell
// c2r-ref: near.one cell
// c2r-ref: turn.v slice-cell
static void shift(int *to, const int *from, int n) { for (int i = 0; i < n; i++) to[i] = from[i] + 1; }
static void shift3(int *v) { shift(v + 1, v, 3); shift(&v[0], v + 2, 1); }
static int near(int *v, int *one, int n) { int t = 0; for (int i = 0; i < n; i++) { *one += v[i]; t += v[i]; v[i]++; } return t; }
static void turn(int *v, int n) { for (int i = 0; i < n; i++) for (int j = n - 1; j >= i; j--) swap(&v[i], &v[j]); }

// a null-able pair, left raw
// c2r-ref: maybe.a - borrow two-names
// c2r-ref: maybe.b - borrow two-names
static int maybe(int *a, int *b) { if (a) *a = 1; if (b) *b = 2; return a ? *a : 0; }

// a double, a pointer
// c2r-ref: mixed.a cell
// c2r-ref: hop.p cell
static double mixed(double *a, double *b) { *a = *a / 2; *b = *b + 1.5; return *a - 1; }
static int hop(int **p, int **q) { *p = *p + 1; return **q; }

static int g = 7, tab[4] = {4, 3, 2, 1};
static void show(const int *v, int n) { for (int i = 0; i < n; i++) printf("%d ", v[i]); printf("\n"); }

int main(void) {
  int x = 4, y = 9, i = 1, v[7] = {5, 3, 9, 1, 0, 7, 2}, m1 = 1, m2 = 1;
  struct pt p = {1, 2}, q = {3, 4}, r = {5, 6};
  struct box b = {{1, 2}, {3, 4}, {1, 2, 3, 4}};
  double d = 8, e = 3;
  int z[3] = {11, 22, 33}, *w = z;
  swap(&x, &x); swap(&x, &y);
  printf("%d %d %d %d\n", x, y, twice(&x, &x), twice(&x, &y));
  printf("%d %d\n", steps(&x, &x), steps(&x, &y));
  printf("%d %d %d\n", both(&x, &x, x + 1), both(&x, &y, y++), x);
  printf("%d %d\n", flip(&p, &p), flip(&p, &q));
  printf("%d %d %d\n", poke(&r, &r), p.x, q.y);
  swap(&b.at.x, &b.at.y); swap(&b.to.x, &b.at.x); swap(&b.v[i], &b.v[i + 1]); flip(&b.at, &b.to);
  printf("%d %d %d %d %d %d\n", b.at.x, b.at.y, b.to.x, b.to.y, b.v[1], b.v[2]);
  shift3(v); show(v, 7);
  printf("%d ", near(v, &v[2], 5)); printf("%d\n", near(v, &y, 3)); show(v, 7);
  turn(v, 7); show(v, 7); turn(v + 2, 3); show(v, 7);
  swap(&g, &g); swap(&tab[0], &tab[3]); swap(&tab[i], &g); printf("%d ", twice(&g, &g)); show(tab, 4);
  printf("%d %d %d\n", maybe(&m1, &m1), maybe(&m2, 0), maybe(0, &m2));
  printf("%.2f %.2f\n", mixed(&d, &d), mixed(&d, &e));
  printf("%d\n", hop(&w, &w));
  return 0;
}
