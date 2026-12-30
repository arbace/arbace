/* Compile-time assertions of an inline function, judged where it is inlined (doc/core/SPEC.md §15.55): the condition asks
   __builtin_constant_p of a parameter, which is a constant at one call and the running program's value at another. gcc drops each
   call of an `error` function here, and c2r too; the checks beside them that run stay, and the harness sees them stop the program.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-sites.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-undef: too_large */
/* c2r-no-undef: not_known */
/* c2r-mutant: sites */
/* c2r-mutant: sites-own */
/* c2r-mutant: sites-arm-type */
/* c2r-mutant: sites-after */
#define ALWAYS inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
void larger(size, size) __attribute__((__warning__("larger than its part")));
void stop(size have, size want) __attribute__((__noreturn__, __cold__));

/* n bytes into a part of a place; a place of no known end is the largest number, and nothing is past it */
static ALWAYS void fits(size n, const size place, const size part)
{
	if (n <= part)
		return;
	if (KNOWN(n))
		larger(part, n);
	if (n > place) {
		if (KNOWN(n + place))
			too_large();
		stop(place, n);
	}
}
size known(void) { fits(8, 8, 4 + 4); fits(3, 16, 8); return 11; }
size running(size n) { fits(n, 8, 8); return n; }
size nowhere(size n) { fits(n, (size)-1, (size)-1); fits(1ul << 40, -1, -1); return n + 1; }
/* a number loaded from memory, and one another function gives */
struct part { size n; char b[8]; };
extern size give(int);
size loaded(const struct part *p) { fits(p->n, sizeof p->b, sizeof p->b); return p->n; }
size given(int k) { size n; n = give(k) + 1; fits(n, 8, 8); return n; }

/* an assertion that needs a constant: each call has one, through a second inline function too */
static ALWAYS size bit(size w, const unsigned k)
{
	extern void not_known(void) __attribute__((__error__("no constant")));
	if (k > 63 || !KNOWN(k)) not_known();
	return w >> k & 1;
}
static ALWAYS size two(size w, const unsigned k) { return bit(w, k) + 2 * bit(w, k + 1); }
size bits(size w) { return bit(w, 0) + 10 * two(w, 4); }

/* a value of the running program in the function itself */
size own(size n) { if (KNOWN(n) && n > 4) too_large(); return n * 2; }
/* the arms of a ?: have one type: -1 is the largest number here */
static ALWAYS size most(const int n) { if (KNOWN(n) && (n > 3 ? -1 : 0u) < 5u) too_large(); return n; }
size armed(void) { return most(7); }
/* functions apart, whose calls give a number that fits or the running program's */
static __attribute__((__noinline__)) size apart(size n) { if (KNOWN(n) && n > 8) too_large(); return n + 1; }
size aparts(size n) { return apart(8) + apart(n); }
/* no path comes to these: each way before returns, or never does */
size after_return(int k) { if (k) return 1; else return 2; return most(-1) + given(9); }
size after_stop(int k) { int n = 0; if (n < 3) stop(1, k); return most(n); }
size after_else(int k) { const int n = 0; if (n > 3) k++; else stop(2, k); return k + most(n); }
