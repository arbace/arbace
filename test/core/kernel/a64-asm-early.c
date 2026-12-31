/* object-asm-early.c's rule for aarch64 (doc/core/SPEC.md §15.32; c2r-constraints-1230): an early clobber after its letter, `"=r&"`, is one. The text alone. Arbace's own. */
/* c2r-mutant: asm-early-lead */
/* c2r-machine: :asm-text */
/* c2r-text: asm!("mov {o0:x}, 1", "add {o0:x}, {o0:x}, {o1:x}", o0 = out(reg) */
/* c2r-text: asm!("mov {o0:x}, 2", "add {o0:x}, {o0:x}, {o1:x}", o0 = out(reg) */
/* c2r-text: asm!("add {o0:x}, {o1:x}, 3", o0 = lateout(reg) */
unsigned long after(unsigned long v) { unsigned long o; asm volatile("mov %0, 1\n\tadd %0, %0, %1" : "=r&" (o) : "r" (v)); return o; }
unsigned long before(unsigned long v) { unsigned long o; asm volatile("mov %0, 2\n\tadd %0, %0, %1" : "=&r" (o) : "r" (v)); return o; }
unsigned long none(unsigned long v) { unsigned long o; asm("add %0, %1, 3" : "=r" (o) : "r" (v)); return o; }
