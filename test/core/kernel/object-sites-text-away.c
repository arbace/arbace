/* What brings the Rust's text to a call says nothing of the assertion in the function called (doc/core/SPEC.md §15.55). A clock's spring takes a pull of twenty, and `wound` lets out what the turns have pulled beyond that: gcc 15.2, which inlines it into `wound_twice` and knows the six there, never comes to the letting out, while the Rust,
   whose own __builtin_constant_p of the pull is 0, does, with nothing to let out. But how much that is the running program says, no question of it is answered 1, and `one_drum` asks for a known one first: the text comes to `snaps` by no call of `one_drum`. `cuckoo` calls it by no such question, with room enough. All are printed.
   Under the mutant nobody asks what is handed there, and `one_drum` is left to C with its callers. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-mutant: text-handed */
/* c2r-mutant-refused: the call of snaps, which the Rust comes to by its own answer of __builtin_constant_p in wound */
#define GEAR static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void snaps(void) __attribute__((__error__("more spring than one drum takes")));
void let_out(unsigned long much, char *spring);
int strike(int);
struct bird { long song[4]; int seconds; };

GEAR void one_drum(unsigned long much, unsigned long drum) { if (KNOWN(much) && KNOWN(drum - much) && much > drum) snaps(); }

int wound(int turns, char *spring)
{
	int pull = 3 * turns;
	if (!KNOWN(pull) || pull > 20) {
		unsigned long beyond = pull > 20 ? pull - 20 : 0;
		one_drum(beyond, __builtin_object_size(spring, 0));
		let_out(beyond, spring);
	}
	return pull;
}
int wound_twice(char *spring) { return wound(2, spring); }
int cuckoo(void) { struct bird b; one_drum(sizeof b.song, sizeof b); let_out(sizeof b.song, (char *)b.song); b.seconds = strike(3); return b.seconds; }
