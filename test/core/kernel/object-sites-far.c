/* Assertions whose call sites have many callers above them, or a ring of calls (doc/core/SPEC.md §15.55): what the condition takes from its
   callers' parameters is the same at each, so it is read once for each value there is. A call that stands under 2000 others, a function that calls itself
   with the same number and with another, two that call each other, and a number handed on through three. gcc drops each call of too_large, and c2r
   too; the checks that run stay. Before, the first ring or the 2049th caller made c2r refuse the function.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-sites-far.main.c.
   What stands under the 2000, in the rings or at the end of the three is the running program's number or a known one that fits, and so handed about by several functions of the unit: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and cannot for such a one. So those five are left to C, by name, and read no less far; the others are printed. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: down hand one same take */
/* c2r-no-undef: too_large */
/* c2r-mutant: sites-all */
/* c2r-mutant: sites-bound */
#define ALWAYS inline __attribute__((__always_inline__))
#define APART __attribute__((__noinline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
void stop(size have, size want) __attribute__((__noreturn__, __cold__));
static ALWAYS void fits(size n, const size place)
{
	if (n <= place)
		return;
	if (KNOWN(n))
		too_large();
	stop(place, n);
}

/* 13 calls in each of three functions, each with a tag of its own: 2197 ways to one place, all of the one n */
#define THIRTEEN(f) (f(1) + f(2) + f(3) + f(4) + f(5) + f(6) + f(7) + f(8) + f(9) + f(10) + f(11) + f(12) + f(13))
static APART size one(size tag, size n) { fits(n, 8); return tag ^ n; }
#define ONE(i) one(tag * 16 + i, n)
static APART size two(size tag, size n) { return THIRTEEN(ONE); }
#define TWO(i) two(tag * 16 + i, n)
static APART size three(size tag, size n) { return THIRTEEN(TWO); }
#define THREE(i) three(i, n)
size many(size n) { return THIRTEEN(THREE); }

/* itself, with the same number and with another; the last call of `down` is with 0 */
static size same(size n, int k) { fits(n, 8); return k ? same(n, k - 1) + 1 : n; }
size sames(size n) { return same(5, 3) + same(n, 2); }
static size down(size n) { fits(n, 8); return n ? n + down(n - 1) : 0; }
size downs(void) { return down(6); }

/* two that call each other, one of them with what it was given */
static size give(size n, int k);
static size take(size n, int k) { fits(n, 16); return k ? give(n, k - 1) + 2 : n; }
static size give(size n, int k) { return k ? take(n, k - 1) + take(4, 0) : n; }
size ring(size n, int k) { return take(n, k) + give(7, k); }

/* a number handed on through three */
static ALWAYS size third(size n) { fits(n, 8); return n; }
static ALWAYS size second(size n) { return third(n) + 1; }
static ALWAYS size first(size n) { return second(n) + third(n); }
size hand(size n) { return first(8) + first(n); }

/* a function whose stores c2r asks for what a pointer names, one of them of a pointer read from memory: asked once (before, without end) */
struct ops { size (*check)(size); };
static size small(size n) { if (KNOWN(n) && n > 9) too_large(); return n * 3; }
size (*const checks[])(size) = { small };
size moved(struct ops *o, const struct ops *p) { o->check = p->check; return o->check(9); }
/* (said by a body, or gcc has no way from a pointer to it: object-sites-spoken.c) */
void listed(struct ops *o, int i) { o->check = checks[i]; }

/* a number c2r does not follow, against the greatest of its type: no number is larger */
size stepped(size n) { size m = 4, most = 9; m += 8; most = (size)-1; fits(m, most); return m + n; }
