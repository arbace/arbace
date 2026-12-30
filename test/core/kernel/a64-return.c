/* Carriage returns in an asm text for aarch64 (doc/core/SPEC.md §15.32), as object-asm-return.c has them for x86-64: beside a line's end nothing, within a line refused by name. A tide table. Arbace's own, EPL-1.0. */
/* c2r-text: core::arch::asm!("rbit {o0:x}, {o1:x}", "add {o0:x}, {o0:x}, #9" */
/* c2r-left: neap a carriage return in the template */
/* c2r-left: slack the control character 11 */
typedef unsigned long u64;
u64 spring(u64 v) { u64 w; asm("rbit %0, %1\n\radd %0, %0, #9\r\n" : "=&r" (w) : "r" (v)); return w; }
u64 neap(u64 v) { u64 w; asm("add %0,\r%1, #3" : "=r" (w) : "r" (v)); return w; }
u64 slack(void) { u64 w; asm("mov %0, #4 // \v" : "=r" (w)); return w; }
