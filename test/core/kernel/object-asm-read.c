/* asm statements printed as Rust's asm! (doc/core/SPEC.md §15.32, §15.34) as their reading of 2026-12-26 found them wrong: a number of bytes
   written before a memory operand (`4%0`); an operand the template does not name, evaluated all the same, its effects too, a local's address
   among them; operands named as a function and an object of the unit; a static only the text of a statement, or of a file-scope one, writes; an
   empty template's operands, evaluated before the barrier; the stack pointer an output, a call the text need not show; a _Bool in a register
   named wider, or by its high half: its low byte alone is the value; a register variable's `%` before its register's name; an asm goto in the
   scope of an object with a cleanup, by a label of that scope.
   Judged against gcc's object of this file, linked with object-asm-read.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: asm-digit */
/* c2r-mutant: asm-unnamed */
/* c2r-mutant: asm-place-names */
/* c2r-mutant: asm-text-static */
/* c2r-mutant: asm-text-const */
/* c2r-text: static fixed: [i32; 2] */
/* c2r-mutant: asm-empty */
/* c2r-mutant: asm-bool-wide */
/* c2r-text: asm!("# {o0}", o0 = in(reg) */
/* c2r-text: asm!("nop", options(att_syntax)) */
/* c2r-no-text: c2r_stmt_ */
unsigned high(unsigned long *p)
{
	unsigned r;
	__asm__("movl 4%1, %0" : "=r"(r) : "m"(*p));
	return r;
}

void set_high(unsigned long *p, unsigned v)
{
	__asm__("movl %1, 4%0\n\taddl $1, 4+%0" : "+m"(*p) : "r"(v));
}

static int calls;
static int next(void) { return ++calls; }
static int row[4];
int unnamed(void)
{
	__asm__ volatile("nop" : : "r"(next()));
	__asm__ volatile("nop" : : "m"(row[next()]));
	__asm__ volatile("nop" : "=m"(row[next() & 3]));
	__asm__ volatile("" : : "r"(next()) : "memory");
	return calls;
}

/* a row of pegs turned round, then shown to a statement without an instruction: where it lies and how many pegs it has, neither named in the text */
static inline void shown(const void *row, int pegs) { __asm__ volatile("" : : "r"(row), "r"(pegs) : "memory"); }
int turned(int first)
{
	char pegs[9];
	for (int i = 0; i < 9; i++)
		pegs[i] = first * i - 4;
	int before = pegs[first & 7];
	for (int i = 0; i < 4; i++) {
		char left = pegs[i];
		pegs[i] = pegs[8 - i];
		pegs[8 - i] = left;
	}
	shown(pegs, 9);
	return before * 1000 + pegs[first & 7] - pegs[8];
}

static int val = 3;
static int old(void) { return val; }
int named(int k)
{
	int r;
	__asm__("leal 1(%q[val]), %[old]" : [old] "=r"(r) : [val] "r"(k));
	return r + old();
}

/* (used: without it gcc takes a static no C statement writes for a constant) */
static int by_text __attribute__((used)), by_file __attribute__((used)) = 2;
int texts(void)
{
	__asm__("movl $5, by_text(%%rip)" : : : "memory");
	return by_text;
}
/* a volatile one: gcc keeps it, and in memory that is written, without `used`; and a const one, which a text may only read */
static volatile int by_text_too = 3;
int texts_too(void)
{
	__asm__("movl $6, by_text_too(%%rip)" : : : "memory");
	return by_text_too;
}
static const int fixed[2] __attribute__((used)) = { 5, 8 };
int text_reads(void)
{
	int r;
	__asm__("movl fixed+4(%%rip), %0" : "=r"(r));
	return r;
}
extern void set_by_file(void);
__asm__(".pushsection .text\n.globl set_by_file\nset_by_file:\n\tmovl $9, by_file(%rip)\n\tret\n.popsection");
int files(void)
{
	set_by_file();
	return by_file;
}

register unsigned long stack __asm__("rsp");
void needs_frame(void) { __asm__ volatile("nop" : "+r"(stack)); }

_Bool low(int a, int b)
{
	_Bool r;
	__asm__("movl $256, %k0\n\tcmpl %2, %1\n\tsete %0" : "=&Q"(r) : "r"(a), "r"(b));
	return r;
}

_Bool tied(int a)
{
	_Bool r;
	__asm__("andb $1, %b0" : "=r"(r) : "0"(a));
	return r;
}

int in_d(int v)
{
	register int d __asm__("%edx") = v;
	__asm__("incl %0" : "+r"(d) : "i"(&by_text), "i"(7));
	return d;
}

static int undone;
static void undo(int *p) { undone += *p; }
int scoped(int v)
{
	{
		int x __attribute__((__cleanup__(undo))) = v;
		{
			__label__ near;
			__asm__ goto("testl %0, %0; jz %l1" : : "r"(v) : "cc" : near);
			if (0) { near: goto far; }
		}
		x += 10;
	}
	return undone;
far:
	return undone - 1;
}

/* an asm goto that gives a value too, by both ways out */
int both_ways(unsigned long *p)
{
	int r;
	_Bool b;
	__asm__ goto("movl 4%2, %0; movl $256, %k1; testl %0, %0; sete %b1; js %l[less]"
		     : "=&r"(r), "=&Q"(b) : "m"(*p), "r"(next()), "m"(row[next() & 3]) : "cc" : less);
	return r * 2 + b;
less:
	return b ? 1000 : -r + calls * 100;
}
