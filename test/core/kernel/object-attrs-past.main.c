/* object-attrs-past.c's hosted harness (core-kernel c2r-objects-judge): each question in a process of its own. Arbace's own, EPL-1.0. */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
struct four { unsigned long w[4]; };
struct four from = { { 1, 2, 3, 4 } }, to;
int other_number = 7;
extern int label_s __attribute__((weak));
__attribute__((ms_abi)) int copied(int, int);
__attribute__((ms_abi)) int other_way(int a, int b) { return a * 10 + b; }
int ask_copied(void), trapping(int), ask_other(void), read_number(void), hardly(int);

long second_changed(void);	/* 1 when second(to, from) changed xmm0 */
long later_left(void);		/* the registers later(1) left, together */
__asm__(".text\n"
	"second_changed:\n\tsubq $8, %rsp\n\tmovl $99, %eax\n\tmovq %rax, %xmm0\n\tleaq to(%rip), %rdi\n\tleaq from(%rip), %rsi\n"
	"\tcall second\n\tmovq %xmm0, %rdx\n\txorl %eax, %eax\n\tcmpq $99, %rdx\n\tsetne %al\n\taddq $8, %rsp\n\tret\n"
	"later_left:\n\tsubq $8, %rsp\n\tmovl $1, %edi\n\tmovl $77, %ecx\n\tmovl $77, %edx\n\tmovl $77, %esi\n\tmovl $77, %r8d\n"
	"\tmovl $77, %r9d\n\tmovl $77, %r10d\n\tmovl $77, %r11d\n\tcall later\n\tmovq %rcx, %rax\n\torq %rdx, %rax\n\torq %rsi, %rax\n"
	"\torq %rdi, %rax\n\torq %r8, %rax\n\torq %r9, %rax\n\torq %r10, %rax\n\torq %r11, %rax\n\taddq $8, %rsp\n\tret\n");

static long copied_(void) { return copied(2, 3); }		/* 23 */
static long ask_copied_(void) { return ask_copied(); }		/* 35 */
static long trapping_(void) { return trapping(INT_MAX) < 0; }	/* ended by a signal */
static long second_(void) { return second_changed() * 10000 + to.w[0] * 1000 + to.w[1] * 100 + to.w[2] * 10 + to.w[3]; }	/* 1234 */
static long other_(void) { return ask_other(); }		/* 8 */
static long label_(void) { return (&label_s ? label_s : 0) * 10 + read_number(); }	/* 55 */
static long hardly_(void) { return hardly(1); }			/* 3 */
static void run(const char *name, long (*f)(void))
{
	int st;
	pid_t p = fork();
	if (!p) { printf("%s %ld\n", name, f()); _exit(0); }
	if (p < 0 || waitpid(p, &st, 0) != p) exit(2);
	if (WIFSIGNALED(st)) printf("%s: ended by a signal\n", name);
}
int main(void)
{
	setvbuf(stdout, 0, _IONBF, 0);
	run("copied", copied_);
	run("ask_copied", ask_copied_);
	run("trapping", trapping_);
	run("second", second_);
	run("later", later_left);	/* 0 */
	run("ask_other", other_);
	run("label", label_);
	run("hardly", hardly_);
	return 0;
}
