/* The return address (doc/core/SPEC.md §15.36) of an inline function a parameter of which is an asm immediate, a const generic of the
   Rust's (§15.34), through another of its kind: the address goes beside the generics.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr-imm.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: imm-generic-value */
extern void note(void *from);

static inline __attribute__((always_inline)) void *add(long *to, const int n, int k) { __asm__("addq %1, %0" : "+m"(*to) : "i"(n * 2)); *to += k; return __builtin_return_address(0); }
static inline __attribute__((always_inline)) void *twice(long *to, const int n) { note(add(to, n, 100)); return add(to, n, 1000); }
void *seven(long *to) { void *p = add(to, 7, 1); note(p); return p; }
void *nine(long *to) { void *p = twice(to, 9); note(p); return p; }
