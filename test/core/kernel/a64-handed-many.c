/* Knitted caps, whose pattern must go round without a seam: `motifs` says how often it repeats, and the assertion in it holds that the repeat is a number known here that divides the stitches of a round. It is called 301 times, in two kinds: 300 caps hand it
   the same two numbers, and `cap_to_measure` stands apart, for its stitches hang on a question of its own about the head it is for, which nobody knows here: 96, where the other answer's 100 would leave a seam; and it is given up before that call where there is no wool, a number that a third question chose. No call comes to the assertion, and only the answers tell. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed-many.o */
/* c2r-mutant-refused: text-each 45 calls of motifs, or of what calls it, not asked: past c2r's bound */
/* c2r-mutant-refused: text-hands 269 calls of motifs, or of what calls it, not asked: past c2r's bound */
#define KNOWN(x) __builtin_constant_p(x)
void seam(void) __attribute__((__error__("the pattern doesn't close the round")));

static inline __attribute__((__always_inline__)) int motifs(int stitches, int repeat)
{
	if (!KNOWN(repeat) || stitches % repeat) seam();
	return stitches / repeat;
}

/* the beads of so many rounds, one for each motif, and the cap's own number */
#define CAP(a, b, c) int cap_##a##b##c(int rounds) { return rounds * motifs(84, 12) + 1##a##b##c; }
#define TEN(a, b) CAP(a, b, 0) CAP(a, b, 1) CAP(a, b, 2) CAP(a, b, 3) CAP(a, b, 4) CAP(a, b, 5) CAP(a, b, 6) CAP(a, b, 7) CAP(a, b, 8) CAP(a, b, 9)
#define HUNDRED(a) TEN(a, 0) TEN(a, 1) TEN(a, 2) TEN(a, 3) TEN(a, 4) TEN(a, 5) TEN(a, 6) TEN(a, 7) TEN(a, 8) TEN(a, 9)
HUNDRED(0)
HUNDRED(1)
HUNDRED(2)

/* `basket` is how many balls of wool are left; for a cap whose rounds are known here three would have been laid out. Without wool nobody casts on */
int cap_to_measure(int head, int rounds, int basket)
{
	int balls = KNOWN(rounds) ? 3 : basket;
	if (!balls) return 0;
	return rounds * motifs(KNOWN(head) ? 100 : 96, 12) + head / balls;
}
