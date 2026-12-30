/* What -mbranch-protection asks of every function's entry and return, in the wrappers of a64-retaddr.c, which no option of rustc's reaches (doc/core/SPEC.md
   §15.69): one that makes a frame record signs the address before it and authenticates it before its `ret`; one that jumps begins with a landing place; the
   body has the address with no signature on it, from the record too. Its harness and its output are a64-retaddr.c's. Arbace's own, EPL-1.0. */
/* c2r-flags: -mbranch-protection=standard */
/* c2r-text: "hint 34", "mov x0, x30", "b {body}" */
/* c2r-text: "hint 25", "stp x29, x30, [sp, -16]!", "mov x29, sp" */
/* c2r-text: "hint 7", "str x30, [sp, 0]", "bl {body}" */
/* c2r-text: "ldp x29, x30, [sp], 16", "hint 29", "ret" */
/* c2r-text: asm!("hint 7", inout("x30") */
/* c2r-no-text: "ldp x29, x30, [sp], 16", "ret" */
/* c2r-mutant: ra-options */
#include "a64-retaddr.c"
