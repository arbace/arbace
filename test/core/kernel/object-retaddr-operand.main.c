/* object-retaddr-operand.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern char asks_at[];
__asm__(".text\n.globl at_asks\nat_asks: sub $8, %rsp\n call asks\n.globl asks_at\nasks_at: add $8, %rsp\n ret\n");
void *at_asks(void);
void note(void *from) { }
int main(void) { printf("asks %d\n", at_asks() == (void *)asks_at); return 0; }
