/* Two programs of the torture lists the raiser did not raise at all or whose main fell back for its own failure (queue task
   863), a program of bin/core-kernel cgo-sample: each run must equal ci's. A C function named as a head of Arbace's Go forms
   (fn, zero, lit, conv, when) is called under go/call: pr69691's fn stopped the whole program ("fn needs a parameter vector").
   A float constant past float's range is C's infinity: ieee/compare-fp-4's main ("Value out of range for float: Infinity"). A
   statement expression that yields another's value (20000917-1). A chain of arrows through an array member ("not a type: nil").
   The raiser's fault reserved-head (a call of such a function by its bare name) must fail its raising (cgo-controls' names). */
#include <stdio.h>

static int fn(int x) { return x * 3; }
static int zero(void) { return 40; }
static int lit(int a, int b) { return a * 10 + b; }
static int conv(int a, int b) { return a - b; }
static int when(int c) { return c ? fn(c) : zero(); }

static int infinite(float f, double d) {
  float inf = __builtin_inf(), neg = -1e300, big = (float)1e200;
  return (f < inf) + (neg < f) * 2 + (big == inf) * 4 + ((float)d == inf) * 8 + (inf > 3.4e38f) * 16;
}

static int nested(int k) {
  int most = ({ int half = fn(k) / 2; ({ half > 7 ? half : k; }); });
  int *pick = ({ int far = k > 5; ({ far ? &most : &k; }); });
  return *pick - ({ ({ k & 3; }); });
}

/* its value an object's name, read there: 7 is stored after */
static int kept(int *p) {
  return *p ? ({ int *h = p; { int z = 1; *h += z; } ({ int *o = h; int v; v = *o; *o = 7; v; }); }) : 3;
}

struct Node { int v; struct Node *row[2]; };
struct Hold { struct Node *at; };
static int through(struct Hold *h) { return (*h->at->row)->v * 10 + h->at->row[1]->row[0]->v; }

int main(void) {
  printf("%d %d %d %d\n", fn(2), zero(), lit(3, 4), conv(9, 4));
  printf("%d %d %d %d\n", when(0), when(5), infinite(1.5f, 1e39), nested(6));
  struct Node a = {1, {0, 0}}, b = {2, {&a, 0}}, c = {3, {&b, &b}};
  struct Hold h = {&c};
  int k = 4, z = 0;
  printf("%d %d %d\n", through(&h), kept(&k), kept(&z));
  printf("%d\n", k);
  return 0;
}
