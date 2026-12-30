/* own-part (doc/core/SPEC.md §15.20, item 13): nothing names asks(), but the declaration in its body gives far_off, which asked()
   calls, another symbol. c2r refuses such a name (its uses would reach the C name's symbol); with asks() dropped before the
   passes the call was printed, and with it cut from the text (§15.40) too. Arbace's own, EPL-1.0. */
/* c2r-refused: of the asm label far_other */
/* c2r-mutant: own-part-block */
/* c2r-mutant: reach-block */
/* c2r-mutant: label-block */
/* c2r-also: C2R_WHOLE own-part-block */
extern int far_off(int);
static inline int asks(void) { extern int far_off(int) __asm__("far_other"); return far_off(1); }
int asked(int x) { return far_off(x); }
