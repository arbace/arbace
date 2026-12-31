/* Functions of variable arguments that leave no register as they used it: compiled with `-fzero-call-used-regs=used-gpr` for aarch64. Each starts its list, hands it to the harness and notes its way back. What a call may leave anywhere has to be 0 when they return: x16, and those of x0 to x7 that no named argument takes and no result. There are one, three, two and four named arguments, and for a result a number, nothing, two words in x0 and x1, and a structure in memory. The last one, `urgent`, is let off by its attribute, and nothing is said of its registers: they may hold whatever the harness's function left there, or what they were called with.
   A telegraph office: words are counted and paid for. Judged with a64-vararg-cleared.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fzero-call-used-regs=used-gpr */
/* c2r-text: "bl {body}", "mov x16, 0", "mov x1, 0", "mov x2, 0", "mov x3, 0", "mov x4, 0", "mov x5, 0", "mov x6, 0", "mov x7, 0", "ldp x29, x30, [sp], 112", "ret", body = sym c2r_ra_toll) */
/* c2r-text: "bl {body}", "mov x16, 0", "mov x3, 0", "mov x4, 0", "mov x5, 0", "mov x6, 0", "mov x7, 0", "ldp x29, x30, [sp], 112", "ret", body = sym c2r_ra_strike) */
/* c2r-text: "bl {body}", "mov x16, 0", "mov x2, 0", "mov x3, 0", "mov x4, 0", "mov x5, 0", "mov x6, 0", "mov x7, 0", "ldp x29, x30, [sp], 112", "ret", body = sym c2r_ra_cable) */
/* c2r-text: "bl {body}", "mov x16, 0", "mov x4, 0", "mov x5, 0", "mov x6, 0", "mov x7, 0", "ldp x29, x30, [sp], 112", "ret", body = sym c2r_ra_account) */
/* c2r-text: "bl {body}", "ldp x29, x30, [sp], 112", "ret", body = sym c2r_ra_urgent) */
/* c2r-mutant: ra-clear-stored */
/* c2r-mutant: ra-clear-skip */
/* c2r-mutant: ra-clear */
typedef unsigned long word;
typedef __builtin_va_list list;
extern word way;                                /* where each function finds its way back */
extern long tape;                               /* what a function without a result leaves */
extern long read_on(int words, list l);         /* the harness's: the words that are left, one decimal place each */
extern long longest(int words, list l);
struct wire { long sum, top; };
struct sheet { long sum, top; int zone, clerk, hour; };

/* a number, from one named argument */
long toll(int words, ...)
{
	list l;
	long t;
	way = (word)__builtin_return_address(0);
	__builtin_va_start(l, words);
	t = read_on(words, l);
	__builtin_va_end(l);
	return t;
}
/* nothing, from three */
void strike(long from, long to, int words, ...)
{
	list l;
	__builtin_va_start(l, words);
	tape = read_on(words, l) + from * to;
	__builtin_va_end(l);
	way = (word)__builtin_return_address(0);
}
/* two words, in two registers, from two; the list is gone through twice */
struct wire cable(int zone, int words, ...)
{
	list l, again;
	struct wire w;
	__builtin_va_start(l, words);
	__builtin_va_copy(again, l);
	w.sum = read_on(words, l) - zone;
	w.top = longest(words, again);
	__builtin_va_end(again);
	__builtin_va_end(l);
	way = (word)__builtin_return_address(0);
	return w;
}
/* more than two words, in memory, from four */
struct sheet account(int zone, int clerk, int hour, int words, ...)
{
	struct sheet s = { 0, 0, zone, clerk, hour };
	list l;
	way = (word)__builtin_return_address(0);
	__builtin_va_start(l, words);
	s.sum = read_on(words, l);
	__builtin_va_end(l);
	__builtin_va_start(l, words);
	s.top = longest(words, l);
	__builtin_va_end(l);
	return s;
}
/* a number again, but this one is let off */
__attribute__((__zero_call_used_regs__("skip"))) long urgent(int zone, int words, ...)
{
	list l;
	long t;
	way = (word)__builtin_return_address(0);
	__builtin_va_start(l, words);
	t = read_on(words, l) * zone;
	__builtin_va_end(l);
	return t;
}
