/* A pointer made of an integer and an index beside it, each with an effect: gcc adds the two as integers, the index first; a pointer that a call or a
   void * gives keeps its place, and so does one a ?: gives. By arbace.c.order (doc/c/SPEC.md §13.3), as ci has it (test/c/judge/cast-sum-run.c). Judged
   with object-order-cast.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: order-model */
typedef struct { int a, b; } two;
extern unsigned long f (int); extern long g (int); extern int i (int); extern int *h (int); extern void *v (int); extern long one;
int *c0 (void) { return (int *) f (1) + g (2); }
int c1 (void) { return ((int *) f (1))[g (2)]; }
int *c2 (void) { return &((int *) f (1))[i (2)]; }
char *c3 (void) { return (char *) f (1) + i (2); }
int *c4 (void) { return g (2) + (int *) f (1); }
int *c5 (void) { return (int *) (f (1) + 8) + g (2); }
int *c6 (void) { return (int *) (void *) f (1) + g (2); }
int *c7 (void) { return &((two *) f (1))[g (2)].b; }
int *c8 (void) { return (int *) f (1) + 1 + g (2); }
int *c9 (void) { return (int *) f (1) - (g (2) - 3); }
int *c10 (void) { return h (1) + g (2); }
int *c11 (void) { return g (2) + h (1); }
int *c12 (void) { return (int *) v (1) + g (2); }
int *c13 (void) { return (int *) f (1) - g (2); }
int *c14 (void) { return (int *) (one ? f (1) : 0) + g (2); }
int *c15 (void) { return (int *) (f (1) + g (2) * 4); }
/* made of an integer that holds a pointer whole: that pointer, which keeps its place */
int c16 (void) { return ((int *) (unsigned long) h (1))[g (2)]; }
int *c17 (void) { return (int *) (long) h (1) + g (2); }
int *c18 (void) { return (int *) ((unsigned long) h (1) + 4) + g (2); }
