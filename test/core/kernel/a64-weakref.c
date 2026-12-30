/* Weak names the unit doesn't define, for aarch64 (doc/core/SPEC.md §15.20, §15.69): object-weakref.c's text, each address read from the word that the linker
   keeps for it, as gcc's code reads it. Arbace's own, EPL-1.0. */
/* c2r-text: asm!(".weak lacking", "adrp {0}, :got:lacking", "ldr {0}, [{0}, :got_lo12:lacking]", out(reg) at, */
/* c2r-text: asm!(".weak hook_none", "adrp {0}, :got:hook_none", */
/* c2r-text: visit(&raw mut *(c2r_addr_lacking() as *mut [step; 0]) */
/* c2r-no-text: static mut lacking */
/* c2r-no-text: fn hook */
/* c2r-mutant: weak-ref */
/* c2r-mutant: weak-null */
#include "object-weakref.c"
