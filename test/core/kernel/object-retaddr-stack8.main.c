/* object-retaddr-stack8.c's hosted harness (core-kernel c2r-objects-judge): each function called twice by assembly, with the stack aligned to 16 and
   to 8 alone, its stack words copied below the call. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef void *P;
#define CALL(f, k, n, pad) __asm__(".text\n.globl at_" #f #k "\nat_" #f #k ": sub $" #pad ", %rsp\n .rept " #n "\n push 8*" #n "+" #pad "(%rsp)\n .endr\n call " #f "\n.globl " #f #k "_at\n" #f #k "_at: add $8*" #n "+" #pad ", %rsp\n ret\n"); \
  extern char f##k##_at[]; P at_##f##k(int, int, int, int, int, int, long, long)
CALL(none, a, 0, 0); CALL(none, b, 0, 8); CALL(one, a, 1, 0); CALL(one, b, 1, 8); CALL(two, a, 2, 0); CALL(two, b, 2, 8);
__asm__(".globl level\nlevel: mov %esp, %eax\n and $7, %eax\n ret\n");
int sixteen(void *at) { return ((unsigned long) at & 15) == 0; }
#define SAY(f, k) printf(#f #k " %d\n", at_##f##k(1, 2, 3, 4, 5, 6, 7, 8) == f##k##_at)
int main(void) { SAY(none, a); SAY(none, b); SAY(one, a); SAY(one, b); SAY(two, a); SAY(two, b); return 0; }
