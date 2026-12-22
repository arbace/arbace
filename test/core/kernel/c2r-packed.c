/* K2's c2r, a struct aligned under its members (arbace.kernel.c2r; doc/core/SPEC.md §15.3): gcc's packed and aligned(2)
   members (strct-pack-2) as `#[repr(C, packed(2))]`, each field aligned at most 2, read and written by value and through a
   pointer (no reference to a packed field is made). Its run waits on rust-front's G12 (§15.5: packed(N)'s alignment), until
   then classed c2r-judge-gap. Arbace's own, EPL-1.0. */
#include <stdio.h>

struct P { short a __attribute__((aligned(2), packed)); short *ap[2] __attribute__((aligned(2), packed)); };
struct Q { char c; struct P p; };

int main(void) {
  short s1 = 1, s2 = 2;
  struct P pk, *pkp = &pk;
  struct Q q = { 'q', { 5, { &s2, &s1 } } };
  pkp->a = 3; pkp->ap[0] = &s1; pkp->ap[1] = &s2;
  *pkp->ap[1] += 40;
  printf("packed %d %d %d %d %d %d\n", (int) sizeof pk, (int) _Alignof (struct P), pk.a, *pk.ap[0], *pkp->ap[1], (int) sizeof q);
  printf("nested %c %d %d %d\n", q.c, q.p.a, *q.p.ap[0], *q.p.ap[1]);
  return 0;
}
