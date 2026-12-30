/* object-order-wraps.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int g; static int n;
int s (int k) { n = n * 10 + k; g += k; return k; }
extern int w0 (void), w1 (void), w2 (void), w4 (void), w5 (void), w8 (void), w9 (void), w10 (void), w11 (void), w12 (void), w13 (void);
extern long w3 (void), w6 (void);
extern unsigned w7 (void), w14 (void);
#define ROW(i) do { g = 1; n = 0; long v = w##i (); printf ("%d: %ld %d\n", i, v, n); } while (0)
int main (void) { ROW (0); ROW (1); ROW (2); ROW (3); ROW (4); ROW (5); ROW (6); ROW (7); ROW (8);
	ROW (9); ROW (10); ROW (11); ROW (12); ROW (13); ROW (14); return 0; }
