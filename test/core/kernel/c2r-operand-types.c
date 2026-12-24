/* The C type of an operand, not the Rust one it came with (c2r-silent-1224): __builtin_expect's result is a long whatever its
   first argument is; a u8 string's elements are unsigned char; and `T a[1];` at a structure's end is reached past its one
   element, as gcc takes it for a flexible array. And `arr[f ()] = g`: g is read at the store, after f; a static _Bool of an
   address is 1; a compound literal nothing uses is evaluated. The run must equal ci's and gcc 15.2's; the raiser's faults expect-type, u8-char,
   trailing-one and store-read make each wrong again. */
#include <stdio.h>
#include <stdlib.h>
#define likely(x) __builtin_expect(!!(x), 1)
static int below(unsigned x) { return __builtin_expect(x, 1) - 5 < 0; }
static long shifted(unsigned x, int n) { return __builtin_expect(x, 1) << n; }
static int minus(unsigned x) { return -__builtin_expect(x, 1) < 0; }
static int whole(double x) { return __builtin_expect(x, 1) == 1; }
static int half(float f) { if (__builtin_expect(f, 0)) return 1; return 0; }
static int tested(int x, int *p) { if (likely(x > 3)) return 1; if (likely(p) && likely(!x)) return 2; return likely(x) ? 3 : 4; }
static int at(int i) { return u8"\xc3\xa9"[i]; }
static int first(void) { const unsigned char *p = u8"\xff"; return p[0] + (*u8"\xfe" == 0xfe) + "\xff"[0]; }
static int pick(int i) { return (i ? u8"\xfd" : u8"a")[0]; }
struct t { int n; int a[1]; };
struct k { int n; struct { char c; short a[1]; } in; };
static int sum(struct t *p, int n) { int r = 0; for (int i = 0; i < n; i++) r += p->a[i]; return r + p->a[2]; }
static void put(struct k *k, int n) { for (int i = 0; i < n; i++) k->in.a[i] = i * 5; }
static int g, arr[3];
static int seven(void) { g = 7; return 1; }
static int late(void) { g = 1; arr[seven()] = g; g = 1; *(arr + seven() + 1) = g; return arr[1] * 10 + arr[2]; }
static int early(void) { int l = 2; g = 1; arr[seven()] = l; return arr[1]; }
static _Bool of_object = &g, of_null = (int *)0;
static int one(int i) { int l[1] = { 7 }; struct t s = { 1, { 8 } }; return l[i] + s.a[i]; }
int main(void) {
  int z = 0;
  printf("%d %ld %d %d %d %d\n", below(2), shifted(5, 33), minus(3), whole(1.5), half(0.5f), half(2));
  printf("%d %d %d %d\n", tested(5, 0), tested(0, &z), tested(2, 0), tested(0, 0));
  printf("%d %d %d %d %d\n", at(0), at(1), first(), pick(1), pick(0));
  struct t *p = malloc(40);
  struct k *k = malloc(40);
  if (!p || !k) return 1;
  for (int i = 0; i < 6; i++) p->a[i] = i + 1;
  put(k, 6);
  int *e = &p->a[5];
  printf("%d %d %d %d\n", sum(p, 6), *e, k->in.a[5], one(0));
  printf("%d %d %d%d\n", late(), early(), of_object, of_null);
  (struct t){z++, {z++}};
  (int[]){z++, 2};
  printf("%d\n", z);
  return 0;
}
