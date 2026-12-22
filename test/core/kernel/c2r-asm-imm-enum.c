/* K3-S6's harder shims, 865's fix round, item 328 (doc/core/SPEC.md §15.18 item 12; the review's F7; the user's ruling,
   "Fold into the shim"): enumerators as an outlined statement's immediate inputs, a file-scope one and one its function
   declares (which the shim's file scope does not: the literal is what the shim can hold), and an expression over them (the
   kernel's alternatives, `"i" (X86_FEATURE_... * 32 + ...)`). ci's checker evaluates each; the shim keeps the value. ci
   prints `1 2`. At 37575845e refused (`the asm operand E_25 not an object of the function or the unit`).
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

enum { E_25 = 25, WORDS = 5 };
static int calls;
static void tick(void) { calls++; }

static int jump(void) {
  enum { L_TWO = 2 };
  tick();
  asm goto("jmp %l[y]" : : "i"(E_25), "n"(L_TWO), "i"(WORDS * 32 + L_TWO) : : y);
  return 0;
y:
  return 1;
}

int main(void) {
  int a = jump();
  printf("%d %d\n", a, calls + 1);
  return 0;
}
