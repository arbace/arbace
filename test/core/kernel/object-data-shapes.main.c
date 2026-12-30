/* object-data-shapes.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct z { u8 a : 3; u8 : 0; u8 b : 5; u16 c : 9; u16 : 0; u16 d : 4; u32 e : 20, f : 12; };
struct p3 { u8 x[3]; }; struct p7 { u8 x; u16 y; u32 z; } __attribute__((packed)); struct p12 { int a; u8 b; int c; }; struct p16 { void *p; u32 k; }; struct p24 { long a; u8 *p; _Bool b; }; union pu { u8 a[5]; u16 b; };
int a5i(int k);
int a6i(void);
int a7i(int i);
int a8i(void);
int a9i(int n);
int b1i(int v);
long b2i(int v);
int b3i(int i);
_Bool c4i(int n);
int c8i(void);
int c9i(void);
u64 a1v(struct z *p, int v);
struct z a2v(int v);
struct p3 b1v(struct p3 *p, struct p3 v);
struct p7 b2v(struct p7 *p, struct p7 v);
struct p12 b3v(struct p12 *p, int i);
struct p16 b4v(struct p16 *p, struct p16 *q);
long b5v(struct p24 *p, struct p24 v);
int b6v(union pu *p, union pu v);
int c1v(int i);
static int n; int tick(int k) { n = (n * 13 + k) % 1000003; return k; }
#define P(e) do { long r_ = (long)(e); printf(#e " %ld %d\n", r_, n); } while (0)
static void h(const void *p, int k) { for (int i = 0; i < k; i++) printf("%02x", ((u8 *)p)[i]); puts(""); }
int main(void)
{
 P(a5i(0)); P(a6i()); for (int i = 0; i < 4; i++) P(a7i(i)); P(a8i()); P(a9i(4)); P(b1i(-70000)); P(b1i(515)); P(b2i(-3)); P(b2i(21)); P(b3i(2)); P(c4i(9)); P(c4i(0)); P(c8i()); P(c9i());
 struct z z; memset(&z, 0x5a, sizeof z); for (int v = -3; v < 40; v += 14) { printf("%lx\n", a1v(&z, v)); h(&z, sizeof z); struct z y = a2v(v); h(&y, sizeof y); }
 struct p3 p3 = { { 1, 2, 3 } }, q3 = b1v(&p3, (struct p3){ { 4, 5, 6 } }); h(&p3, 3); h(&q3, 3);
 u8 b[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 }; struct p7 q7 = b2v((struct p7 *)(b + 1), (struct p7){ 9, 8, 7 }); h(b, 9); h(&q7, 7);
 struct p12 a[2] = { { 1, 2, 3 }, { 4, 5, 6 } }, r = b3v(a, 0); printf("%d %d %d %d\n", a[0].b, r.a, r.b, r.c);
 int i; struct p16 s, t = { &i, 5 }, w = b4v(&s, &t); printf("%d %d %d %d\n", s.p == &i, s.k, t.k, w.k + (w.p == &i));
 u8 c = 3; struct p24 v; printf("%ld ", b5v(&v, (struct p24){ 100, &c, 1 })); printf("%d\n", v.b); union pu u; printf("%d\n", b6v(&u, (union pu){ { 1, 2, 3, 4, 5 } }));
 for (i = 0; i < 3; i++) P(c1v(i));
 return 0;
}
