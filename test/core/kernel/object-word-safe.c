/* A C name that is Rust's word before `fn`, `extern` and `static` alone, `safe` (doc/core/SPEC.md §15.24): written as it is everywhere, since the text
   read back holds no `r#` of it. A member, a parameter, a local, a static, a function, a label and an asm operand's name. Judged against
   gcc's object of this file (object-word-safe.main.c). Arbace's own, EPL-1.0. */
/* c2r-mutant: names-safe */
struct state { int safe; unsigned char *raw; };
extern int seen(int);
int member(struct state *s) { s->safe++; return s->safe; }
int given(int a, _Bool safe) { if (safe) return a; return seen(a) - safe; }
int local(int a)
{
	int safe;
	safe = a;
	safe += 2;
	{ int safe = 5; seen(safe); }
	return safe * 2;
}
static int counted(void) { static int safe = 3; safe++; return safe; }
int count(void) { return counted(); }
int safe(int a) { return a ^ 1; }
int called(int a) { int (*p)(int) = safe; return safe(a) + p(a); }
int jumps(int a) { if (a > 3) goto safe; a = seen(a); safe: return a; }
unsigned long operand(unsigned long safe)
{
	__asm__("addq $3, %[safe]" : [safe] "+r" (safe));
	return safe;
}
