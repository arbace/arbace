/* Signed types and pointers that wrap, as the kernel's flags have them: gcc regroups a signed difference as an unsigned one, and calls in the order it
   then has (doc/c/SPEC.md §13.3). A conversion between the two minus signs keeps the text's. Judged with object-order-wraps.main.c. Arbace's own,
   EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-mutant: order-model */
extern int s (int k);
extern int g;
int w0 (void) { return s (1) - (s (2) - s (3)); }
int w1 (void) { return s (1) - (s (2) + 1 - s (3)); }
int w2 (void) { return (s (1) - s (2)) * -4; }
long w3 (void) { return (long) s (1) - ((long) s (2) - s (3)); }
int w4 (void) { return g - (s (2) - 3 * g); }
int w5 (void) { return s (1) - (int) (long) (s (2) - s (3)); }
long w6 (void) { return s (1) - (long) (s (2) - s (3)); }
unsigned w7 (void) { return s (1) - (s (2) - (unsigned) s (3)); }
int w8 (void) { return s (1) == (s (2) || 1); }
/* a complement: into an operand that takes it, a constant beside it; else about the whole */
int w9 (void) { return ~((s (1) ^ (9 + s (4))) - (s (2) + g)); }
int w10 (void) { return ~((s (1) ^ 9) - (s (3) + 2)); }
int w11 (void) { return ~(s (1) - (s (3) + 2)); }
int w12 (void) { return ~((s (1) - s (4)) - (s (3) + 2)); }
int w13 (void) { return ~((s (1) - s (3)) + s (4) + 2); }
unsigned w14 (void) { return ~((unsigned) (s (1) ^ 9) - (unsigned) s (3)); }
