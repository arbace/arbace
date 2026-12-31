/* Our own writing: the caller of hosted-rounded.c. */
#include <stdio.h>
#include <string.h>
typedef long double L; extern float f1, f2, f3, f4, f5, g1, g2, g3, g4, g5, g6, list[3]; extern const float f6; extern struct { float a, b; } st; extern double e1, e2, e3, d1, d2, d3, d4, d5, d6, d7, h1, h2; extern _Bool b1; extern int i1; extern unsigned long u1; extern long n1; extern L l1, l2, l3, l4, l5; extern _Complex float cf; extern _Complex double cd; double run1(void); float run2(void), run3(void);
#define F(x) do { float v = x; unsigned u; memcpy(&u, &v, 4); printf(#x " %08x\n", u); } while (0)
#define D(x) do { double v = x; unsigned long u; memcpy(&u, &v, 8); printf(#x " %016lx\n", u); } while (0)
#define Q(x) do { L v = x; unsigned long u[2] = { 0, 0 }; memcpy(u, &v, sizeof (L) == 16 && __LDBL_MANT_DIG__ == 64 ? 10 : 16); printf(#x " %016lx %016lx\n", u[0], u[1]); } while (0)
extern float a1, a2, a3, a4, a5, a6, a7, a8, m1, m2, m3; extern double c1, c2, c3, c4, c5, c6, c7, c8, m4; extern struct { char c; float f; double d; } both;
extern L w1, w2, w3, w4, w5, w6, w7; extern __int128 b_1, b_2, b_3, b_4; extern unsigned __int128 b_5, b_6; L run4(void); __int128 run5(void);
#define W(x) do { unsigned __int128 v = x; printf(#x " %016lx%016lx\n", (long) (v >> 64), (long) v); } while (0)
int main(void) { F(f1); F(f2); F(f3); F(f4); F(f5); F(f6); F(st.a); F(st.b); F(list[0]); F(list[1]); F(list[2]); D(e1); D(e2); D(e3); D(d1); D(d2); D(d3); D(d4); D(d5); D(d6); D(d7); F(g1); F(g2); F(g3); F(g4); F(g5); F(g6); D(h1); D(h2); printf("%d %d %lu %ld\n", b1, i1, u1, n1); Q(l1); Q(l2); Q(l3); Q(l4); Q(l5); F(__real__ cf); D(__real__ cd); D(run1()); F(run2()); F(run3());
  F(a1); F(a2); F(a3); F(a4); F(a5); F(a6); F(a7); F(a8); D(c1); D(c2); D(c3); D(c4); D(c5); D(c6); D(c7); D(c8);
  Q(w1); Q(w2); Q(w3); Q(w4); Q(w5); Q(w6); Q(w7); Q(run4()); W(b_1); W(b_2); W(b_3); W(b_4); W(b_5); W(b_6); W(run5());
  F(both.f); D(both.d); F(m1); F(m2); F(m3); D(m4); return 0; }
