/* CR4b's empty asm template whose input operand reads a volatile object (doc/core/SPEC.md §14.4, CR4b-Q17; queue task 822,
   review 803's L2, its fixture rv-asm.c's vin), a program of bin/core-kernel cgo-sample: each run must equal ci's. gcc reads
   the volatile object once for the operand; ci's builder takes the statement for a barrier (build/empty-asm?) and evaluates
   no input. cgo's rule leaves such a function machine, ci's form, the deviation ci's own (census cause :asm); an operand
   naming no volatile object is a barrier, plain (queue 803). test/core/cgo.ae's control asm-volatile requires both. Queue
   822's review L2: a cast to volatile in the operand (in_cast) counts, and a local of a block beside the asm does not hide
   the file-scope volatile it reads (in_shadow); a local of the asm's own block does (in_hidden, plain). */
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

/* a non-volatile static read through a cast to volatile: machine */
static int in_cast(int x) {
  asm("" : : "r"(*(volatile int *)&plain_static));
  return x + plain_static;
}

/* a block's local named vol beside the asm, which reads the file-scope volatile vol: machine */
static int in_shadow(int x) {
  {
    int vol = x;
    plain_static += vol;
  }
  asm("" : : "r"(vol));
  return x + 1;
}

/* a local of the asm's own block hides the file-scope volatile: a barrier, plain */
static int in_hidden(int x) {
  int vol = x * 3;
  asm("" : : "r"(vol));
  return vol + 1;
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
  printf("%d %d %d\n", in_cast(2), in_shadow(3), in_hidden(4));
  return 0;
}
