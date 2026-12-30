/* c-auto-tag-1227 (doc/core/SPEC.md §15.66): a structure, a union or an enumeration defined in an __auto_type object's initializer, as a macro has it that asserts inside sizeof
   while it computes; gcc takes them in any -std, C23's auto does not. Arbace's own, EPL-1.0. */
/* c2r-mutant: auto-tag */
/* the bytes of a crate: a lid, then jars of two bytes each; the crate's own definition says how heavy its lid may be */
#define CRATE(lid, jars) sizeof (struct { lid top; short jar[jars]; _Static_assert (_Alignof (lid) <= 8, "a lid too heavy"); })
#define LOAD(lid, jars, crates) ({ __auto_type load = CRATE (lid, jars) * (crates) + 3; load; })
unsigned long cart (unsigned long crates) { return LOAD (int, 5, crates); }
unsigned long train (unsigned long crates) { __auto_type v = LOAD (char, 2, crates + 1) * 10 + CRATE (long, 3); return v - crates; }
/* a structure of nothing but its assertion, on a number the macro is given: no bytes, however many pairs */
#define PAIRED(shoes) sizeof (struct { _Static_assert ((shoes) % 2 == 0, "an odd shoe"); })
unsigned long shoes (unsigned long pairs) { __auto_type v = pairs * PAIRED (6) + pairs / 3; return v ^ 1; }
int size (int n) { __auto_type v = sizeof (struct row { int a[3]; char b; }); struct row r = { { 1, n, 3 }, 4 }; return v + r.a[1] + r.b; }
int whole (int n) { __auto_type v = (union { int a; unsigned char b[4]; }) { n }; v.b[1] ^= 1; return v.a; }
int count (int n) { __auto_type v = (enum { ONE = 1, FOUR = 4 }) n; return v == FOUR ? ONE : v + FOUR; }
int inner (int n) { __auto_type v = ({ struct { int a, b; } s = { n, 6 }; s.a++; s.a * s.b; }); return v; }
long where (void) { __auto_type v = __builtin_offsetof (struct { long a; int b; }, b); return v; }
