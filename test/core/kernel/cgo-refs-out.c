// cgo's reference rungs, step 2 (doc/core/SPEC.md §15.7.3, refs-go-1222): :out, and :ref and :ref-mut to a scalar, printed as
// Go's *T of the caller's Go variable. Each parameter's answer (core.cfacts' form) beside it.
#include <stdio.h>

struct pair { int a; long b; };

static int get(const int *p) { return *p * 3; }                                      //: get.p ref
static void bump(long *p, long d) { *p += d; }                                        //: bump.p ref-mut
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }                     //: swap.a ref-mut, swap.b ref-mut
static int halvings(double x, int *e) {                                               //: halvings.e out
  int n = 0;
  while (x >= 2.0) { x /= 2.0; n++; }
  *e = n;
  return n * 10;
}
static void split(int v, int *q, int *r) {                                            //: split.q out, split.r out
  if (v < 0) { *q = -1; *r = 0; return; }
  *q = v / 7; *r = v % 7;
}
static void make(struct pair *o, int k) { struct pair t = { k, 2L * k }; *o = t; }    //: make.o out
static void both(int *q, int *r) { split(40, q, r); }                                 //: both.q out, both.r out
static double scaled(const double *x, float *y) { *y = (float)(*x / 4); return *x * 2; }  //: scaled.x ref, scaled.y out

int g = 5;
static int read_g(const int *p) { return *p + 1; }                                    //: read_g.p ref (a static object: kept)

int main(void) {
  int v = 7, w = 9, e, q, r, arr[3] = { 1, 2, 3 };
  long acc = 100;
  struct pair pr, ps[2];
  float y;
  double d = 10.5;
  printf("get %d %d\n", get(&v), get(&arr[2]));
  bump(&acc, 5); bump(&acc, -2);
  swap(&v, &w);
  swap(&arr[0], &arr[2]);
  printf("acc %ld v %d w %d arr %d %d %d\n", acc, v, w, arr[0], arr[1], arr[2]);
  int h = halvings(37.0, &e);
  printf("halvings %d %d\n", h, e);
  split(100, &q, &r); printf("split %d %d\n", q, r);
  split(-3, &q, &arr[1]); printf("split %d %d\n", q, arr[1]);
  make(&pr, 6); make(&ps[1], 9);
  printf("make %d %ld %d %ld\n", pr.a, pr.b, ps[1].a, ps[1].b);
  both(&q, &r); printf("both %d %d\n", q, r);
  double z = scaled(&d, &y); printf("scaled %.2f %.3f\n", z, y);
  printf("g %d\n", read_g(&g));
  return 0;
}
