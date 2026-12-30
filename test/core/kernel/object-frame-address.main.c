/* object-frame-address.c's hosted harness (core-kernel c2r-objects-judge): each call written in assembly, with a known word in rbp, which
   notes its stack pointer before the call, so that the callee's frame is known: two words below, and the place the call comes back to. No address is printed. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long noted;
char *called;
volatile long got;
/* at_F: F called with N words of its own caller's handed on, PAD bytes to keep the stack at a multiple of 16 */
#define CALL(f, n, pad) __asm__(".text\n.globl at_" #f "\nat_" #f ": push %rbp\n sub $" #pad ", %rsp\n .rept " #n "\n push 8*" #n "+8+" #pad "(%rsp)\n .endr\n mov %rsp, noted(%rip)\n" \
  " lea 1f(%rip), %rax\n mov %rax, called(%rip)\n mov $0x5afe, %ebp\n call " #f "\n1: cmp $0x5afe, %rbp\n jne lost\n add $8*" #n "+" #pad ", %rsp\n pop %rbp\n ret\n")
CALL(frame, 0, 0); CALL(first, 0, 0); CALL(caller, 0, 0); CALL(twice, 0, 0); CALL(six, 0, 0); CALL(seven, 1, 8); CALL(eight, 2, 0);
__asm__(".globl level\nlevel: mov %esp, %eax\n and $15, %eax\n ret\nlost: ud2\n");
void *at_frame(void);
long at_first(int), at_caller(int), at_twice(int), at_six(int, int, int, int, int, int), at_seven(int, int, int, int, int, int, short), at_eight(int, int, int, int, int, int, short, long);
int main(void)
{
	int v = (unsigned long)at_frame() == noted - 16;
	printf("frame %d\n", v);
	long n = at_first(5);
	printf("first %ld %ld, caller %lx, twice %ld %ld\n", n, got, at_caller(1), at_twice(0), at_twice(4));
	n = at_six(1, 2, 3, 4, 5, 6);
	printf("six %ld %ld\n", n, got);
	printf("seven %ld\n", at_seven(1, 2, 3, 4, 5, 6, -7));
	n = at_eight(1, 2, 3, 4, 5, 6, -7, 80);
	printf("eight %ld %ld\n", n, got);
	return 0;
}
