/* object-asm-read-number.c's rule for aarch64 (doc/core/SPEC.md §15.32; c2r-constraints-1230): an output without `&` is `out` where an input that gcc may have
   as a number is read after it is written. The text alone. Arbace's own. */
/* c2r-mutant: asm-read-number */
/* c2r-text: asm!("mov {o0:x}, 1", "add {o0:x}, {o0:x}, {o1:x}", o0 = out(reg) */
/* c2r-text: asm!("add {o0:x}, {o1:x}, 2", "add {o0:x}, {o0:x}, 1", o0 = lateout(reg) */
/* c2r-text: asm!("mov {o0:x}, 3", "add {o0:x}, {o0:x}, {o1:x}", o0 = lateout(reg) */
static inline __attribute__((always_inline)) unsigned long any(unsigned long i) { unsigned long o; asm("mov %0, 1\n\tadd %0, %0, %1" : "=r" (o) : "rI" (i)); return o; }
unsigned long any_41(void) { return any(41); }
unsigned long first(unsigned long v) { unsigned long o; asm("add %0, %1, 2\n\tadd %0, %0, 1" : "=r" (o) : "rZ" (v)); return o; }
unsigned long behind(unsigned long v) { unsigned long o; asm("mov %0, 3\n\tadd %0, %0, %1" : "=r" (o) : "r" (v)); return o; }
