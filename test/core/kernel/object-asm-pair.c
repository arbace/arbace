/* A constraint of two letters: x86's `jr` (a general register), which is not its letters one by one (doc/core/SPEC.md §15.32): the C shim's.
   (`We` goes the same way, but takes a symbol alone, and none in a position independent unit: no function of it here.) Judged against gcc's object
   of this file, linked with object-asm-pair.main.c. Arbace's own, EPL-1.0. */
/* c2r-shim: general constraint */
/* c2r-text: addq {b:r}, {old:r} */
/* c2r-text: setz {o0} */
/* c2r-mutant: asm-pair */
long general(long a) { long r; __asm__("leaq 1(%1), %0" : "=r"(r) : "jr"(a)); return r; }
long letters(long a) { long r; __asm__("leaq 2(%1), %0" : "=r"(r) : "r"(a)); return r; }
/* a tie by name and a flag output are no letters at all: Rust's */
long tied(long a, long b) { long r; __asm__("addq %[b], %0" : [old] "=r"(r) : "[old]"(a), [b] "r"(b)); return r; }
_Bool flagged(long a) { _Bool z; __asm__("testq %1, %1" : "=@ccz"(z) : "r"(a)); return z; }
