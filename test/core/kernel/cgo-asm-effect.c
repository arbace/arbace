/* CR4b's empty asm template whose operand has an effect (doc/core/SPEC.md §14.4; queue task 803, 777's M2 of queue 767): an
   input-only operand's call, which gcc evaluates once and a barrier would drop. arbace.c.build's empty-asm? (asm-effects?)
   takes it for no barrier: ci's builder refuses it as any inline assembly, and cgo's census ranks in_effect M (:asm), never
   plain. Not a program of cgo-sample (ci builds no node program of it): test/core/cgo.ae's control asm-effect raises it and
   requires that refusal, in_pure beside it its base (an operand of no effect: a barrier, no cause). */
#include <stdio.h>

static int calls;

static int next(void) { return ++calls; }

/* an input-only operand of a call: gcc evaluates next() once */
static unsigned in_effect(unsigned u) {
  asm("" : : "r"(next()));
  return u ^ 5u;
}

/* an input-only operand of no effect: an empty template's barrier */
static unsigned in_pure(unsigned u) {
  asm("" : : "r"(u));
  return u + 1u;
}

int main(void) {
  printf("in_effect %u calls %d\n", in_effect(9), calls);
  printf("in_pure %u\n", in_pure(9));
  return 0;
}
