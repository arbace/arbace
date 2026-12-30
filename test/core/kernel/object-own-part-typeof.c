/* own-part (doc/core/SPEC.md §15.20, item 13): as object-own-part-label.c, the declaration that gives far_off another symbol written
   with `typeof` of its own name, which the checker enters as a block's variable of function type. Arbace's own, EPL-1.0. */
/* c2r-refused: of the asm label far_other */
/* c2r-mutant: block-typeof */
/* c2r-also: C2R_WHOLE block-typeof */
extern int far_off(int);
static inline int asks(void) { extern __typeof__(far_off) far_off __asm__("far_other"); return far_off(1); }
int asked(int x) { return far_off(x); }
