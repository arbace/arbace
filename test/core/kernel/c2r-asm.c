/* K2's c2r, asm statements that run no instruction (doc/core/SPEC.md §15.2; queue 767): an empty template is gcc's
   optimization barrier, and ci's builder runs it as its operands alone (arbace.c.build's lower-asm: a tied output given its
   input's value converted, a read-write or untied output left as it is, a lowered output's place evaluated once); c2r prints
   the statement as nothing and ci's operations after it as any others. Each kind: a basic asm(""), a memory clobber, a
   read-write register operand, an input of an address, an output tied to a wider input (20030222-1's form), an output
   place with an effect (990130-1's form: the call that gives it is evaluated once), barriers in a loop and in a statement expression. A non-empty template
   stays refused, c2r-asm. Arbace's own, EPL-1.0. */
#include <stdio.h>

static int calls;
static int cell;

static int seats[4];
static int *next = seats;
/* the next seat of the row, taken by the asking */
static int *where(void) { calls++; return next++; }

static int basic(int x) {
  asm("");
  return x + 1;
}

static int memory(int *p) {
  *p = 5;
  asm volatile("" : : : "memory");
  return *p * 2;
}

static int rw(int v) {
  asm volatile("" : "+r"(v));
  return v - 3;
}

static int input(void) {
  int u = 7;
  asm volatile("" : : "g"(&u) : "memory");
  return u;
}

static unsigned short low(int x) {
  unsigned short half;
  asm("" : "=r"(half) : "0"(x + 1));
  return half;
}

static int once(int guest) {
  asm volatile("" : "=r"(*where()) : "0"(guest * 2));
  asm volatile("" : "+r"(*where()));
  return (int)(next - seats) * 100 + seats[0] + seats[1] + seats[2];
}

static int loop(int n) {
  int s = 0;
  for (int k = 0; k < n; k++) {
    s += k;
    asm volatile("" : "+r"(s) : : "memory");
  }
  return s;
}

static int sx(int a) {
  return ({ asm(""); a * 3; }) + 1;
}

int main(void) {
  printf("basic %d\n", basic(41));
  printf("memory %d\n", memory(&cell));
  printf("rw %d\n", rw(10));
  printf("input %d\n", input());
  printf("low %d\n", low(0x5fff7));
  printf("once %d\n", once(6));
  int again = once(8);
  printf("again %d calls %d\n", again, calls);
  printf("loop %d\n", loop(5));
  printf("sx %d\n", sx(4));
  return 0;
}
