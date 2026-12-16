/* K2's c2r, bit-fields (arbace.kernel.c2r; doc/core/SPEC.md §15.3): each run of bit-fields a [u8; N] at the checker's byte
   offset, pads for the gaps, repr(C, align(A)) where the declared types align the struct, pure accessors S_get_f and S_set_f.
   The run checks each field's effect against ci's: a write read back, a value wrapping at the field's width, a signed field
   sign-extended, the neighbours untouched by a write, a struct copied then changed (the copy keeps its bits), fields across a
   byte boundary and a storage unit, unnamed bit-fields (`:0` and a padding width), ordinary members between runs, a field of
   gcc's 40-bit type in the uses CR4b allows, compound assignments and ++ as values, a static's constant initializer, a
   runtime initializer, a write through a pointer. Arbace's own, EPL-1.0. */
#include <stdio.h>

struct flags { unsigned a : 3; int b : 5; unsigned c : 1; int d : 7; };   /* one run: 16 bits of a 4-byte unit */
struct mixed { char tag; unsigned x : 4; unsigned y : 12; short s; int z : 20; int w : 12; long tail; };
struct lone { unsigned a : 3; };                                            /* a byte of bits, aligned as unsigned */
struct gaps { unsigned a : 4; unsigned : 4; unsigned b : 4; int : 0; unsigned c : 5; };
struct wide { unsigned lo : 3; unsigned long w : 40; unsigned hi : 5; };

static struct flags table = { 5, -3, 1, 63 };
static int calls;

static void show(const char *n, struct flags f) {
  printf("%s a %u b %d c %u d %d\n", n, f.a, f.b, f.c, f.d);
}

static void poke(struct flags *p, int v) { p->b = v; p->d += v; calls++; }

int main(int argc, char **argv) {
  struct flags f = { 0, 0, 0, 0 };
  f.a = 6; show("write", f);
  f.a = 13; show("wrap", f);                              /* 13 & 7 = 5, the others untouched */
  f.b = 15; f.b++; show("signed", f);                     /* 16 in 5 bits: -16 */
  f.d = -64; f.c = 1; show("neighbours", f);
  struct flags g = f;
  g.a = 1; g.d = 3; show("copy", g); show("orig", f);
  int v = (f.b += 3);                                     /* -13 */
  int w = (f.a = 9);                                      /* the field's value after the store: 1 */
  int u = f.a++;                                          /* 1, then 2 */
  int t = ++f.d;                                          /* -63 */
  printf("values %d %d %d %d a %u d %d\n", v, w, u, t, f.a, f.d);
  show("static", table);
  table.c = 0; table.a += 7; show("static2", table);
  poke(&table, argc + 4);                                 /* through a pointer: b 5, d 63 + 5 wraps to -60 */
  show("poked", table);
  struct flags r = { argc, argc - 2, argc, argc * 100 };  /* a runtime initializer */
  show("runtime", r);

  struct mixed m = { 'q', 9, 4000, -2, -300000, 2047, 77 };
  printf("mixed %c %u %u %d %d %d %ld size %zu\n", m.tag, m.x, m.y, m.s, m.z, m.w, m.tail, sizeof m);
  m.y = 4096 + 5; m.z = 524288; m.w--;                    /* 5; -524288; 2046 */
  printf("mixed2 %c %u %u %d %d %d %ld\n", m.tag, m.x, m.y, m.s, m.z, m.w, m.tail);

  struct lone l = { 7 };
  l.a += 2;
  printf("lone %u size %zu\n", l.a, sizeof l);

  struct gaps q = { 15, 9, 31 };
  q.b ^= 5;
  printf("gaps %u %u %u size %zu\n", q.a, q.b, q.c, sizeof q);

  struct wide x = { 5, 0xffffffffffUL, 17 };
  x.w += 3; x.lo++; x.hi = x.hi * 3;
  printf("wide %lu %u %u size %zu\n", (unsigned long)x.w, x.lo, x.hi, sizeof x);
  printf("calls %d\n", calls);
  return f.a == 2 ? 0 : 1;
}
