/* The order of the operands gcc's fold takes a mask, a shift or a volatile operand for (doc/c/SPEC.md §13.3, c-order-mask-1231): a mask or a shift by a constant
   under a conversion, `(g & 3) != (f () & 3)`, g signed and f () unsigned, is f's before g is read; a volatile variable, `(v & 28) == (f () & 28)`, `-v + f ()`,
   is read where another variable is; and where the text's order stays. Each row: the value, the calls in their order, and gcc's (15.2, -O0 and -O2 alike).
   The faults mask-order and volatile-order. Checks itself. Arbace's own. */
int printf (const char *, ...);
static volatile int vi; static volatile unsigned vu; static volatile long vl; static int g, n, bad;
static short h; static unsigned short us; static signed char c;
static void state (int k) { n = n * 10 + k; vi = 5 - 3 * n; vu = 7 + 9 * n; vl = 11 + 5 * n; g = 3 + 6 * n; h = 21 - 13 * n; us = 9 + 40 * n; c = 2 + 5 * n; }
static unsigned f (int k) { state (k); return 20 + k; }
static int e (int k) { state (k); return 33 - k; }
static short s (int k) { state (k); return 77 + k; }
static unsigned long x (int k) { state (k); return 41 + k; }
static void start (void) { n = 0; state (0); }
static void row (int r, long v, long want, int order) { if (v != want || n != order) { bad = 1; printf ("%d %ld %d\n", r, v, n); } start (); }
static void r0 (void) { unsigned v = (vu & 48) == (f (1) & 48); row (0, v, 1, 1); }
static void r1 (void) { int v = (g & 3) != (f (1) & 3); row (1, v, 0, 1); }
static void r2 (void) { int v = (vi & 12) == (f (1) & 12); row (2, v, 0, 1); }
static void r3 (void) { int v = (h & 15) != (f (1) & 15); row (3, v, 0, 1); }
static void r4 (void) { long v = (h & 15) + (x (1) & 15); row (4, v, 15, 1); }
static void r5 (void) { long v = (g & 15) ^ (x (1) & 15); row (5, v, 9, 1); }
static void r6 (void) { int v = (vi & 6) | (e (1) & 6); row (6, v, 2, 1); }
static void r7 (void) { int v = (c & 7) == (f (1) & 7); row (7, v, 0, 1); }
static void r8 (void) { int v = -vi + e (1); row (8, v, 30, 1); }
static void r9 (void) { int v = -vu + f (1); row (9, v, 5, 1); }
static void r10 (void) { long v = -vl + x (1); row (10, v, 26, 1); }
static void r11 (void) { int v = vu + 1 + f (1); row (11, v, 38, 1); }
static void r12 (void) { int v = 50 - (vi + e (1)); row (12, v, 16, 1); }
static void r13 (void) { int v = (vu + f (1)) ^ ~vi; row (13, v, -40, 1); }
static void r14 (void) { int v = (vi - e (1)) + (vu - f (2)); row (14, v, -33, 12); }
static void r15 (void) { unsigned v = (vu >> 2) ^ (f (1) >> 2); row (15, v, 1, 1); }
static void r16 (void) { int v = (h >> 2) ^ (s (1) >> 2); row (16, v, 17, 1); }
static void r17 (void) { int v = (g >> 1) == (s (1) >> 1); row (17, v, 0, 1); }
static void r18 (void) { int v = ((h & 12) >> 2) == ((s (1) & 12) >> 2); row (18, v, 0, 1); }
static void r19 (void) { long v = (long) (us >> 3) ^ (s (1) >> 3); row (19, v, 8, 1); }
static void r20 (void) { int v = (us >> 3) ^ (f (1) >> 3); row (20, v, 3, 1); }
static void r21 (void) { int v = (vu & 3u) + (vi & e (1)); row (21, v, 3, 1); }
static void r22 (void) { long v = (vl & 9) == (e (1) & 9); row (22, v, 1, 1); }
static void r23 (void) { int v = vi == vi + 0 * e (1); row (23, v, 1, 1); }
static void r24 (void) { int v = (vi & 28) == (e (1) & 24); row (24, v, 0, 1); }
static void r25 (void) { int v = (g | 3) != (f (1) | 3); row (25, v, 1, 1); }
static void r26 (void) { int v = (us >> 2) == ((s (1) >> 2) & 12); row (26, v, 0, 1); }
static void r27 (void) { int v = (us >> 2) + (short) (s (1) >> 2); row (27, v, 21, 1); }
static void r28 (void) { int v = us >> 4 == (unsigned short) f (1) >> 4; row (28, v, 0, 1); }
static void r29 (void) { int v = (us >> 3 & 6) == (f (1) >> 2 & 6); row (29, v, 0, 1); }
static void r30 (void) { long v = (us >> 3) + (long) ((unsigned short) s (1) >> 3); row (30, v, 10, 1); }
static void r31 (void) { int v = (c >> 1) == ((signed char) e (1) >> 1); row (31, v, 0, 1); }
static void r32 (void) { int v = (g >> 2 & 3) != (f (1) >> 2 & 3); row (32, v, 1, 1); }
static void r33 (void) { long v = (long) g ^ (long) e (1); row (33, v, 41, 1); }
static void r34 (void) { long v = (long) g ^ ({ (long) e (1); }); row (34, v, 41, 1); }
static void r35 (void) { long v = ({ (long) g; }) ^ (long) e (1); row (35, v, 41, 1); }
static void r36 (void) { long v = (1 ? (long) g : 0) ^ (long) e (1); row (36, v, 41, 1); }
static void r37 (void) { long v = ({ (long) g; }) | (long) e (1); row (37, v, 41, 1); }
static void r38 (void) { long v = ({ (long) g; }) & (long) e (1); row (38, v, 0, 1); }
static void r39 (void) { long v = (long) g & ({ (long) e (1); }); row (39, v, 0, 1); }
static void r40 (void) { long v = (long) g & (long) e (1); row (40, v, 0, 1); }
int main (void)
{
  start ();
  r0 (); r1 (); r2 (); r3 (); r4 (); r5 (); r6 (); r7 (); r8 (); r9 (); r10 (); r11 (); r12 (); r13 (); r14 (); r15 (); r16 (); r17 (); r18 (); r19 (); r20 (); r21 (); r22 (); r23 (); r24 (); r25 (); r26 (); r27 (); r28 (); r29 (); r30 (); r31 (); r32 (); r33 (); r34 (); r35 (); r36 (); r37 (); r38 (); r39 (); r40 ();
  return bad;
}
