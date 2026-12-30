/* Numbers that gcc doesn't know, though a constant is near (doc/core/SPEC.md §15.55): `lent` writes 7 through a pointer it was given, and gcc never takes that for the jar's own beans, not even where the two addresses
   were found equal; `either` hands over 3 or 5, and `twice` asks of it only where the ways are apart, where each makes the condition false. gcc 15.2 leaves every call out (-O1, -O2, -Os). The mutants refuse them.
   Judged against gcc's object with object-numbers-apart.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-no-undef: past */
/* c2r-mutant: sites-runs-given */
/* c2r-mutant: sites-runs-each */
/* c2r-mutant-refused: an assertion c2r cannot decide */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
struct jar { int beans, lids; };
int *beans_of(struct jar *j) { return &j->beans; }
int lent(struct jar *j, int *p)
{
	*p = 7;
	if (__builtin_constant_p(j->beans) && j->beans < 8) past();
	return ask(j->lids);
}
int found(struct jar *j, int *p)
{
	if (p != &j->beans) return ask(1);
	*p = 7;
	if (__builtin_constant_p(j->beans) && j->beans < 8) past();
	return ask(2);
}
static inline __attribute__((__always_inline__)) int twice(int n)
{
	int all = n * 2;
	if (__builtin_constant_p(n) && all - n != n) past();
	return all;
}
int either(int k) { int n = 3; if (ask(k)) n = 5; return twice(n); }
