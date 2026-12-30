/* Initializer lists and compound literals taken plain (doc/core/SPEC.md §14.13, CR4b-Q24 and Q25; queue task 863), a program
   of bin/core-kernel cgo-sample: each run must equal ci's. A list is filled into its type as ci's builder fills it: elements in
   order, designators (nested, a range, one that goes back), braces elided, a string literal for a character array, a union's
   member, an anonymous member's members. A Go value is a composite literal, an object of the C frame a store a leaf. A compound
   literal only read is its value; one whose address is taken has room of its own in the function's frame. Left to cf2g
   before 863 (the raiser's "a designated initializer", "an initializer's braces elided", "place.compound-lit" and others). The
   raiser's faults init-designator (an element designated goes one place on) and literal-room (a compound literal's object laid
   over the next one's) break it (cgo-controls); c2r refuses it with the first planted (c2r-controls).
   c2r-run: equal */
#include <stdio.h>

struct P { int x, y; };
struct R { struct P lo, hi; char name[6]; };
struct B { unsigned a : 3; int b : 5; long c; };
union U { int i; double d; unsigned char c; };
union W { int i; char s[12]; struct P p; };
struct A { int k; union { int m; float f; }; struct { short u, v; }; int z; };

static int trace;
static int step(int v) { trace = trace * 10 + v; return v; }
static int sum(const int *p, int n) { int s = 0; while (n--) s = s * 3 + p[n]; return s; }
static int px(const struct P *p) { return p->x * 100 + p->y; }
static void bump(struct P *p) { p->x++; p->y--; }

/* designators of a Go array and a Go struct, with a hole, a range and one going back */
static int designated(int k) {
  int a[8] = {[2] = k, 5, [6] = 7, [0] = 1, 2};
  int r[6] = {[1 ... 3] = 4, 9};
  struct R s = {.hi = {.y = k, .x = 3}, .lo.y = 8, .name = "ab"};
  return a[0] + a[1] * 2 + a[2] * 3 + a[3] * 5 + a[4] + a[6] * 7 + a[7] + r[0] + r[1] + r[3] * 2 + r[4] * 11 + r[5]
         + s.lo.x + s.lo.y * 13 + s.hi.x * 17 + s.hi.y * 19 + s.name[1] + s.name[2];
}

/* braces elided, in an array of structs and a struct of structs */
static int elided(int k) {
  struct P v[3] = {1, 2, 3, k};
  struct R s = {k, 2, {3, 4}, {'x', 'y'}};
  return v[0].x + v[0].y * 10 + v[1].x * 100 + v[1].y * 1000 + v[2].x + s.lo.x + s.lo.y + s.hi.x * 5 + s.hi.y * 7 + s.name[1];
}

/* character arrays from string literals: exact, padded, cut at the array's length */
static int strings(int i) {
  char a[] = "hello", b[8] = "hey", c[3] = {"xyz"};
  unsigned short w[4] = u"ab";
  return a[i] + a[5] * 100 + b[2] * 3 + b[6] + c[2] * 7 + w[1] * 11 + w[3] + (int)sizeof a;
}

/* unions: a word (a Go value) by its first member and by another, and one in the C frame */
static int unions(int k) {
  union U u = {k}, d = {.d = 2.5}, c = {.c = 200};
  union W w = {.p = {k, 4}}, s = {.s = "wide"};
  return u.i * 3 + (int)(d.d * 4) + c.i + w.p.x + w.p.y * 5 + s.s[2];
}

/* an anonymous member's members, in order and designated */
static int anonymous(int k) {
  struct A a = {1, {k}, {3, 4}, 5}, b = {.m = k, .v = 6, 7};
  struct A *p = &a;
  return p->k + p->m * 3 + p->u * 5 + p->v * 7 + p->z * 11 + b.k + b.m * 13 + b.u + b.v * 17 + b.z * 19;
}

/* the same shapes in the C frame (their addresses leave them) */
static int framed(int k) {
  int a[6] = {[4] = k, 5, [1] = 2};
  struct R s = {.hi.x = k, .hi.y = 9, .name = {[1] = 'q'}};
  struct B b = {.b = -3, .c = k, .a = 9};
  struct B *q = &b;
  bump(&s.hi);
  return sum(a, 6) + px(&s.hi) + px(&s.lo) + s.name[1] + q->a * 3 + q->b * 5 + (int)q->c;
}

/* the values are evaluated in the list's order, each once, and one is read before a later one changes it */
static int order(int i) {
  int a[3] = {step(1), step(2), step(3)};
  struct P p = {.y = step(4), .x = step(5)};
  struct P q = {i, i++};
  struct P r = {i++, i};
  return a[0] + a[2] + p.x * 7 + p.y + q.x * 11 + q.y * 13 + r.x * 17 + r.y * 19 + i;
}

/* compound literals: read whole, passed, returned, assigned, a scalar's, one only indexed */
static struct P make(int k) { return (struct P){k, 2}; }
static int take(struct P p) { return p.x * 10 + p.y; }
static int literals(int k) {
  struct P p;
  p = (struct P){.y = k};
  return take((struct P){k, 3}) + take(make(k + 1)) + p.y + (int){k + 4} + ((int[]){3, k, 5})[1] + ((struct P){k, 9}).y;
}

/* compound literals with an address: each its own object, changed through its pointer, both alive */
static int addressed(int k) {
  struct P *p = &(struct P){k, 1}, *q = &(struct P){2, k};
  int *v = (int[]){1, 2, k, [5] = 6};
  const char *s = (char[]){"lit"};
  int t = 0, i;
  bump(p);
  for (i = 0; i < 3; i++) {
    struct P *n = &(struct P){i};
    bump(n);
    t = t * 5 + px(n);
  }
  return px(p) * 3 + px(q) + sum(v, 6) + s[1] + t;
}

int main(void) {
  printf("%d %d %d %d\n", designated(4), elided(5), strings(1), unions(6));
  printf("%d %d %d\n", anonymous(3), framed(7), order(2));
  printf("%d\n", trace); /* 12345: the calls in the list's order */
  printf("%d %d\n", literals(5), addressed(8));
  return 0;
}
