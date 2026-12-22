/* K3-S6's harder shims, 865's fix round, item 328 (doc/core/SPEC.md §15.18 item 12; the review's F7; the user's ruling,
   "Fold into the shim"): sizeof and _Alignof of a type as an outlined statement's immediate inputs (the kernel's BUG/WARN
   asm: `"i" (sizeof(struct bug_entry))`), one of a struct its function declares (which the shim's file scope does not),
   and an expression over them. ci's checker evaluates each; the shim keeps the value. ci prints `1 2`. At 37575845e
   refused, `not a name`; ci ran no such asm goto (an input a sizeof, now of no effect too: arbace.c.build's
   asm-goto-lowered).
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

struct pair { double a, b; };
static int calls;
static void tick(void) { calls++; }

static int jump(void) {
  struct wide { double v[4]; int n; };
  tick();
  asm goto("jmp %l[y]" : : "i"(sizeof(struct pair)), "i"(sizeof(struct wide)), "n"(_Alignof(long)), "i"(2 * sizeof(long)) : : y);
  return 0;
y:
  return 1;
}

int main(void) {
  int a = jump();
  printf("%d %d\n", a, calls + 1);
  return 0;
}
