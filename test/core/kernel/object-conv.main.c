/* object-conv.c's hosted harness (core-kernel c2r-objects-judge): each function entered by assembly that knows which registers it may
   change, in a process of its own. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
volatile int seen;
int bump(int a) { return a + 1; }
void look(void *p) { seen = (int)((unsigned long)p & 15); }
struct four { unsigned long w[4]; };
struct four from = { { 1, 2, 3, 4 } }, to;
int again(int);

long keeps_changed(void);	/* how many registers keeps(5) changed */
long gate_left(void);		/* the stack pointer after gate, less what iretq loads */
long cleared_left(void);	/* the registers cleared(1) left, together */
long general_changed(void);	/* 1 when general(to, from) changed xmm0 */
void loose_entered(void);	/* loose() with the stack 8 bytes off */
long bare_got(void);		/* bare() with 321 above its return address */
long caller_changed(void);	/* how many of the registers a call keeps caller() changed */
__asm__(".text\n"
	"keeps_changed:\n\tpushq %rbx\n\tmovl $5, %edi\n\tmovl $11, %eax\n\tmovl $12, %ecx\n\tmovl $13, %edx\n\tmovl $14, %esi\n"
	"\tmovl $15, %r8d\n\tmovl $16, %r9d\n\tmovl $17, %r10d\n\tmovl $18, %r11d\n\tcall keeps\n\txorl %ebx, %ebx\n"
	"\tcmpq $11, %rax\n\tje 1f\n\tincl %ebx\n1:\tcmpq $12, %rcx\n\tje 1f\n\tincl %ebx\n1:\tcmpq $13, %rdx\n\tje 1f\n\tincl %ebx\n"
	"1:\tcmpq $14, %rsi\n\tje 1f\n\tincl %ebx\n1:\tcmpq $15, %r8\n\tje 1f\n\tincl %ebx\n1:\tcmpq $16, %r9\n\tje 1f\n\tincl %ebx\n"
	"1:\tcmpq $17, %r10\n\tje 1f\n\tincl %ebx\n1:\tcmpq $18, %r11\n\tje 1f\n\tincl %ebx\n1:\tcmpq $5, %rdi\n\tje 1f\n\tincl %ebx\n"
	"1:\tmovl %ebx, %eax\n\tpopq %rbx\n\tret\n"
	"gate_left:\n\tpushq %rbx\n\tmovq %rsp, %rbx\n\tandq $-16, %rsp\n\tmovl %ss, %eax\n\tpushq %rax\n\tpushq %rbx\n\tpushfq\n"
	"\tmovl %cs, %eax\n\tpushq %rax\n\tleaq 1f(%rip), %rax\n\tpushq %rax\n\tjmp gate\n"
	"1:\tmovq %rsp, %rax\n\tsubq %rbx, %rax\n\tmovq %rbx, %rsp\n\tpopq %rbx\n\tret\n"
	"cleared_left:\n\tsubq $8, %rsp\n\tmovl $1, %edi\n\tmovl $77, %ecx\n\tmovl $77, %edx\n\tmovl $77, %esi\n\tmovl $77, %r8d\n"
	"\tmovl $77, %r9d\n\tmovl $77, %r10d\n\tmovl $77, %r11d\n\tcall cleared\n\tmovq %rcx, %rax\n\torq %rdx, %rax\n\torq %rsi, %rax\n"
	"\torq %rdi, %rax\n\torq %r8, %rax\n\torq %r9, %rax\n\torq %r10, %rax\n\torq %r11, %rax\n\taddq $8, %rsp\n\tret\n"
	"general_changed:\n\tsubq $8, %rsp\n\tmovl $99, %eax\n\tmovq %rax, %xmm0\n\tleaq to(%rip), %rdi\n\tleaq from(%rip), %rsi\n"
	"\tcall general\n\tmovq %xmm0, %rdx\n\txorl %eax, %eax\n\tcmpq $99, %rdx\n\tsetne %al\n\taddq $8, %rsp\n\tret\n"
	"loose_entered:\n\tsubq $16, %rsp\n\tcall loose\n\taddq $16, %rsp\n\tret\n"
	"caller_changed:\n\tpushq %rbx\n\tpushq %rbp\n\tpushq %r12\n\tpushq %r13\n\tpushq %r14\n\tpushq %r15\n\tsubq $8, %rsp\n"
	"\tmovl $21, %ebx\n\tmovl $22, %ebp\n\tmovl $23, %r12d\n\tmovl $24, %r13d\n\tmovl $25, %r14d\n\tmovl $26, %r15d\n\tcall caller\n\txorl %eax, %eax\n"
	"\tcmpq $21, %rbx\n\tje 1f\n\tincl %eax\n1:\tcmpq $22, %rbp\n\tje 1f\n\tincl %eax\n1:\tcmpq $23, %r12\n\tje 1f\n\tincl %eax\n"
	"1:\tcmpq $24, %r13\n\tje 1f\n\tincl %eax\n1:\tcmpq $25, %r14\n\tje 1f\n\tincl %eax\n1:\tcmpq $26, %r15\n\tje 1f\n\tincl %eax\n"
	"1:\taddq $8, %rsp\n\tpopq %r15\n\tpopq %r14\n\tpopq %r13\n\tpopq %r12\n\tpopq %rbp\n\tpopq %rbx\n\tret\n"
	"bare_got:\n\tpushq $321\n\tcall bare\n\taddq $8, %rsp\n\tret\n"
	/* setjmp and longjmp under other names, one buffer */
	".globl come_back\ncome_back:\n\tmovq (%rsp), %rdx\n\tmovq %rdx, back(%rip)\n\tmovq %rbx, back+8(%rip)\n\tmovq %rbp, back+16(%rip)\n"
	"\tmovq %r12, back+24(%rip)\n\tmovq %r13, back+32(%rip)\n\tmovq %r14, back+40(%rip)\n\tmovq %r15, back+48(%rip)\n"
	"\tleaq 8(%rsp), %rdx\n\tmovq %rdx, back+56(%rip)\n\txorl %eax, %eax\n\tret\n"
	".globl go_back\ngo_back:\n\tmovl %edi, %eax\n\tmovq back+8(%rip), %rbx\n\tmovq back+16(%rip), %rbp\n\tmovq back+24(%rip), %r12\n"
	"\tmovq back+32(%rip), %r13\n\tmovq back+40(%rip), %r14\n\tmovq back+48(%rip), %r15\n\tmovq back+56(%rip), %rsp\n\tjmp *back(%rip)\n"
	/* changes every register a call may otherwise rely on */
	".globl trample\ntrample:\n\tmovl $7000, %ebx\n\tmovl $7000, %ebp\n\tmovl $7000, %r12d\n\tmovl $7000, %r13d\n\tmovl $7000, %r14d\n"
	"\tmovl $7000, %r15d\n\tret\n"
	".local back\n.comm back, 64, 8\n");

static long keeps_(void) { return keeps_changed() * 100 + seen; }	/* 0 and 6+7 = 13 */
static long gate_(void) { long l = gate_left(); return l * 1000 + seen; }	/* 0 and 100 */
static long general_(void) { return general_changed() * 10000 + to.w[0] * 1000 + to.w[1] * 100 + to.w[2] * 10 + to.w[3]; }	/* 1234 */
static long loose_(void) { loose_entered(); return seen; }	/* 0 */
static long again_(void) { return again(1); }	/* 1*1 + 2*2 + .. + 9*9 + 3000 = 3285 */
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
	run("keeps", keeps_);
	run("gate", gate_);
	run("cleared", cleared_left);	/* 0 */
	run("general", general_);
	run("loose", loose_);
	run("bare", bare_got);		/* 321 */
	run("again", again_);
	run("caller", caller_changed);	/* 0 */
	return 0;
}
