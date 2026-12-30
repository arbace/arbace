/* object-retaddr-once.c's hosted harness (core-kernel c2r-objects-judge): each call written in assembly, so that the address after it has a
   name. An address is never printed, only what it equals. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef void *P;
#define CALL(f) __asm__(".text\n.globl at_" #f "\nat_" #f ": sub $8, %rsp\n call " #f "\n.globl " #f "_at\n" #f "_at: add $8, %rsp\n ret\n"); extern char f##_at[]; P at_##f(long), f(long)
CALL(asks); CALL(colder); CALL(loops); CALL(deep); CALL(mixed); CALL(widely); CALL(first); CALL(second); CALL(apart); CALL(left); CALL(right);
__asm__(".globl at_framed\nat_framed: sub $8, %rsp\n call framed\n.globl framed_at\nframed_at: mov 8(%rax), %rax\n add $8, %rsp\n ret\n"); extern char framed_at[]; P at_framed(long);
/* the call through the table: the step is the place a frame of the one called has for the caller's rbp */
__asm__(".globl ring\nring: sub $8, %rsp\n lea -16(%rsp), %rax\n mov %rax, step(%rip)\n call *duties+8(%rip)\n.globl rung\nrung: add $8, %rsp\n ret\n"); extern char rung[]; int ring(int);
extern int (*const duties[2])(int);
P door, step;
static P noted;
void note(P from) { noted = from; }
long work(long t) { return (t & 7) + 1; }
void fill(char *b) { memset(b, 2, 4); }
int main(void) {
#define EQ(f, t) do { P p = at_##f(t); printf(#f " %d %d\n", p == (P)f##_at, p != 0); } while (0)
  EQ(asks, 3); EQ(colder, 1); EQ(loops, 4); EQ(deep, 5); EQ(mixed, 6); EQ(widely, 7); EQ(first, 8); EQ(second, 9); EQ(apart, 10); EQ(left, 11); EQ(right, 12);
  printf("framed %d\n", at_framed(1) == (P)framed_at);
  door = (P)rung; printf("porter %d", ring(3)); printf(" %d", ring(30)); door = (P)ring; printf(" %d\n", ring(4));
  return noted == 0;
}
