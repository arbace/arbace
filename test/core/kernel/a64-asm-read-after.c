/* object-asm-read-after.c's rule for aarch64 (doc/core/SPEC.md §15.32, 3; kread2-1226): an output without `&` is `out` where an input in memory is
   read on a line after one that names the output; `lateout` where it is read first. gcc writes a local's as [sp, 8]. The text alone. Arbace's own. */
/* c2r-mutant: asm-read-after */
/* c2r-machine: :asm-text */
/* c2r-text: asm!("mov {o0:x}, 1", "ldr {o0:x}, [{o1}]", o0 = out(reg) */
/* c2r-text: asm!("mov {o0:x}, 2", "1:\tldr {o0:x}, [{o1}]", o0 = out(reg) */
/* c2r-text: asm!("ldr {o0:x}, [{o1}]", "add {o0:x}, {o0:x}, 3", o0 = lateout(reg) */
unsigned long own(unsigned long v) { unsigned long m[2] = { v, v + 1 }, o; asm volatile("mov %0, 1\n\tldr %0, %1" : "=r" (o) : "m" (m[1])); return o; }
unsigned long others(const unsigned long *p) { unsigned long o; asm volatile("mov %0, 2\n1:\tldr %0, %1" : "=r" (o) : "Q" (*p)); return o; }
unsigned long first(const unsigned long *p) { unsigned long o; asm("ldr %0, %1\n\tadd %0, %0, 3" : "=r" (o) : "m" (*p)); return o; }
