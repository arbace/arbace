/* The return address (doc/core/SPEC.md §15.36) in functions whose assembly is the C shim's: a static one that is never inlined, and
   an inline one, keep their Rust, for the shim would call them from a wrapper of its own and the address be the wrapper's; an external one is the shim's whole, its operand too.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr-asm.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-asm: shim */
/* c2r-mutant: ra-shim */
extern void note(void *from);

static __attribute__((noinline)) void *own(int k) { int r; __asm__("movl %1, %0" : "=r"(r) : "r"(k)); return r == k ? __builtin_return_address(0) : 0; }
/* alone in its section, whose ends the harness knows */
__attribute__((section("userpart"))) void *user(int k) { void *p = own(k); note(p); return p; }
void *whole(void) { void *r; __asm__("mov %1, %0" : "=r"(r) : "r"(__builtin_return_address(0))); note(r); return r; }
static inline __attribute__((always_inline)) void *held(int k) { int r; __asm__("movl %1, %0" : "=r"(r) : "r"(k)); return r == k ? __builtin_return_address(0) : 0; }
void *holds(int k) { void *p = held(k); note(p); return p; }
