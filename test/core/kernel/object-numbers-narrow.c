/* A number that one other leaves a single value (doc/core/SPEC.md §15.55): `at` is 20 at most, and where the row's 20 places are not enough it is 20 itself; gcc 15.2 knows that from the bounds and keeps the call
   (-O1, -O2, -Os). `mark` is first read for whoever hands it such a number, with a row of any size, and there the bound says nothing yet. The mutant takes that for a no and leaves the
   call out without a word. Arbace's own, EPL-1.0. */
/* c2r-refused: scored: an assertion c2r cannot decide */
/* c2r-printed: mark */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-one */
void past(void) __attribute__((__error__("past the end")));
int ask(unsigned long);
void read_row(const char *);
static inline __attribute__((__always_inline__)) void mark(char *row, unsigned long at)
{
	const unsigned long places = __builtin_object_size(row, 0);
	if (places > at)
		row[at] = 'x';
	else if (!__builtin_constant_p(at))
		ask(at);
	else
		past();
}
void scored(unsigned long at)
{
	char row[20] = "";
	if (at > 20) return;
	mark(row, at);
	read_row(row);
}
