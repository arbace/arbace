/* The return address (doc/core/SPEC.md §15.36) beside assembly that is printed in its function (§15.32): as an operand, of an inline function,
   an external one and a static one that is never inlined; and of an inline function that a statement's text calls, whose address is its own.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr-inplace.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-text: asm!("mov */
/* c2r-mutant: ra-own */
extern void note(void *from);

static inline __attribute__((always_inline)) void *below(void) { void *r; __asm__("mov %1, %0" : "=r"(r) : "r"(__builtin_return_address(0))); return r; }
void *asks(void) { void *p = below(); note(p); return p; }
void *whole(void) { void *r; __asm__("mov %1, %0" : "=r"(r) : "r"(__builtin_return_address(0))); note(r); return r; }

static __attribute__((noinline)) void *own(int k) { int r; __asm__("movl %1, %0" : "=r"(r) : "r"(k)); return r == k ? __builtin_return_address(0) : 0; }
/* both alone in their section, whose ends the harness knows */
__attribute__((section("userpart"))) void *user(int k) { void *p = own(k); note(p); return p; }
static inline __attribute__((used)) void *named(void) { return __builtin_return_address(0); }
__attribute__((section("userpart"))) void *texts(void) {
  void *p; note(0);
  __asm__("call named" : "=a"(p) : : "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "cc", "memory");
  note(p); return p;
}
/* the same inline function called by the C: the address its caller returns to */
void *direct(void) { void *p = named(); note(p); return p; }
