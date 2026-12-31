/* object-vararg-guarded.c's harness, which has the guard's word, __ref_stack_chk_guard, as a plain global. First everybody is called and nothing touched. Then the guard is another when a function returns than when it began: whoever compared would end in __stack_chk_fail, and the three without a guard return. At last the word behind the list of `strongroom` is changed, and __stack_chk_fail, which is the harness's own, says its name and ends the program with 0. The word isn't changed for the other three, where it may be anything, a saved register too. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
unsigned long left_by, came;
unsigned long *stood;                           /* the stack where a function is called */
unsigned long __ref_stack_chk_guard = 0x2468135790fedcba;
static enum { NOTHING, BEHIND_THE_LIST, THE_GUARD } change;
static int alike;                               /* whether the word behind the list was the guard's */
/* The word behind the list that a function starts: below the way back, 8 bytes, it takes 216, and the list is the lowest 24 of them, by gcc 15.2 and in the Rust's entry alike. The address that `count` gets isn't asked: the Rust's body hands on a copy of the list, which has no guard of the entry's behind it. */
/* calls F with GIVEN in the six registers of the arguments, and no floating point */
long open_up(void *f, const long given[6]);
__asm__("	.text\n"
	"	.balign	16\n"
	"	.globl	open_up\n"
	"open_up:\n"
	"	subq	$8, %rsp\n"
	"	movq	%rdi, %r11\n"
	"	movq	%rsi, %r10\n"
	"	leaq	1f(%rip), %rax\n"
	"	movq	%rax, came(%rip)\n"
	"	movq	(%r10), %rdi\n"
	"	movq	8(%r10), %rsi\n"
	"	movq	16(%r10), %rdx\n"
	"	movq	24(%r10), %rcx\n"
	"	movq	32(%r10), %r8\n"
	"	movq	40(%r10), %r9\n"
	"	xorl	%eax, %eax\n"
	"	movq	%rsp, stood(%rip)\n"
	"	callq	*%r11\n"
	"1:	addq	$8, %rsp\n"
	"	retq\n");
void yawn(void)
{
	if (change == THE_GUARD) __ref_stack_chk_guard += 0x100;
}
long count(int coins, va_list *p)
{
	unsigned long *behind = stood - 25;
	long t = 0;
	alike = *behind == __ref_stack_chk_guard;
	while (coins-- > 0) t = t * 10 + va_arg(*p, long);
	if (change == BEHIND_THE_LIST) *behind += 0x100;
	yawn();
	return t;
}
void __stack_chk_fail(void)
{
	printf("__stack_chk_fail\n");
	exit(0);
}
static void visit(const char *name, void *f, const long given[6])
{
	long found = open_up(f, given);
	printf("%s %ld, %s", name, found, left_by == came ? "back" : "lost");
}
int strongroom(int, ...), counter(int, ...), doorstep(int, ...), street(int, ...);
int main(void)
{
	static const long coins[6] = { 5, 5, 2, 1, 9, 3 }, more[6] = { 10000, 4, 2, 2, 1, 7 };
	visit("strongroom", strongroom, coins); printf(", %s behind the list\n", alike ? "the guard" : "something else");
	visit("counter", counter, coins); printf("\n");
	visit("doorstep", doorstep, more); printf("\n");
	visit("street", street, coins); printf("\n");
	printf("another guard between a function's beginning and its end:\n");
	change = THE_GUARD;
	visit("counter", counter, coins); printf("\n");
	visit("doorstep", doorstep, more); printf("\n");
	visit("street", street, coins); printf("\n");
	printf("another word behind the list of strongroom:\n");
	change = BEHIND_THE_LIST;
	visit("strongroom", strongroom, coins); printf("\n");
	return 0;
}
