/* a64-vararg-cleared.c's harness. `ring_up` calls a function with numbers of the harness's in x0 to x7 and x16, and four more on the stack, and reads x0 to x7 and x16 back; the functions that read a list leave a number in each of x1 to x7 and x16, so what's 0 afterwards was cleared by the unit. Each line has the result, whether the way back is the place behind the call, and the registers that are asked: from the first that neither a named argument nor the result takes. a64-vararg-cleared.out is gcc 15.2's. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
typedef unsigned long word;
struct sheet { long sum, top; int zone, clerk, hour; };
word way, came;
long tape;
/* calls F with GIVEN in x0 to x7, four words on the stack and x8, a number in x16; what x0 to x7 and x16 hold afterwards goes to LEFT */
void ring_up(void *f, const word given[8], const word stack[4], void *x8, word left[9]);
__asm__("	.text\n"
	"	.balign	4\n"
	"	.globl	ring_up\n"
	"ring_up:\n"
	"	stp	x29, x30, [sp, -32]!\n"
	"	mov	x29, sp\n"
	"	str	x19, [sp, 16]\n"
	"	mov	x19, x4\n"
	"	mov	x9, x0\n"
	"	mov	x10, x1\n"
	"	mov	x8, x3\n"
	"	ldp	x11, x12, [x2, 16]\n"
	"	stp	x11, x12, [sp, -16]!\n"
	"	ldp	x11, x12, [x2]\n"
	"	stp	x11, x12, [sp, -16]!\n"
	"	adr	x11, 1f\n"
	"	adrp	x12, came\n"
	"	str	x11, [x12, :lo12:came]\n"
	"	ldp	x0, x1, [x10]\n"
	"	ldp	x2, x3, [x10, 16]\n"
	"	ldp	x4, x5, [x10, 32]\n"
	"	ldp	x6, x7, [x10, 48]\n"
	"	mov	x16, 1616\n"
	"	blr	x9\n"
	"1:	stp	x0, x1, [x19]\n"
	"	stp	x2, x3, [x19, 16]\n"
	"	stp	x4, x5, [x19, 32]\n"
	"	stp	x6, x7, [x19, 48]\n"
	"	str	x16, [x19, 64]\n"
	"	mov	sp, x29\n"
	"	ldr	x19, [sp, 16]\n"
	"	ldp	x29, x30, [sp], 32\n"
	"	ret\n");
/* a call may leave anything behind; here it's a number in every register that's asked about, so that none is 0 by chance */
#define LITTER() __asm__ volatile("mov x1, 101\n mov x2, 102\n mov x3, 103\n mov x4, 104\n mov x5, 105\n mov x6, 106\n mov x7, 107\n mov x16, 116" : : : "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x16")
long read_on(int words, va_list l)
{
	long t = 0;
	while (words-- > 0) t = t * 10 + va_arg(l, long);
	LITTER();
	return t;
}
long longest(int words, va_list l)
{
	long top = 0;
	while (words-- > 0) {
		long next = va_arg(l, long);
		if (next > top) top = next;
	}
	LITTER();
	return top;
}
/* the registers from FROM on, x16 last; FROM is behind the named arguments and behind the result */
static void ask(int from, const word left[9])
{
	printf("%s;", way == came ? "back" : "lost");
	for (int i = from; i < 8; i++) printf(" x%d %lu", i, left[i]);
	printf(" x16 %lu\n", left[8]);
}
int toll(int, ...), strike(int, ...), cable(int, ...), account(int, ...), urgent(int, ...);
int main(void)
{
	static const word stack[4] = { 8, 9, 1, 2 };
	word left[9];
	struct sheet s = { 0, 0, 0, 0, 0 };
	ring_up(toll, (const word[8]){ 9, 1, 2, 3, 4, 5, 6, 7 }, stack, 0, left);
	printf("toll %ld, ", (long)left[0]); ask(1, left);
	ring_up(toll, (const word[8]){ 0, 11, 12, 13, 14, 15, 16, 17 }, stack, 0, left);
	printf("toll %ld, ", (long)left[0]); ask(1, left);
	ring_up(strike, (const word[8]){ 100, 30, 6, 1, 2, 3, 4, 5 }, stack, 0, left);
	printf("strike %ld, ", tape); ask(3, left);
	ring_up(cable, (const word[8]){ 7, 8, 1, 2, 3, 9, 5, 6 }, stack, 0, left);
	printf("cable %ld %ld, ", (long)left[0], (long)left[1]); ask(2, left);
	ring_up(account, (const word[8]){ 3, 4, 5, 7, 6, 5, 4, 3 }, stack, &s, left);
	printf("account %ld %ld %d %d %d, ", s.sum, s.top, s.zone, s.clerk, s.hour); ask(4, left);
	ring_up(urgent, (const word[8]){ 2, 3, 1, 2, 3, 14, 15, 16 }, stack, 0, left);
	printf("urgent %ld, %s\n", (long)left[0], way == came ? "back" : "lost");
	return 0;
}
