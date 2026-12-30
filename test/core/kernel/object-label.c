/* A declaration whose asm label is another function's symbol (doc/core/SPEC.md §15.54): a call and an address of it are the symbol's,
   beside an inline function of the symbol's name that checks its argument first and makes no symbol (§15.37). object-label.main.c is
   the unit that defines the symbols. Judged against gcc's object of this file: its symbols defined and undefined, and the run.
   Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-mutant: asm-label */
/* c2r-text: #[link_name = "depth"] */
#define WRAP extern inline __attribute__((__always_inline__, __gnu_inline__))
/* a gauge on a pier, a number for each hour of twelve. The wrapper, and what it wraps: an hour before now is turned round, and told of */
extern void turned(int hour);
extern int true_depth(const int *gauge, int hour) __asm__("depth");
WRAP int depth(const int *gauge, int hour)
{
	if (hour < 0) {
		turned(hour);
		hour = -hour;
	}
	return true_depth(gauge, hour) - 1;
}
int depth_called(const int *gauge, int hour) { return depth(gauge, hour); }
int depth_plain(const int *gauge, int hour) { return true_depth(gauge, hour); }
/* an address, of either name, is the symbol's; in a table too */
int (*depth_address(void))(const int *, int) { return depth; }
int (*true_address(void))(const int *, int) { return true_depth; }
int (*const depth_table[2])(const int *, int) = { depth, true_depth };

/* a wrapper that calls another wrapper, and the label written in two strings; at an hour no day has it stops, by a function that never returns */
extern void no_such_hour(int hour) __attribute__((__noreturn__));
extern long true_tide(const int *gauge, int from, int hours) __asm__("ti" "de");
WRAP long tide(const int *gauge, int from, int hours)
{
	if (from > 23)
		no_such_hour(from);
	return true_tide(gauge, from, hours) * 100 + depth(gauge, from - hours);
}
long tide_called(const int *gauge, int from, int hours) { return tide(gauge, from, hours); }

/* one symbol declared with two types */
extern int as_int(int) __asm__("same");
extern unsigned as_unsigned(unsigned) __asm__("same");
int same_int(int a) { return as_int(a) - as_int(-1); }
unsigned same_unsigned(unsigned a) { return as_unsigned(a) / 2; }

/* the unit that defines the real function: after the wrapper, whose body is gone, and with a label naming it still */
extern int true_own(int) __asm__("own");
WRAP int own(int a) { return true_own(a) + 1000; }
int own(int a) { return a * 3; }
int own_called(int a) { return own(a) + true_own(a); }

/* an object under a label, and a label that is the name itself */
extern int shown __asm__("hidden_count");
int count(void) { return ++shown; }
extern int itself(int) __asm__("itself");
int itself_called(int a) { return itself(a); }
