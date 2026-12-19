/* CR4b's empty asm template whose input operand reads a volatile object (doc/core/SPEC.md §14.4, CR4b-Q17; queue task 822,
   review 803's L2, its fixture rv-asm.c's vin), a program of bin/core-kernel cgo-sample: each run must equal ci's. gcc reads
   the volatile object once for the operand; ci's builder takes the statement for a barrier (build/empty-asm?) and evaluates
   no input. cgo's rule leaves such a function machine, ci's form, the deviation ci's own (census cause :asm); an operand
   naming no volatile object is a barrier, plain (queue 803). test/core/cgo.ae's control asm-volatile requires both. */
#include <stdio.h>

static volatile int vol = 3;
static int plain_static = 4;

/* a volatile static as an input operand: machine */
static int in_volatile(int x) {
  asm("" : : "r"(vol));
  return x + vol;
}

/* through a pointer to volatile: machine */
static int in_volatile_ptr(volatile int *p) {
  asm volatile("" : : "r"(*p) : "memory");
  return *p + 1;
}

/* a volatile member of a local struct: machine */
static int in_volatile_member(int x) {
  struct { volatile int v; int w; } s = { x, 2 };
  asm("" : : "r"(s.v));
  return s.v + s.w;
}

/* operands naming no volatile object: a barrier, plain */
static int in_plain(int x) {
  int y = x * 2;
  asm("" : : "r"(y), "r"(x));
  return x + y;
}

/* a static of no volatile type: a barrier, plain */
static int in_static(int x) {
  asm("" : : "r"(plain_static));
  return x + plain_static;
}

int main(void) {
  printf("%d %d %d %d %d\n", in_volatile(1), in_volatile_ptr(&vol), in_volatile_member(5), in_plain(6), in_static(7));
  return 0;
}
