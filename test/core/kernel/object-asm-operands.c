/* the operand rules of asm statements printed as Rust's asm! (doc/core/SPEC.md §15.32), a function each: an output's address computed
   once and before the statement; a _Bool, a volatile and a function pointer's object; a tied input of another width; a byte named
   by a wider register and by its high half; AT&T's side of {att|intel}; constants bare, negated and sign-extended; a function's and an
   object's symbol; a register variable; rbx given, taken and clobbered beside operands of any register; the flags pushed; a
   register's bare name; an output the template does not name; arrays; a value
   hidden by an empty template; the second word of an object in memory; a function that holds
   one statement a rule covers and one that none does.
   Judged against gcc's object of this file, linked with object-asm-operands.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: sym */
/* c2r-text: o0 = out(reg) */
/* c2r-text: asm!("# {o0}", o0 = inout(reg) */
/* c2r-text: c2r_stmt_ */
/* c2r-no-text: c2r_asm_ */
/* c2r-mutant: asm-imm */
/* c2r-text: "testq %rsp, %rsp", options */
/* c2r-text: inout("rax") */
/* c2r-mutant: asm-late */
/* c2r-text: "leaq 5(%r11,%r11), %r11" */
/* c2r-mutant: asm-percent */
/* c2r-mutant: asm-same */
/* c2r-mutant: asm-basic */
int *next(int **at, int v)
{
	__asm__("leal 1(%q1), %0" : "=r"(*(*at)++) : "r"((long)v));
	return *at;
}

struct node { struct node *to; long n; };
/* the second output's address is p's before the first output changes p */
long two(struct node *p, struct node *q)
{
	__asm__("movq %2, %0\n\tmovl $5, %k1" : "=&a"(p), "=&d"(p->n) : "r"(q));
	return p->n;
}

void set_flag(_Bool *to, int a, int b)
{
	__asm__("cmpl %2, %1" : "=@ccl"(*to) : "r"(a), "r"(b));
}
_Bool turn(_Bool b)
{
	__asm__("xorb $1, %0" : "+q"(b));
	return b;
}
void bump(volatile int *p)
{
	__asm__ __volatile__("incl %0" : "+r"(*p));
}
typedef long (*fn)(long);
fn same(fn f)
{
	fn g;
	__asm__("movq %1, %0" : "=r"(g) : "r"(f));
	return g;
}

/* a narrow input in a wide output's register, and a wide one in a narrow output's */
long widened(int c) { long r; __asm__("movslq %k0, %0\n\taddq $1, %0" : "=r"(r) : "0"(c)); return r; }
int narrowed(long c) { int r; __asm__("shrq $32, %q0" : "=r"(r) : "0"(c)); return r; }

unsigned bytes(unsigned char c, unsigned w)
{
	unsigned r, h;
	__asm__("movzbl %1, %0\n\tshll $8, %k0" : "=r"(r) : "q"(c));
	__asm__("movzbl %h1, %0" : "=&r"(h) : "Q"(w));
	__asm__("addl %k1, %0" : "+r"(r) : "r"(c));
	return r + h;
}

int dialects(int a) { __asm__("{addl %1, %0|add %0, %1}" : "+r"(a) : "ri"(40 + 2)); return a; }

enum { STEP = 24 };
long constants(long a)
{
	__asm__("leaq %c1(%0), %0\n\taddq %2, %0" : "+r"(a) : "i"(STEP), "e"(-3));
	__asm__("subq $%n1, %0" : "+r"(a) : "i"(7));
	__asm__("addl %1, %k0" : "+r"(a) : "i"((unsigned)-2));
	return a;
}

static int cell = 11;
int other[4] = { 1, 2, 3, 4 };
static int answer(void) { return 42; }
int symbols(void)
{
	int r, s, t;
	const void *p;
	__asm__ __volatile__("call %P1" : "=a"(r) : "i"(answer) : "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "memory");
	__asm__("movl %a1, %0" : "=r"(s) : "i"(&cell));
	__asm__("leaq %c1(%%rip), %0" : "=r"(p) : "i"(other));
	__asm__("movl 4(%1), %0" : "=r"(t) : "r"(p));
	return r + s + t;
}

long third(long a, long b)
{
	long r;
	register long c __asm__("r10") = a * b;
	__asm__("leaq (%%r10,%%r10,2), %0" : "=r"(r) : "r"(c));
	return r;
}

/* rbx: an output beside two addresses, an input beside an output, a clobber beside both */
void leaf(unsigned n, unsigned *vendor, unsigned *most)
{
	__asm__ __volatile__("cpuid" : "=a"(*most), "=b"(*vendor), "=d"(n), "+c"(n) : "0"(0));
}
long through(long a, long *b, long c)
{
	__asm__("addq (%1), %0\n\taddq %2, %0" : "+b"(a) : "r"(b), "r"(c));
	return a;
}
long spoiled(long a, long b)
{
	long r;
	__asm__("movq %1, %%rbx\n\timulq %2, %%rbx\n\tmovq %%rbx, %0" : "=r"(r) : "r"(a), "r"(b) : "rbx");
	return r;
}

long carry(int a, int b)
{
	unsigned long flags;
	__asm__ __volatile__("cmpl %2, %1\n\tpushf\n\tpop %0" : "=rm"(flags) : "r"(a), "r"(b));
	return flags & 1;
}
long bare(long a) { long r; __asm__("movq %%%V1, %0" : "=r"(r) : "r"(a)); return r; }
int kept(int a) { int r; __asm__("" "nop" : "=r"(r) : "0"(a)); return r; }

/* a value hidden from the compiler: an empty template, the output tied to a cast */
#define HIDDEN(p, by) ({							\
	long place_;								\
	__asm__("" : "=r"(place_) : "0"((const char *)(p) + (long)(by)));	\
	(__typeof__(p))place_; })
int hidden(int *p) { return *HIDDEN(p, sizeof(int)); }

/* a basic statement: no operand, its % no escape */
int basic(int a) { __asm__("testq %rsp, %rsp"); return a + 1; }

/* a register's name with its percent sign, in a variable's declaration and a clobber */
long percent(long a)
{
	register long value __asm__("%rax") = a;
	register long other __asm__("%rdx");
	__asm__("leaq 3(%0), %1\n\tmovq $0, %%rcx" : "+r"(value), "=r"(other) : : "%rcx");
	return value * 100 + other;
}

/* one register variable an operand of both lists: the output's own value, read by a second name */
long twice_read(long a)
{
	register long value __asm__("r11") = a;
	__asm__("leaq 5(%[again],%[again]), %0" : "+r"(value) : [again] "r"(value) : "cc");
	return value;
}

struct wide { long a[4]; };
long arrays(struct wide *w)
{
	long own[2] = { 5, 6 }, r, s;
	__asm__("movq 8(%1), %0" : "=r"(r) : "r"(own), "m"(own));
	__asm__("movq %H1, %0" : "=r"(s) : "m"(*w));
	return r * 100 + s;
}

/* an early output beside an input the statement reads after it */
long early(long a, long b)
{
	long r;
	__asm__("movq %1, %0\n\taddq %2, %0\n\taddq %1, %0" : "=&r"(r) : "r"(a), "r"(b));
	return r + a + b;
}

static double half(double x) { return x / 2; }
double (*mixed_fn)(double);
double mixed(double x, int *n)
{
	mixed_fn = half;
	x = half(x);
	__asm__("incl %0" : "+m"(*n));
	__asm__("fsqrt\n\tnop" : "+t"(x));
	return x;
}
