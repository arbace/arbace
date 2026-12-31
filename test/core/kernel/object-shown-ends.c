/* A chain of calls longer than c2r reads (doc/core/SPEC.md §15.55), where no answer 0 is wanted: a beam goes through nine porters, uphill with 3 in front and 5 behind, downhill the other way round. gcc 15.2 knows both numbers at each end and drops the call (-O1, -O2, -Os). The walk over the callers gives up six calls out. But the readings come from both ends, and each says no by itself, whatever gcc answers; so nothing was claimed that wants showing, and the text is printed. The two ends taken together, 3 or 5 in front and behind, would load a beam alike. The mutant lets the walk's limit speak alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-same-undef */
/* c2r-no-undef: alike */
/* c2r-mutant: sites-runs-either */
/* c2r-mutant-refused: an assertion c2r cannot decide */
#define ALWAYS static inline __attribute__((__always_inline__))
void alike(void) __attribute__((__error__("a beam loaded alike at both ends")));
int step(int);
ALWAYS int porter1(int front, int back)
{
	if (__builtin_constant_p(front) && front == back) alike();
	return step(front) - back;
}
ALWAYS int porter2(int front, int back) { return porter1(front, back) + step(2); }
ALWAYS int porter3(int front, int back) { return porter2(front, back) + step(3); }
ALWAYS int porter4(int front, int back) { return porter3(front, back) + step(4); }
ALWAYS int porter5(int front, int back) { return porter4(front, back) + step(5); }
ALWAYS int porter6(int front, int back) { return porter5(front, back) + step(6); }
ALWAYS int porter7(int front, int back) { return porter6(front, back) + step(7); }
ALWAYS int porter8(int front, int back) { return porter7(front, back) + step(8); }
ALWAYS int porter9(int front, int back) { return porter8(front, back) + step(9); }
int uphill(void) { return porter9(3, 5); }
int downhill(void) { return porter9(5, 3); }
