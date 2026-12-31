/* object-vararg-cleared.c's harness. `serve` calls a function with numbers of the harness's in the six registers of the arguments, in r11 and in rax, and four more on the stack, and reads the eight registers back; the functions that read a list leave a number in each of the seven besides rax, so what's 0 afterwards was cleared by the unit; of r11 it's only asked that nothing of the function's own is in it. Each line has the result, whether the way back is the place behind the call, and the registers that are asked. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
struct ledger { long due, dearest; int day, till, hand; };
unsigned long left_by, came;
long drawer;
/* the registers as they're asked about: the six of the arguments, r11 and rax */
enum { RDI, RSI, RDX, RCX, R8, R9, R11, RAX, REGISTERS };
/* calls F with GIVEN in the six registers of the arguments and four words on the stack, numbers in r11 and rax, the lowest byte of rax 0, for there's no
   floating point; what the registers hold afterwards goes to LEFT */
void serve(void *f, const long given[6], const long stack[4], long left[REGISTERS]);
__asm__("	.text\n"
	"	.balign	16\n"
	"	.globl	serve\n"
	"serve:\n"
	"	pushq	%rbp\n"
	"	movq	%rsp, %rbp\n"
	"	pushq	%rbx\n"
	"	subq	$8, %rsp\n"
	"	movq	%rcx, %rbx\n"
	"	movq	%rdi, %r11\n"
	"	movq	%rsi, %r10\n"
	"	pushq	24(%rdx)\n"
	"	pushq	16(%rdx)\n"
	"	pushq	8(%rdx)\n"
	"	pushq	(%rdx)\n"
	"	leaq	1f(%rip), %rax\n"
	"	movq	%rax, came(%rip)\n"
	"	movq	(%r10), %rdi\n"
	"	movq	8(%r10), %rsi\n"
	"	movq	16(%r10), %rdx\n"
	"	movq	24(%r10), %rcx\n"
	"	movq	32(%r10), %r8\n"
	"	movq	40(%r10), %r9\n"
	"	movl	$0x7700, %eax\n"
	"	callq	*%r11\n"
	"1:	movq	%rdi, (%rbx)\n"
	"	movq	%rsi, 8(%rbx)\n"
	"	movq	%rdx, 16(%rbx)\n"
	"	movq	%rcx, 24(%rbx)\n"
	"	movq	%r8, 32(%rbx)\n"
	"	movq	%r9, 40(%rbx)\n"
	"	movq	%r11, 48(%rbx)\n"
	"	movq	%rax, 56(%rbx)\n"
	"	leaq	-8(%rbp), %rsp\n"
	"	popq	%rbx\n"
	"	popq	%rbp\n"
	"	retq\n");
/* gcc 15.2 clears the registers that a function's own instructions use, and r11 is none of them in these: it holds then what the function called left there. The Rust's entry uses it, and clears it. Both are right, a value of the function's own isn't */
#define LEFT_IN_R11 211
#define NUMBER_(n) #n
#define NUMBER(n) NUMBER_(n)
/* a call may leave anything behind; here it's a number in every register that's asked about, so that none is 0 by chance */
#define SPILL() __asm__ volatile("movl $201, %%edi\n\tmovl $202, %%esi\n\tmovl $203, %%edx\n\tmovl $204, %%ecx\n\tmovl $205, %%r8d\n\tmovl $206, %%r9d\n\tmovl $" NUMBER(LEFT_IN_R11) ", %%r11d" \
	: : : "rdi", "rsi", "rdx", "rcx", "r8", "r9", "r11")
long add_up(int things, va_list b)
{
	long t = 0;
	while (things-- > 0) t = t * 10 + va_arg(b, long);
	SPILL();
	return t;
}
long dearest(int things, va_list b)
{
	long top = 0;
	while (things-- > 0) {
		long next = va_arg(b, long);
		if (next > top) top = next;
	}
	SPILL();
	return top;
}
static const char *const names[REGISTERS] = { "rdi", "rsi", "rdx", "rcx", "r8", "r9", "r11", "eax" };
/* the registers of ASKED, in the order above */
static void ask(unsigned asked, const long left[REGISTERS])
{
	printf("%s;", left_by == came ? "back" : "lost");
	for (int i = 0; i < REGISTERS; i++)
		if (asked >> i & 1 && i != R11) printf(" %s %ld", names[i], i == RAX ? (long)(int)left[i] : left[i]);
	if (asked >> R11 & 1) printf(" r11 %s", left[R11] == 0 || left[R11] == LEFT_IN_R11 ? "nothing of the function's" : "something of the function's");
	printf("\n");
}
#define BIT(r) (1u << (r))
int ring_in(int, ...), put_away(int, ...), write_out(int, ...), evening(int, ...), on_credit(int, ...);
int main(void)
{
	static const long stack[4] = { 7, 8, 9, 1 };
	long left[REGISTERS];
	struct ledger l = { 0, 0, 0, 0, 0 };
	serve(ring_in, (const long[6]){ 8, 2, 3, 4, 5, 6 }, stack, left);
	printf("ring_in %ld, ", left[RAX]); ask(BIT(RSI) | BIT(RDX) | BIT(RCX) | BIT(R8) | BIT(R9) | BIT(R11), left);
	serve(ring_in, (const long[6]){ 0, 12, 13, 14, 15, 16 }, stack, left);
	printf("ring_in %ld, ", left[RAX]); ask(BIT(RSI) | BIT(RDX) | BIT(RCX) | BIT(R8) | BIT(R9) | BIT(R11), left);
	serve(put_away, (const long[6]){ 5000, 200, 4, 1, 2, 3 }, stack, left);
	printf("put_away %ld, ", drawer); ask(BIT(RCX) | BIT(R8) | BIT(R9) | BIT(R11) | BIT(RAX), left);
	serve(write_out, (const long[6]){ 5, 6, 3, 9, 4, 1 }, stack, left);
	printf("write_out %ld %ld, ", left[RAX], left[RDX]); ask(BIT(RCX) | BIT(R8) | BIT(R9) | BIT(R11), left);
	serve(evening, (const long[6]){ (long)&l, 21, 2, 3, 5, 6 }, stack, left);
	printf("evening %ld %ld %d %d %d, ", l.due, l.dearest, l.day, l.till, l.hand); ask(BIT(R8) | BIT(R9) | BIT(R11), left);
	serve(on_credit, (const long[6]){ 3, 12, 1, 0, 5, 14 }, stack, left);
	printf("on_credit %ld, %s\n", left[RAX], left_by == came ? "back" : "lost");
	return 0;
}
