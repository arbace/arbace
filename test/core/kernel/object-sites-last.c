/* A local written again before it is read (doc/core/SPEC.md §15.55): of `size = 9; size = ask (); fits (size);` gcc reads the last write alone, and so does c2r now; it took every
   write for one the local may hold, and refused `fits` for the first. In a loop's body (`topped`: a jug under two taps by turns), past branches that leave the turn, in a do loop left by a break (`handed_round`), in an arm of the write's own. Judged with
   object-sites-last.main.c; what must still be refused is in object-sites-last-refused.c.
   `topped` and `handed_round` are left to C since: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not within a loop; in `again`, `armed`, `later` and `twice` it does, and they are printed. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: handed_round topped */
/* c2r-same-undef */
/* c2r-no-undef: past */
/* c2r-mutant: sites-last */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
static inline __attribute__((__always_inline__)) int fits(int n) { if (__builtin_constant_p(n) && n > 8) past(); return n; }
int again(int k) { int n = 9; k += n; n = ask(k); return fits(n) * 100 + k; }
/* a jug under two taps that run by turns, six draughts at most: how full it is, or, once it runs over, how much is on the floor, below 0 */
int topped(int jug)
{
	int full = 1;
	for (int turn = 0; turn < 6; turn++) {
		int draught = turn & 1 ? 12 : 10;
		draught = ask(draught);
		if (full + draught > jug)
			return jug - full - draught;
		if (draught < 1)
			continue;
		full += 2 * fits(draught);
	}
	return full;
}
/* a jug handed round a table of seven: how many drank before one asked for more than was in it, and what is left */
int handed_round(int jug)
{
	int guest = 0;
	do {
		int sip = 11;
		sip = ask(guest + 3);
		if (sip > jug)
			break;
		jug -= fits(sip);
		guest++;
	} while (guest != 7);
	return guest * 100 + jug;
}
int armed(int k) { int n = 9; if (k > 2) { n = ask(k); return fits(n); } return n; }
int later(int k) { int n = ask(k); k = fits(n); n = 9; return k * n; }
int twice(int k) { int n = 9; n = n + ask(k); return fits(n); }
