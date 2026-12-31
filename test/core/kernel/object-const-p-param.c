/* Whether a number is known, asked with __builtin_constant_p of an always_inline function's parameter: gcc inlines the function and answers with the call's
   argument; the two arms are not alike, so the caller's answer is handed down, a bool more (doc/core/SPEC.md §15.56). A weaver reads the thread of a
   pattern off its card where the number of picks stands in the program, and has it counted where only the running program has it. A function whose address is
   taken keeps its C signature and answers 0. The tasks are this file's own. Judged with object-const-p-param.main.c.
   `lofts` is left to C: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and its second loft asks for a number that the first was handed before. `large`, `half` and `fare` show the rule in the Rust. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: lofts */
/* c2r-no-undef: past */
/* c2r-mutant: cp-param */
/* c2r-mutant: cp-float */
#define ALWAYS static inline __attribute__((__always_inline__))
typedef unsigned long size;
struct seal { char mark[24]; int kind; };
enum { WARP = 40 };
extern int counted(const char *card, size picks);
extern void weigh(const void *load, size n);
extern int seen;

/* the thread itself, and two levels over it: the last one weaves the lining first, from what lies on the cloth, half as long */
ALWAYS long thread(size picks, const char *card)
{
	long used = card[0] - 'a';
	if (__builtin_constant_p(picks)) used += 2 * picks; else used -= counted(card, picks);
	return used * 3;
}
ALWAYS long weave(size picks, const char *card, char *cloth) { cloth[picks % 32] = card[1]; return 1000 * thread(picks, card) + cloth[0]; }
ALWAYS long coat(size picks, const char *card, char *cloth, int lined) { long all = lined ? weave(picks / 2, cloth, cloth + 32) : 7; return all - weave(picks + 1, card, cloth); }

long by_number(char *c, const char *card) { return weave(9, card, c); }
long by_sizeof(char *c, const struct seal *s) { return weave(sizeof s->mark, s->mark, c); }
long by_enum(char *c, const char *card) { return weave(WARP - 11, card, c); }
long by_local(char *c, const char *card) { size half; const size n = 28; half = n / 2; return weave(half + 3, card, c); }
long lined(char *c, const char *card) { return coat(22, card, c, 1); }
long by_variable(char *c, const char *card, size n) { return weave(n, card, c); }
long lined_variable(char *c, const char *card, size n) { return coat(n, card, c, 1); }
long by_choice(char *c, const char *card, int k) { return weave(k > 6 ? 5 : 12, card, c); }

/* what is asked is made of the parameter, or of two, or of one that is given another value first */
ALWAYS int twice(int n) { return __builtin_constant_p(n * 2 + 1) ? 1 : 2; }
ALWAYS int both(int n, int m) { return __builtin_constant_p(n + m) ? 3 : 4; }
ALWAYS int large(size n) { return __builtin_constant_p(n) && n > 4096 ? 5 : 6; }
ALWAYS int assigned(int n) { n = seen; return __builtin_constant_p(n) ? 7 : 8; }
ALWAYS int moved(int n) { n = n + 1; return __builtin_constant_p(n) ? n : 9; }
ALWAYS int kept(int n) { int k = n & 6; return __builtin_constant_p(k) ? k : 10; }
int makes(int v)
{
	return twice(3) + 10 * twice(v) + 100 * both(1, 2) + 1000 * both(1, v) + 10000 * both(v, 2) + 100000 * large(5000) + 1000000 * large(50) + 10000000 * large(v);
}
int changes(int v) { return assigned(4) + 10 * kept(12) + 100 * kept(v) + 10000 * moved(4) + 100000 * moved(v); }

/* a function pointer hands nothing on; a direct call of the same function is gcc's to fold */
ALWAYS int way_in(const void *p, size n) { if (__builtin_constant_p(n)) return 11; weigh(p, n + 1); return 11; }
int (*volatile way)(const void *, size) = way_in;
int by_pointer(const char *s) { return way(s, 8); }

/* the arm of a constant holds a number that a table is asked for else */
extern int table(size n);
ALWAYS int fare(size n) { if (!__builtin_constant_p(n)) return table(n); return n > 64 ? -1 : n > 20 ? 9 : n > 8 ? 5 : 2; }
int fares(size n) { return fare(6) + 10 * fare(9) + 100 * fare(sizeof(struct seal)) + 1000 * fare(n) + 100000 * fare(65); }

/* a floating number that no int holds, or a product past its type: gcc folds neither, whoever hands it over */
ALWAYS int whole(double x) { return __builtin_constant_p((int)x); }
ALWAYS int square(double x) { return __builtin_constant_p(x * x); }
ALWAYS int floating(double x) { return __builtin_constant_p(x) + 2 * __builtin_constant_p(!x); }
int floats(int v) { return whole(1e20) + 10 * square(1e200) + 100 * floating(2.5) + 1000 * floating(v); }

ALWAYS int whole_of(unsigned n) { return __builtin_constant_p(n); }
int literals(void) { return whole_of(5e9) + 10 * whole_of(-1.5) + 100 * whole_of((unsigned char)300.0) + 1000 * whole_of((unsigned)5e9 + 1) + 10000 * whole_of((unsigned)5.0) + 100000 * whole_of(-0.5); }

/* a lighthouse: a known, strong lamp is seen four and a half times its strength away; any other lamp only by a ship on its own day of the week */
ALWAYS int beam(size far, size lamp) { return __builtin_constant_p(lamp) && lamp > 30 ? far * 2 < lamp * 9 : far % 7 == lamp % 7 && far > lamp; }
int beams(size far, int n) { return beam(5, n) + 10 * beam(far, 8192) + 100 * beam(far, n) + 1000 * beam(far, 64) + 10000 * beam(far, 12); }

/* bales in a loft that lies in the function: the question is a factor of what the assertion compares, and of the room that is left */
extern void bursts(void) __attribute__((__error__("more bales than the loft has room for")));
extern int spare(size bales);
ALWAYS long lofted(size bales, const void *loft)
{
	const size room = __builtin_object_size(loft, 0);
	if (__builtin_constant_p(bales) * bales > room) bursts();
	return (long)(room - bales) * (3 - 2 * __builtin_constant_p(bales)) + spare(bales % 5);
}
long lofts(size n) { char loft[24]; loft[0] = 0; return lofted(sizeof seen, &seen) + 100 * lofted(n, loft) + 10000 * lofted(21, loft) + 1000000 * lofted(n + 20, loft); }

/* a bell rung for a passenger, or for nobody where somebody listens; a pointer that is a number is a constant, one's own type of it is not */
extern int listeners;
extern void ring(int n, const void *whom);
ALWAYS void call(int n, const void *whom) { if (listeners || !__builtin_constant_p(whom == 0) || whom) ring(n, whom); }
ALWAYS void call_both(int n, const void *whom) { const void *nobody = 0; call(n + 1, nobody); call(n, whom); }
void calls_for(const void *p) { call(2, p); call(1, 0); call_both(5, p); call_both(3, 0); }
ALWAYS int bare(const void *p) { return __builtin_constant_p(p) + 2 * __builtin_constant_p((size)p) + 4 * __builtin_constant_p((int)(size)p) + 8 * __builtin_constant_p((size)p + 1); }
int bares(const void *p) { return bare(0) + 100 * bare((void *)8) + 10000 * bare(p); }

/* an error call whose value is used, in an arm that constants alone take: made of none here, so nothing asks the linker for it */
int past(void) __attribute__((__error__("an odd number")));
ALWAYS int half(int n) { return __builtin_constant_p(n) && n % 2 != 0 ? past() : n / 2; }
int halves(int n) { return half(n) + 100 * half(6); }
