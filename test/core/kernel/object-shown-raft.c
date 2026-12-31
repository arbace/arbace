/* An answer that decides whether a run goes on (doc/core/SPEC.md §15.55): a raft is let go only with its logs counted. `untie` traps where nobody knows how many there are, and what stands behind the trap is come to by the answer alone, though no `if` holds it: gcc 15.2 keeps the call (-O1, -O2, -Os). In `moor` the trap asks nothing, and of the logs nobody knows a thing: the call goes. The mutant takes a trap for an operation as any other. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: untie: an assertion c2r cannot decide */
/* c2r-printed: moor */
/* c2r-gcc-refuses: call to 'sink' declared with attribute error */
/* c2r-mutant: asks-trapped */
#define KNOWN(x) __builtin_constant_p(x)
void sink(void) __attribute__((__error__("the logs are counted")));
int pole(long);
int untie(long logs)
{
	if (logs != 3) return 0;
	if (!KNOWN(logs)) __builtin_trap();
	sink();
	return pole(logs);
}
int moor(long logs)
{
	if (logs < 0) __builtin_trap();
	if (KNOWN(logs)) sink();
	return pole(logs);
}
