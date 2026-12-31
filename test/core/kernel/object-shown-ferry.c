/* An answer that a local is given piece by piece (doc/core/SPEC.md §15.55): a ferryman has a bell for a boat whose load is known. `board` adds the answer to what it has, `bell |= KNOWN (sacks)`; gcc 15.2 keeps the call (-O1, -O2, -Os). In `wait` a local is added to that no question goes into, beside a load that nobody knows: the call goes. The mutant: an addition is no question's. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: board: an assertion c2r cannot decide */
/* c2r-printed: wait */
/* c2r-gcc-refuses: call to 'sink' declared with attribute error */
/* c2r-mutant: asks-updated */
#define KNOWN(x) __builtin_constant_p(x)
void sink(void) __attribute__((__error__("the load is known")));
int row(long);
int board(long sacks, int late)
{
	int bell = 0;
	if (sacks != 3) return 0;
	bell |= KNOWN(sacks);
	if (bell) sink();
	return row(sacks) + late;
}
int wait(long sacks, int late)
{
	int bell = 0;
	bell |= late;
	if (KNOWN(sacks)) sink();
	return row(sacks) + bell;
}
