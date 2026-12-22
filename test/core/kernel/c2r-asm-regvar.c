/* K3-S6's harder shims, 865's fix round (doc/core/SPEC.md §15.18; the non-author review's F2): register variables as asm
   operands. gcc's one supported use of a local register variable (`register int k asm("eax")`) is an asm operand in that
   register (Xen's hypercalls, arm64's syscalls), and the kernel's file-scope `register unsigned long current_stack_pointer
   asm("rsp")` (ASM_CALL_CONSTRAINT) names the stack pointer itself. An outlined statement passes each operand by its
   address: the shim's `"r" (*c2r_p0)` is any register loaded from memory, and the Rust's `static mut current_stack_pointer`
   reads 0, not %rsp. At 37575845e both were translated (run=equal: the jmp ignores them); now each is refused by name
   (and the shim owns no register variable: no symbol to alias). ci prints `1 1 2`.
   Expected: refused c2r-asm, each reason pinned.
   c2r-expect: f c2r-asm the asm operand k a register variable of eax: its register cannot pass by address: not yet outlined
   c2r-expect: g c2r-asm the asm operand current_stack_pointer a register variable of rsp: its register cannot pass by address: not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

register unsigned long current_stack_pointer asm("rsp");
static int hits;
static void count(void) { hits++; }

static int f(int v) {
  register int k asm("eax") = v;
  count();
  asm goto("jmp %l[y]" : : "r"(k) : : y);
  return 0;
y:
  return 1;
}

static int g(int v) {
  count();
  asm goto("jmp %l[y]" : : "r"(v), "r"(current_stack_pointer) : : y);
  return 0;
y:
  return 1;
}

int main(void) {
  int a = f(3), b = g(4);
  printf("%d %d %d\n", a, b, hits);
  return 0;
}
