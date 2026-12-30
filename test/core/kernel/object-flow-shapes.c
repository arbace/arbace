/* ways through a function, one small function each, as gcc 15.2 has them: a label and a case inside `if (0)`, a goto and a break out of a
   statement expression, a loop in a switch, ranges, cases of a narrow, a wide and an unsigned type, names hidden block in block, arms that end
   in a call that never returns, conditions of one answer that do something first, a string as a truth.
   Written to find a fault, none found (krev-1226). Judged against gcc's object of this file,
   linked with object-flow-shapes.main.c. Arbace's own, EPL-1.0. */
typedef unsigned char u8; typedef unsigned int u32;
extern int tick(int); extern void die(int) __attribute__((noreturn));
int a1f(int k) { switch (k) { case 1: return 10; if (0) { case 2: k += 5; } k += 100; break; default: k = -1; } return k; }
int a2f(int k) { if (k > 3) goto in; k += 1; if (0) { in: k += 50; } return k; }
int a3f(int k) { if ((tick(1), 0)) k = 9; return k; }
int a4f(int k) { while ((tick(2), 0)) k++; do { k += tick(3); } while ((tick(4), 0)); return k; }
int b4f(int k) { int a = k, *p = &a; { int a = *p + 1; { int a = *p * 10; k = a; } k += a; } return k; }
int b5f(int k) { static int n = 5; { static int n = 50; n += k; k = n; } n += k; return n; }
int b6f(int k) { extern int glob; int r = glob; { int glob = 3; r += glob; { extern int glob; r += glob * k; } } return r; }
int glob = 7;
int b7f(int n) { int s = 0; for (int i = 0, j = n; i < j; i++, j--) { if (i == 2) continue; s += i * j; if (s > 40) break; } return s; }
int b8f(int n) { int c = 0; switch (n) for (;;) { case 0: c++; case 1: c += 10; case 2: c += 100; if (c > 300) return c; } return -1; }
int b9f(int n) { int r = 0; again: switch (n) { case 1 ... 3: r += n; n++; goto again; case 4: r += 1000; default: r++; } return r; }
int c1f(u8 n) { switch ((signed char)n) { case -1: return 1; case 127: return 2; case (signed char)0x80: return 3; } return 0; }
int c2f(long n) { switch (n) { case 0x100000000L: return 1; case 0: return 2; case -1U: return 3; case -1: return 4; } return 0; }
int c3f(u32 n) { switch (n) { case -1: return 1; case 5: return 2; } return 0; }
int c6f(int n) { return ({ if (n) goto o; 5; }) + 1; o: return 99; }
int c7f(int n) { for (;;) { n += ({ if (n > 10) break; 3; }); } return n; }
static int d0(int a) { if (a > 5) { tick(1); die(a); } else if (a == 4) return 40; else die(9); return 7; }
int d1(int a) { if (a) { if (__builtin_constant_p(a)) return 3; return d0(4) + a; } return d0(4); }
static inline int d2i(int n, int m) { switch (n) { case 1: return m; case 2: m++; break; case 3: { m += 5; goto out; } default: die(1); } m += 100; out: return m; }
int d2(int a) { return d2i(1, a) + d2i(2, a) * 10 + d2i(3, a) * 1000; }
static inline int d3i(int n) { int r = 0; if (n) { r = 1; goto end; } else { r = 2; } r += 10; end: return r; }
int d3(void) { return d3i(0) * 100 + d3i(1); }
static inline int d4i(int f, int x) { while (1) { if (f) break; x++; if (x > 7) return x; continue; } if (f == 2) x *= 2; return x; }
int d4(int x) { return d4i(0, x) + d4i(1, x) * 10 + d4i(2, x) * 100; }
int d5(int x) { return ((tick(2) && 0) ? 1 : x) + ((tick(3), 0) && tick(4)) + ((tick(5) && 0) && tick(6)) + (!"a") + ("b" ? 10 : 20) + ((long)"" == 0); }
int d6(int x) { if (tick(0) && 0) return 5; if ("s" && x) x++; while (tick(0) && 0) x = 9; if ((tick(7) || 1) && x > 2) x += 2; return x; }
