/* What the caller asked of a member goes into the function called, through a loop that stands before the assertion (doc/core/SPEC.md §15.55): the loop's head is read with the caller's bound of `pits`, a term in
   memory that this function never loads, so its kind is not known here. `pour` is inline, so that it is asked with that jar alone. The jar's 5 plums are gcc 15.2's to know, which drops the call at -O1, -O2 and -Os. The mutant asks the kind all the same and
   says that nobody knows it. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-same-undef */
/* c2r-no-undef: past */
/* c2r-mutant: sites-range-kind */
/* c2r-mutant-refused: a bound widened by a kind that nobody here knows */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
struct jar { long pits; int plums; };
static inline __attribute__((__always_inline__)) int pour(struct jar *j, int cups)
{
	int all = 0;
	for (int i = 0; i < cups; i++) all += ask(i);
	if (__builtin_constant_p(j->plums) && j->plums > 90) past();
	return all + j->plums;
}
int serve(struct jar *from, int cups)
{
	struct jar j;
	j.pits = ask(2); j.plums = 5;
	if (from->pits > 3 && j.pits > 1) return pour(&j, cups);
	return 0;
}
