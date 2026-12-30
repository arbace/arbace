/* calls from a statement printed as Rust's asm! (doc/core/SPEC.md §15.32): a routine that keeps its registers, one of a family by an operand's
   size, one with a result in each of two fixed registers, a function through a pointer in memory.
   Judged against gcc's object of this file, linked with object-asm-call.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: call twice_4 */
/* c2r-text: out("r11") _ */
/* c2r-no-text: c2r_asm_ */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-clobber */
register unsigned long stack_pointer __asm__("rsp");

volatile int noted;

__asm__(".pushsection .text\n"
	".globl note_all_kept\n.type note_all_kept, @function\n"
	"note_all_kept:\n\tincl noted(%rip)\n\tret\n.size note_all_kept, . - note_all_kept\n"
	".globl twice_1\ntwice_1:\n\taddb %al, %al\n\tret\n"
	".globl twice_2\ntwice_2:\n\taddw %ax, %ax\n\tret\n"
	".globl twice_4\ntwice_4:\n\taddl %eax, %eax\n\tret\n"
	".globl twice_8\ntwice_8:\n\taddq %rax, %rax\n\tret\n"
	".globl share_4\nshare_4:\n\tpushq %rdx\n\txorl %edx, %edx\n\tdivl %ecx\n\tmovl %edx, %ecx\n\tpopq %rdx\n\tret\n"
	".popsection\n");

void note(void)
{
	__asm__ __volatile__("call note_all_kept" : "+r"(stack_pointer));
}

#define TWICE(name, type)								\
type name(type x)								\
{											\
	type r;										\
	__asm__ __volatile__("call twice_%c[size]"					\
			     : "=a"(r), "+r"(stack_pointer) : "0"(x), [size] "i"(sizeof(type)));	\
	return r;									\
}
TWICE(twice_byte, unsigned char)
TWICE(twice_short, unsigned short)
TWICE(twice_int, unsigned)
TWICE(twice_long, unsigned long)

/* so many sweets for so many children: what each has comes back in one register, what is left where the children went in */
unsigned share(unsigned sweets, unsigned children, unsigned *left)
{
	long each = (long)sweets;
	register unsigned rest __asm__("ecx");
	__asm__ __volatile__("call share_%c[size]" : "+r"(stack_pointer), [rest] "=r"(rest), "+a"(each) : "c"(children), [size] "i"(sizeof *left) : "memory", "cc");
	*left = rest;
	return (unsigned)each;
}

static long triple(long x) { return 3 * x; }

struct ops { long (*op)(long); };
struct ops ops = { triple };

long apply(long x)
{
	long r;
	__asm__ __volatile__("call *%[op]"
			     : "=a"(r), "+D"(x), "+r"(stack_pointer) : [op] "m"(ops.op)
			     : "memory", "cc", "rsi", "rdx", "rcx", "r8", "r9", "r10", "r11");
	return r;
}
