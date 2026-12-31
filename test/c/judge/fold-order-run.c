/* The order of the operands where gcc's fold rewrites a sign, a complement, a mask or a conditional (doc/c/SPEC.md §13.3): a complement beside `^`, a sign
   that goes into a difference, the sign of a sum of two differences, `x & -b`, a _Bool beside a _Bool, a conditional whose arm has the other operand, a comparison's too, two masks
   compared; and where it stays. Each row: the value, the calls in their order, and gcc's (15.2 and 16.2, -O0 and -O2 alike). Checks itself. Arbace's own, EPL-1.0. */
int printf (const char *, ...);
static int i, m[40], *p, *q, n, bad;
static unsigned u; static short h; static unsigned long w; static _Bool t;
static void state (int k) { n = n * 10 + k; i = 5 - 3 * n; u = 7 + 9 * n; h = 11 - 4 * n; w = 3 + 6 * n; t = !n; p = m + 9 + n % 7; q = m + 30 - n % 5; }
static unsigned f (int k) { state (k); return 20 + k; }
static int e (int k) { state (k); return 33 - k; }
static unsigned long x (int k) { state (k); return 41 + k; }
static _Bool b (int k) { state (k); return 0; }
static void start (void) { n = 0; state (0); }
static void row (int r, long v, long want, int order) { if (v != want || n != order) { bad = 1; printf ("%d: %ld %d, not %ld %d\n", r, v, n, want, order); } start (); }
static void r0 (void) { unsigned v = (u + f (1)) ^ ~i; row (0, v, 4294967256, 1); }
static void r1 (void) { unsigned v = ~h ^ (u - f (1)); row (1, v, 15, 1); }
static void r2 (void) { unsigned v = ~h ^ f (1); row (2, v, 4294967265, 1); }
static void r3 (void) { unsigned v = (u - f (1)) ^ ~e (2); row (3, v, 18, 12); }
static void r4 (void) { unsigned v = e (1) - -(unsigned) ~i; row (4, v, 29, 1); }
static void r5 (void) { unsigned v = (u ^ f (1)) + -(unsigned) ~e (2); row (5, v, 37, 12); }
static void r6 (void) { int v = ~f (1) ^ (w - x (2)); row (6, v, 52, 12); }
static void r7 (void) { unsigned v = ~f (1) ^ (unsigned) (w - x (2)); row (7, v, 4294967242, 12); }
static void r8 (void) { int v = (i + e (1)) ^ ~(i + 1); row (8, v, -34, 1); }
static void r9 (void) { unsigned v = (u + f (1)) ^ ~(h - 3); row (9, v, 4294967262, 1); }
static void r10 (void) { long v = (w - i) * -x (1); row (10, v, -294, 1); }
static void r11 (void) { long v = -(w ^ x (1)) * (w - i); row (11, v, -245, 1); }
static void r12 (void) { int v = (u - i) * -e (1); row (12, v, -448, 1); }
static void r13 (void) { long v = (w - x (1)) * -w; row (13, v, 351, 1); }
static void r14 (void) { int v = (i ^ h) * -e (1); row (14, v, -448, 1); }
static void r15 (void) { long v = -((w - i) + (x (1) - x (2))); row (15, v, 3, 21); }
static void r16 (void) { unsigned v = -((u - i) + (f (1) - u)); row (16, v, 4294967280, 1); }
static void r17 (void) { long v = -((x (1) - w) + (w - i)); row (17, v, -37, 1); }
static void r18 (void) { long v = -((x (1) - w) + (x (2) - w)); row (18, v, -67, 21); }
static void r19 (void) { long v = (w - i) - (x (1) - x (2)); row (19, v, -1, 21); }
static void r20 (void) { unsigned v = f (1) & -t; row (20, v, 21, 1); }
static void r21 (void) { unsigned v = (u ^ f (1)) & -(i & 1); row (21, v, 5, 1); }
static void r22 (void) { unsigned long v = x (1) & -(w >> 1 & 1); row (22, v, 42, 1); }
static void r23 (void) { int v = e (1) & (int) -(long) t; row (23, v, 32, 1); }
static void r24 (void) { unsigned v = u & -(e (1) & 1); row (24, v, 0, 1); }
static void r25 (void) { unsigned v = f (1) & (unsigned char) -t; row (25, v, 0, 1); }
static void r26 (void) { int v = t | b (1); row (26, v, 0, 1); }
static void r27 (void) { unsigned v = t | (unsigned) b (1); row (27, v, 0, 1); }
static void r28 (void) { unsigned v = t & (unsigned) b (1); row (28, v, 0, 1); }
static void r29 (void) { int v = t & b (1); row (29, v, 0, 1); }
static void r30 (void) { unsigned v = (unsigned) t & (u < f (1)); row (30, v, 1, 1); }
static void r31 (void) { int v = i - (f (1) ? i + h : i); row (31, v, -7, 1); }
static void r32 (void) { long v = p - (f (1) ? p + i : p); row (32, v, -2, 1); }
static void r33 (void) { long v = p - (f (1) ? p : m); row (33, v, -1, 1); }
static void r34 (void) { int v = p + i < (f (1) ? p : q); row (34, v, 0, 1); }
static void r35 (void) { int v = p + i < p + e (1); row (35, v, 1, 1); }
static void r36 (void) { int v = p + h * i >= (f (3) ? q : p); row (36, v, 1, 3); }
static void r37 (void) { int v = i - (f (1) ? i : h); row (37, v, 0, 1); }
static void r38 (void) { int v = i < (f (2) ? w : i); row (38, v, 0, 2); }
static void r39 (void) { int v = (b (1) ? e (2) : i) != i; row (39, v, 0, 1); }
static void r40 (void) { int v = h < (e (3) ? u : h); row (40, v, 0, 3); }
static void r41 (void) { int v = h + 1 > (e (1) ? h + 1 : u); row (41, v, 0, 1); }
static void r42 (void) { int v = (i & 1) == (e (1) & 1); row (42, v, 1, 1); }
static void r43 (void) { int v = (u & 1) != (f (1) & 1); row (43, v, 1, 1); }
static void r44 (void) { int v = (h & 4) == (e (1) & 4); row (44, v, 1, 1); }
static void r45 (void) { int v = (w & 2) == (x (1) & 2); row (45, v, 0, 1); }
static void r46 (void) { int v = (i & u) == (i & f (1)); row (46, v, 1, 1); }
static void r47 (void) { int v = (e (1) & 1) != (i & 1); row (47, v, 0, 1); }
static void r48 (void) { int v = (i & 1) <= (e (1) & 1); row (48, v, 0, 1); }
static void r49 (void) { int v = (i & 3) == (e (1) & 1); row (49, v, 0, 1); }
static void r50 (void) { int v = (e (1) & 1) + ((h & 4) == (e (2) & 4)); row (50, v, 1, 12); }
int main (void) {
  start ();
  r0 (); r1 (); r2 (); r3 (); r4 (); r5 (); r6 (); r7 (); r8 (); r9 (); r10 (); r11 (); r12 (); r13 (); r14 (); r15 (); r16 (); r17 ();
  r18 (); r19 (); r20 (); r21 (); r22 (); r23 (); r24 (); r25 (); r26 (); r27 (); r28 (); r29 (); r30 (); r31 (); r32 (); r33 (); r34 (); r35 ();
  r36 (); r37 (); r38 (); r39 (); r40 (); r41 ();
  r42 (); r43 (); r44 (); r45 (); r46 (); r47 (); r48 (); r49 (); r50 ();
  return bad;
}
