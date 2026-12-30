/* Our own writing. */
#include <stdio.h>
typedef unsigned long ul; typedef unsigned char u8;
struct one { u8 a; }; struct three { u8 a[3]; }; struct bits { int lo : 5; unsigned hi : 20; }; struct eight { int a; short b; u8 c; };
struct twelve { ul a; int b; }; struct sixteen { ul a, b; }; struct big { ul a[3]; u8 z; }; struct none { };
struct even { ul a, b; } __attribute__((aligned(16))); union both { ul w; u8 b[8]; }; struct wide { __int128 v; };
struct one their_one(struct one x, int k) { x.a ^= k; return x; } struct three their_three(struct three x) { x.a[1] += 7; return x; }
struct twelve their_twelve(int k, struct twelve x) { x.a = x.a * 10 + k; x.b -= k; return x; }
struct sixteen their_sixteen(struct sixteen x, struct sixteen y) { return (struct sixteen) { x.a * 2 + y.a, x.b * 3 + y.b }; }
struct big their_big(struct big x, ul k) { x.a[0] += k; x.z += 2; return x; }
ul late(int, int, int, int, int, struct sixteen, int, int, struct even, int);
ul their_late(int a, int b, int c, int d, int e, struct sixteen p, int f, int h, struct even q, int g) { return late(g, f, e, d, c, p, b, h, q, a) * 100 + 12 * h + a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * p.a + 7 * p.b + 8 * f + 9 * q.a + 10 * q.b + 11 * g; }
static struct sixteen way(struct eight x, struct big y) { return (struct sixteen) { x.a + x.b + x.c, y.a[0] + 2 * y.a[1] + 3 * y.a[2] + y.z }; } struct sixteen (*their_way)(struct eight, struct big) = way;
struct one one(struct one, int); struct three three(struct three); struct bits bits(struct bits); struct eight eight(short, struct eight); struct twelve twelve(struct twelve, int);
struct sixteen sixteen(struct sixteen, struct sixteen), through(struct eight, struct big), pick(int, struct sixteen, struct sixteen); struct big big(struct big, ul); ul call_late(ul), stays(struct big *), turn(struct twelve *);
int empty(struct none, int, struct none); union both both(union both); struct wide wider(int, struct wide);
struct tail { unsigned a : 3; } __attribute__((aligned(16))); struct longs { long a; } __attribute__((aligned(16))); struct front { int : 32; int : 32; long b; };
struct pk { char c; short s; } __attribute__((packed)); struct p3 { unsigned short a; u8 b; } __attribute__((packed)); struct arr3 { struct p3 t[4]; };
struct tail their_tail(int a, struct tail h, int b) { h.a ^= a + b; return h; } struct arr3 their_arr3(struct arr3 p, struct pk q, int b) { p.t[3].b = b + q.c; return p; }
struct tail tail(int, struct tail, int); long full(int, int, int, int, int, struct longs, int, struct longs); struct front front(int, struct front, int); struct arr3 arr3(struct arr3, struct pk, int);
int main(void) {
  struct one o = one((struct one) { 250 }, 9); struct three t = three((struct three) { { 1, 2, 3 } }); printf("%d %d %d %d\n", o.a, t.a[0], t.a[1], t.a[2]);
  struct bits b = bits((struct bits) { -2, 1000 }); struct eight e = eight(-5, (struct eight) { 7, 8, 9 }); printf("%d %d %d %d %d\n", b.lo, b.hi, e.a, e.b, e.c);
  struct twelve w = twelve((struct twelve) { 1ul << 40, 3 }, 4); struct sixteen s = sixteen((struct sixteen) { 100, 200 }, (struct sixteen) { 3, 5 }); printf("%lx %d %lu %lu\n", w.a, w.b, s.a, s.b);
  struct big g = { { 1, 2, 3 }, 4 }, h = big(g, 10); printf("%lu %lu %lu %d %lu\n", h.a[0], h.a[1], h.a[2], h.z, g.a[2]); printf("%lu\n", call_late(1000));
  s = through((struct eight) { 1, 2, 3 }, g); printf("%lu %lu\n", s.a, s.b); printf("%d %lx\n", empty((struct none) { }, 6, (struct none) { }), both((union both) { 0x1122334455667788 }).w);
#ifndef __aarch64__ /* (there the place comes back in no register) */
  struct big *(*at)(struct big *, struct big, ul) = (void *) big; printf("%d\n", at(&h, g, 1) == &h);
#endif
  struct wide v = wider(-1, (struct wide) { (__int128) 1 << 64 }); printf("%lx %lx\n", (ul) (v.v >> 64), (ul) v.v); printf("%lu\n", stays(&g)); w = (struct twelve) { 5, 6 }; ul r = turn(&w); printf("%d %d\n", r == 56 || r == 57, w.b);
  s = pick(0, (struct sixteen) { 1, 2 }, (struct sixteen) { 3, 4 }); printf("%lu %lu\n", s.a, s.b); s = pick(1, (struct sixteen) { 1, 2 }, (struct sixteen) { 3, 4 }); printf("%lu %lu\n", s.a, s.b);
  struct longs l = { 7 }, m = { 9 }; struct front f = { 11 }; struct arr3 z = { { { 1, 2 }, { 3, 4 }, { 500, 6 }, { 7, 8 } } }; struct pk y = { 5, -30 };
  z = arr3(z, y, 4); printf("%d %ld %ld %d %d %d\n", tail(1, (struct tail) { 2 }, 4).a, full(1, 2, 3, 4, 5, l, 6, m), front(3, f, 2).b, z.t[1].b, z.t[2].a, z.t[3].b);
}
