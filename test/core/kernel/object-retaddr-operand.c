/* The return address (doc/core/SPEC.md §15.36) an inline function's assembly names in an operand, the statement the C
   shim's: it would be the wrapper's, and no operation of the C's holds it (object-retaddr-inplace.c prints it as asm!); refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: below: asm, no C shim: it asks for __builtin_return_address in an asm statement's operand */
/* c2r-asm: shim */
/* c2r-mutant: ra-shim */
extern void note(void *from);
static inline __attribute__((always_inline)) void *below(void) { void *r; __asm__("mov %1, %0" : "=r"(r) : "r"(__builtin_return_address(0))); return r; }
void *asks(void) { void *p = below(); note(p); return p; }
