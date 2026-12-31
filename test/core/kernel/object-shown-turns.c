/* The same place in another turn (doc/core/SPEC.md §15.55): a watchman walks his round and gives up where the wall is higher than his ladder; when he comes by once more he has looked. In the first turn of the loop nobody knows how high it is, in the second gcc 15.2 does, and keeps the call in `rounds` (-O1, -O2, -Os). Two runs that come to a question show nothing of it where one has another turn behind it than the other, so what is asked in a loop goes to C. `gate` asks before any round: the call goes. The mutant forgets what the turns before had asked. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: rounds: an assertion c2r cannot decide */
/* c2r-printed: gate */
/* c2r-gcc-refuses: call to 'high' declared with attribute error */
/* c2r-mutant: witness-loop */
#define ALWAYS static inline __attribute__((__always_inline__))
void high(void) __attribute__((__error__("the wall was looked at")));
int climb(int);
int rounds(int wall)
{
	int been = 0;
	for (;;) {
		if (been) {
			if (__builtin_constant_p(wall > 12)) high();
			return climb(wall);
		}
		if (wall > 12) return 0;
		climb(1);
		been = 1;
	}
}
int gate(int wall)
{
	int i, done = 0;
	if (__builtin_constant_p(wall > 12)) high();
	for (i = 0; i < 3; i++) done += climb(wall);
	return done;
}
