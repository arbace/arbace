/* What a header of the system's declares is declared in the C shim, which keeps the #include: a function held there may name it, in a type and in a call
   (doc/core/SPEC.md §15.39). A net's day: the haul is weighed by a function whose asm goto keeps it whole in the shim, with an object of its own, whose
   initializer names mend in the arm a constant leaves out. The shim declares mend too, which no header does.
   c2r-run: equal
   c2r-shim: return haul(weight);
   c2r-shim: int mend(int holes);
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>

static int mend(int holes) { return holes * 2; }
static int twine = __builtin_constant_p(7) ? 7 : mend(7);

static int haul(int weight) {
  __typeof__(labs(weight)) load = weight;
  __typeof__(twine) spare = 3;
  asm goto("jmp %l[ashore]" : : "r"(weight) : : ashore);
  return 0;
ashore:
  return abs((int)load) + spare + (int)sizeof load;
}

int main(void) {
  printf("%d %d %d\n", haul(-20), haul(4), twine + mend(1));
  return 0;
}
