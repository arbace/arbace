/* An assertion asked of a number that has more than one value where gcc inlines the function (doc/core/SPEC.md §15.55): the running program's and one gcc
   knows, `n = n < 7 ? n : 7`. Each value is judged alone, one gcc knows with __builtin_constant_p 1 and 0, and none makes the call. And one that is false
   whatever the calls give (`enter`: two ways chosen by a flag, each with a question of its own), in a ring of calls and where the calls are more than c2r
   reads (`climb`: a new number each time). Judged against gcc's object with object-sites-values.main.c.
   Eight are left to C: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a number that several ways give (`narrow`, `through`, `stated`, `since_some`), one an asm statement put out (`since_asm`), one written since (`between`), or within a loop (`turns`, `turned`). The rest is printed: `number`, `either`, `again` and `statement` keep the first rule, `since` and `two_calls` the last, `climbed` and `rung` the one between. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: between narrow since_asm since_some stated through turned turns */
/* c2r-same-undef */
/* c2r-no-undef: past */
/* c2r-no-undef: unfit */
/* c2r-mutant: sites-values */
/* c2r-mutant: sites-any */
/* c2r-mutant: sites-since */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
void unfit(void) __attribute__((__error__("no such tray")));
int ask(void);
void late(size n);
void bring(char *to, const char *from, size n);

/* (a shelf holds 8: a number known at build time stops the build, any other is told of) */
ALWAYS int put(char *shelf, const char *from, size n)
{
	if (n <= 8) { bring(shelf, from, n); return (int)n; }
	if (KNOWN(n)) past();
	late(n);
	return -1;
}

int number(const char *s, size n) { char shelf[8] = { 0 }; n = n < 7 ? n : 7; return put(shelf, s, n) * 1000 + shelf[2]; }
int either(const char *s, int k) { char shelf[8] = { 0 }; size n = 3; if (k) n = 5; return put(shelf, s, n) * 1000 + shelf[4]; }
int again(const char *s, int k) { char shelf[8] = { 0 }; size n = 8; int r = 0; while (k--) { r += put(shelf, s + k, n); n = n < 6 ? n : 6; } return r * 1000 + shelf[7]; }
int narrow(const char *s, int k) { char shelf[8] = { 0 }; unsigned char n = 263; if (k) n = ask(); return put(shelf, s, n); }
static inline int through(const char *s, int k, size m) { char shelf[8] = { 0 }; size n = 2; if (k) n = m; return put(shelf, s, n); }
int callers(const char *s, int k) { return through(s, k, 4) * 256 + through(s, k > 1, (size)k); }
static inline int stated(const char *s, int k, size m) { char shelf[8] = { 0 }; return put(shelf, s, ({ size t = 1; if (k) t = m; t; })); }
int statement(const char *s, int k) { return stated(s, k, 4); }

/* (a number a condition fixed, written since: gcc has none) */
ALWAYS int not4(int n) { if (KNOWN(n) && n == 4) past(); return n; }
int since(int n) { if (n == 4) { n = ask(); return not4(n); } return 0; }
int since_some(int n, int k) { if (n == 4) { if (k) n = ask(); return not4(n); } return 0; }
int since_asm(int n) { if (n == 4) { __asm__("" : "+r"(n)); return not4(n); } return 0; }
/* (two numbers that are not one: written between, of two calls, of two turns) */
ALWAYS int differ(int y, int z) { if (KNOWN(y - z) && !(y - z)) past(); return y - z; }
int between(int n) { int a = n; n++; return differ(a, n); }
int two_calls(void) { return differ(ask(), ask()); }
int turns(int n, int k) { int a = n, s = 0; while (k--) { s = s * 10 + differ(a, n); n = ask(); } return s; }
int turned(int k) { int a = 0, s = 0; while (k--) { int b = ask(); if (k == 1) a = b; s = s * 10 + differ(a, b); } return s; }

struct tray { long sum; short last; int turns; };
ALWAYS void enter(struct tray *t, int n, int summed)
{
	if (summed) t->sum += n;
	else t->last = (short)n;
	if (summed ? KNOWN(n) && sizeof(t->sum) < sizeof(int) : KNOWN(n + 1) && sizeof(t->last) > 2) unfit();
	t->turns++;
}
static __attribute__((__noinline__)) int ring(struct tray *t, int n, int summed)
{
	enter(t, n, summed);
	if (n > 0) return ring(t, n - 3, !summed) + 1;
	enter(t, 7, 1);
	return t->last;
}
int rung(struct tray *t, int n) { enter(t, 0, 0); return ring(t, n, 1); }
static __attribute__((__noinline__)) size climb(size n, int k, long *p)
{
	if (KNOWN(n) && sizeof(*p) != 8) unfit();
	return k ? climb(n + 2, k - 1, p) + *p : n;
}
size climbed(int k, long *p) { return climb(1, k, p); }
