/* Aggregates of no Go struct read, stored, passed and returned whole (doc/core/SPEC.md §14.13, CR4b-Q23; queue task 863), a
   program of bin/core-kernel cgo-sample: each run must equal ci's. A union of mixed members, a struct holding one, an unnamed
   member or a flexible array has no Go struct: its objects live in crt's memory, and its value is its bytes, a Go array of
   them. Left to cf2g before 863 ("an aggregate read whole", "a value of type :union"). Also the room an aggregate crossing
   into ci takes in the frame: one C statement's, at its own alignment ("no room in the frame" before). The raiser's fault
   opaque-store (a store leaves the last byte out) breaks it (cgo-controls). */
#include <stdio.h>
#include <stdarg.h>

struct P { int x, y; };
union M { struct P p; char s[12]; long l; };
struct H { int tag; union M m; };
struct F { int n; char tail[]; };
struct N { int a; struct { int b, c; }; };
struct S { int v; };

static union M make(int k) {
  union M m;
  m.s[11] = (char)(k + 2);
  m.p.x = k;
  m.p.y = k * 2;
  return m;
}
static int look(union M m) { return m.p.x + m.p.y * 3 + m.s[11] * 5; }
static struct H hold(int k) {
  struct H h;
  h.tag = k;
  h.m = make(k + 1);
  return h;
}
static struct N both(int k) { struct N n = {k, {k + 1, k + 2}}; return n; }

static int assigned(int k) {
  union M a = make(k), b, v[2];
  struct H h = hold(k), *p = &h;
  b = a;
  a.p.x = 100;
  v[1] = b;
  v[0] = p->m;
  *p = hold(9);
  return look(a) + look(b) * 7 + look(v[0]) * 11 + look(v[1]) * 13 + look(p->m) + p->tag;
}

/* a value's member, read of a call's result: a Go struct's field, a member of one held as bytes, an array's element */
static int member(int k) {
  return make(k).p.y + make(k).s[11] + hold(k).m.p.x + both(k).c;
}

static int chosen(int k) {
  union M a = make(1), b = make(2);
  return look(k ? a : b) + look((k++, b)) + k;
}

static int flexible(struct F *f, struct F *g) {
  *g = *f;
  return g->n;
}

static int variadic(int n, ...) {
  va_list ap;
  int s = 0, i;
  va_start(ap, n);
  for (i = 0; i < n; i++) {
    struct S a = va_arg(ap, struct S);
    union M m = va_arg(ap, union M);
    s = s * 7 + a.v + look(m);
  }
  va_end(ap);
  return s;
}

/* through a pointer and through ..., the frame's room used again by each statement */
static int (*lookp)(union M) = look;
static int crossing(int k) {
  struct S a = {k}, b = {k + 1};
  int s = lookp(make(k));
  s = s * 3 + variadic(2, a, make(1), b, make(2));
  s = s * 3 + variadic(1, b, make(3));
  s = s * 3 + variadic(1, a, make(4));
  return s;
}

int main(void) {
  struct { struct F f; char room[4]; } one = {{5}, "abc"}, two = {{0}, "xyz"};
  printf("%d %d %d %d\n", assigned(3), member(4), chosen(0), chosen(1));
  printf("%d %d\n", flexible(&one.f, &two.f), two.room[1]);
  printf("%d\n", crossing(5));
  return 0;
}
