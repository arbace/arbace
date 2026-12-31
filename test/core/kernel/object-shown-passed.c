/* An answer that one function gives and another asks (doc/core/SPEC.md §15.55): a ferry's clerk is told by whoever calls whether the number of passengers is known beforehand, and shuts the gate only then. The condition in `clerk`
   asks nothing itself, so it is judged by the question that its caller hands over: `morning`'s number comes from outside, no compiler knows it, the answer is a no, and the call goes, as gcc 15.2 has it at -O1, -O2 and -Os. The mutant asks nobody whether it is
   shown, and leaves the function to C. Judged with object-shown-passed.main.c. Arbace's own, EPL-1.0. */
/* c2r-no-undef: shut */
/* c2r-mutant: asks-shown */
/* c2r-mutant-refused: an assertion c2r cannot decide */
void shut(void) __attribute__((__error__("the gate is shut")));
int board(int);
static inline __attribute__((__always_inline__)) int clerk(int people, int foretold)
{
	if (foretold && people > 12) shut();
	return board(people);
}
int morning(int people)
{
	return clerk(people, __builtin_constant_p(people));
}
