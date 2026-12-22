/* K3-S6's harder shims, 865's fix round, item 328 (doc/core/SPEC.md §15.18 item 12; the review's F7; the user's ruling,
   "Fold into the shim"): immediate inputs the shim cannot keep. A value ci does not evaluate as a constant (a parameter:
   gcc's "impossible constraint in 'asm'" at -O0) stays refused by name; at 37575845e it was passed by address,
   `"i" (*c2r_p0)`. An address constant (an object's address, a function) names an object or a function the Rust holds,
   which the shim does not name: refused by name (at 37575845e `not a name`, `not an object of the function or the
   unit`). ci prints `1 1 1 4`. Expected: refused c2r-asm, each reason pinned. Since item 340 (SPEC §15.18 item 13) the
   shim's reason for func is its asm operand's function, named by address, before its call of tick.
   c2r-expect: param c2r-asm asm, no C shim: it calls tick, the unit's, not shimmed; not outlined: the asm operand v of constraint i, not a constant ci evaluates
   c2r-expect: object c2r-asm asm, no C shim: it calls tick, the unit's, not shimmed; not outlined: the asm operand (addr obj) of constraint i, an address constant
   c2r-expect: func c2r-asm asm, no C shim: it names the function tick by address; not outlined: the asm operand tick of constraint i, an address constant
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int calls, obj;
static void tick(void) { calls++; }

static int param(int v) {
  tick();
  asm goto("jmp %l[y]" : : "i"(v) : : y);
  return 0;
y:
  return 1;
}

static int object(void) {
  tick();
  asm goto("jmp %l[y]" : : "i"(&obj) : : y);
  return 0;
y:
  return 1;
}

static int func(void) {
  tick();
  asm goto("jmp %l[y]" : : "i"(tick) : : y);
  return 0;
y:
  return 1;
}

int main(void) {
  int a = param(3), b = object(), c = func();
  printf("%d %d %d %d\n", a, b, c, calls + 1);
  return 0;
}
