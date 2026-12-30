/* What c2r refuses by name of asm statements, register variables and file-scope asm, a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: the global register variable sp of a type that is not the register's width */
/* c2r-refused: the global register variable held of the register r15, which rustc allocates */
/* c2r-refused: the global register variable held in another use than its value read */
/* c2r-refused: the function outside with a parameter that is an asm immediate, external or its address taken */
/* c2r-refused: a call of immediate, its argument 0 an asm immediate, not a constant here */
/* c2r-refused: a file-scope asm statement with operands */
/* c2r-printed: immediate */
register int sp __asm__("rsp");
register unsigned long held __asm__("r15");
int narrow(void) { return sp; }
unsigned long reads(void) { return held; }
void writes(unsigned long x) { held = x; }
void outside(int x) { __asm__("# %0" : : "i"(x)); }
static inline __attribute__((__always_inline__)) int immediate(const int k) { int r; __asm__("movl %1, %0" : "=r"(r) : "i"(k)); return r; }
int gives(int x) { return immediate(x ? 1 : 1); }
__asm__("# %0" : : "i"(3));
