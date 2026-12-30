/* object-tracer.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
__asm__(".text\n.globl __fentry__\n.type __fentry__, @function\n__fentry__:\n\tret\n");
int note(int), quiet(int);
int main(void) { printf("%d", note(3)); printf(" %d", note(4)); printf(" %d\n", quiet(5)); return 0; }
