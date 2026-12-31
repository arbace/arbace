/* A type that is defined in a static assertion is a type of the unit all the same (doc/core/SPEC.md §15.56; beside it a64-once-asserted.c, where a function is declared in one). A pilot has a number of buoys to count, which gcc's optimizer knows, and gcc 15.2's object has a way to the return of `quay` that passes no call of `count`. But `quay` may blow a horn, and
   who blows that one never comes back: so says the member's type in `struct horn`, which nothing but the size asked for in `_Static_assert` defines. So the text alone doesn't show that each way with the answer 0 comes to `count`, and the 0 stays. The mutant doesn't look at such a type, and has the 1. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-once-horn.o */
/* c2r-text: tide.wrapping_add(buoys) */
/* c2r-no-text: tide.wrapping_sub(50) */
/* c2r-mutant: sites-once-typed */
#define COUNTED(n) __builtin_constant_p(n)
void count(int);
int moor(int);
_Static_assert(sizeof(struct horn { void (*blow)(int) __attribute__((__noreturn__)); int brass; }) == 16, "one page of the log");
int quay(int tide, struct horn *horn)
{
	int buoys = 7;
	if (COUNTED(buoys) && tide < 4) return tide - 50;
	if (tide > 90) horn->blow(tide);
	count(buoys);
	return moor(tide + buoys);
}
