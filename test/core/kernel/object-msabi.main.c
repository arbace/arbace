/* object-msabi.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#define MS __attribute__((ms_abi))
typedef unsigned long u64;
struct pair { int lo, hi; };
struct odd { char c[3]; };
struct big { u64 a, b, c; };
typedef u64 MS visit_t(u64, void *);
struct table {
	u64 (MS *sum)(u64, u64, u64, u64, u64, u64);
	double (MS *mix)(double, int, double, int, double);
	struct pair (MS *swap)(struct pair, struct odd);
	struct big (MS *grow)(struct big, int);
	u64 (MS *each)(visit_t *, void *);
	u64 (*plain)(u64, u64);
};
u64 call_sum(struct table *), call_grow(struct table *), call_each(struct table *), call_plain(struct table *), call_cast(void *);
double call_mix(struct table *);
int call_swap(struct table *), call_gather(void), call_loose(int);
u64 MS entry(u64, u64);
u64 MS seven(u64, u64, u64, u64, u64, double, struct big);
visit_t *pick(int);
int packed3(int), more(int), plainly(int);

/* the convention by the registers' names, no compiler between.
   asm_sum: a in rcx, b in rdx, c in r8, d in r9, e and f above the caller's 32 bytes, which it writes; a + 2b + 3c + 4d + 5e + 6f.
   probe(fn, a, b): calls fn(a, b); 1000000 more when fn did not keep rsi and rdi. */
u64 MS asm_sum(u64, u64, u64, u64, u64, u64);
u64 probe(void *fn, u64 a, u64 b);
__asm__(".text\n"
	"asm_sum:\n\tmovq %rcx, 8(%rsp)\n\tmovq %rdx, 16(%rsp)\n\tmovq %r8, 24(%rsp)\n\tmovq %r9, 32(%rsp)\n"
	"\tleaq (%rcx,%rdx,2), %rax\n\tleaq (%r8,%r8,2), %r10\n\taddq %r10, %rax\n\tleaq (%rax,%r9,4), %rax\n"
	"\timulq $5, 40(%rsp), %r10\n\taddq %r10, %rax\n\timulq $6, 48(%rsp), %r10\n\taddq %r10, %rax\n\tret\n"
	"probe:\n\tsubq $40, %rsp\n\tmovq %rdi, %rax\n\tmovq %rsi, %rcx\n\tmovl $0x1111, %esi\n\tmovl $0x2222, %edi\n\tcall *%rax\n"
	"\tcmpq $0x1111, %rsi\n\tjne 1f\n\tcmpq $0x2222, %rdi\n\tje 2f\n1:\taddq $1000000, %rax\n2:\taddq $40, %rsp\n\tret\n");

static double MS mix(double a, int b, double c, int d, double e) { return a + 10 * b + 100 * c + 1000 * d + 10000 * e; }
static struct pair MS swap(struct pair p, struct odd o) { struct pair r = { p.hi + o.c[2], p.lo + o.c[0] }; return r; }
static struct big MS grow(struct big b, int by) { b.a *= by; b.b *= by; b.c *= by; return b; }
static u64 MS each(visit_t *f, void *p) { f(1, p); f(2, p); return f(3, p); }
static u64 plain(u64 a, u64 b) { return a - b; }
u64 own(u64 a, u64 b) { return a * 3 - b; }
int MS loose(int a, int b) { return a * 10 + b; }
int MS gather(int n, ...)
{
	__builtin_ms_va_list ap;
	int r;
	__builtin_ms_va_start(ap, n);
	r = n * 1000 + __builtin_va_arg(ap, int);
	r += (int)(__builtin_va_arg(ap, double) * 100);
	r += (int)__builtin_va_arg(ap, long) * 10000;
	__builtin_ms_va_end(ap);
	return r;
}

int main(void)
{
	struct table t = { asm_sum, mix, swap, grow, each, plain };
	struct big b = { 0, 0, 7 };
	u64 total = 100;
	setvbuf(stdout, 0, _IONBF, 0);
	printf("sum %lu\n", call_sum(&t));		/* 1+4+9+16+25+36 = 91 */
	printf("cast %lu\n", call_cast((void *)asm_sum));	/* 6+10+12+12+10+6 = 56 */
	printf("mix %g\n", call_mix(&t));		/* 1.5+20+325+4000+50000 = 54346.5 */
	printf("swap %d\n", call_swap(&t));		/* (40+5)*100 + (3+1) = 4504 */
	printf("grow %lu\n", call_grow(&t));		/* 2+40+600+1 = 643 */
	printf("each %lu\n", call_each(&t));		/* 5+1+2+3 = 11: 11011 */
	printf("plain %lu\n", call_plain(&t));		/* 5*10 + 5 = 55 */
	printf("gather %d\n", call_gather());		/* 3000+10+250+70000 = 73260 */
	printf("loose %d\n", call_loose(7));		/* 75 */
	printf("entry %lu\n", probe((void *)entry, 9, 4));	/* (27-4)*2+9 = 55 */
	printf("visit %lu\n", probe((void *)pick(1), 8, (u64)&total));	/* 108 */
	printf("total %lu\n", total);			/* 108 */
	printf("seven %lu\n", seven(1, 2, 3, 4, 5, 6.0, b));	/* 7654321 */
	printf("rest %d %d %d\n", packed3(1), more(1), plainly(1));	/* 4 5 6 */
	return 0;
}
