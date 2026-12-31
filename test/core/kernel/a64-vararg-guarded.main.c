/* a64-vararg-guarded.c's harness. `stand_watch` points tpidr_el0 at `post`, an array of the harness's, calls a function and puts tpidr_el0 back; what the function calls in between calls nothing of the C library, which needs its own there. First everybody is called and nothing touched. Then the guard in `post` is another when a function returns than when it began: whoever compared would end in __stack_chk_fail, and the three without a guard return. At last the word behind the list of `rounds` is changed, and __stack_chk_fail, which is the harness's own, puts tpidr_el0 back, says its name and ends the program with 0. The word isn't changed for the other three, where it may be anything, a saved register too. a64-vararg-guarded.out is gcc 15.2's. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long word;
word way, came, home;                           /* home: tpidr_el0 as the C library has it */
static word post[6] = { 1, 2, 3, 0x1357924680abcdef, 5, 6 };    /* the word at 24 is the guard */
static enum { NOTHING, BEHIND_THE_LIST, IN_THE_POST } change;
static int alike;                               /* whether the word behind the list was the guard's */
/* calls F with GIVEN in x0 to x7, while tpidr_el0 is POST */
long stand_watch(void *f, const word given[8], word *post);
__asm__("	.text\n"
	"	.balign	4\n"
	"	.globl	stand_watch\n"
	"stand_watch:\n"
	"	stp	x29, x30, [sp, -16]!\n"
	"	mov	x29, sp\n"
	"	mrs	x9, tpidr_el0\n"
	"	adrp	x10, home\n"
	"	str	x9, [x10, :lo12:home]\n"
	"	msr	tpidr_el0, x2\n"
	"	mov	x9, x0\n"
	"	mov	x10, x1\n"
	"	adr	x11, 1f\n"
	"	adrp	x12, came\n"
	"	str	x11, [x12, :lo12:came]\n"
	"	ldp	x0, x1, [x10]\n"
	"	ldp	x2, x3, [x10, 16]\n"
	"	ldp	x4, x5, [x10, 32]\n"
	"	ldp	x6, x7, [x10, 48]\n"
	"	blr	x9\n"
	"1:	adrp	x10, home\n"
	"	ldr	x9, [x10, :lo12:home]\n"
	"	msr	tpidr_el0, x9\n"
	"	ldp	x29, x30, [sp], 16\n"
	"	ret\n");
/* what follows runs while tpidr_el0 is the harness's own, so it calls nothing */
void nod(void)
{
	if (change == IN_THE_POST) post[3] += 0x100;
}
long walk(int doors, va_list *l)
{
	word *behind = (word *)l + 4;
	long t = 0;
	alike = *behind == post[3];
	while (doors-- > 0) t = t * 10 + va_arg(*l, long);
	if (change == BEHIND_THE_LIST) *behind += 0x100;
	nod();
	return t;
}
void __stack_chk_fail(void)
{
	__asm__ volatile("msr tpidr_el0, %0" : : "r"(home));
	printf("__stack_chk_fail\n");
	exit(0);
}
static void watch(const char *name, void *f, const word given[8])
{
	long found = stand_watch(f, given, post);
	printf("%s %ld, %s", name, found, way == came ? "back" : "lost");
}
int rounds(int, ...), yard(int, ...), office(int, ...), gate(int, ...);
int main(void)
{
	static const word doors[8] = { 7, 1, 2, 3, 4, 5, 6, 7 }, lamps[8] = { 50, 6, 6, 5, 4, 3, 2, 1 };
	watch("rounds", rounds, doors); printf(", %s behind the list\n", alike ? "the guard" : "something else");
	watch("yard", yard, lamps); printf("\n");
	watch("office", office, doors); printf("\n");
	watch("gate", gate, doors); printf("\n");
	printf("another guard between a function's beginning and its end:\n");
	change = IN_THE_POST;
	watch("yard", yard, lamps); printf("\n");
	watch("office", office, doors); printf("\n");
	watch("gate", gate, doors); printf("\n");
	printf("another word behind the list of rounds:\n");
	change = BEHIND_THE_LIST;
	watch("rounds", rounds, doors); printf("\n");
	return 0;
}
