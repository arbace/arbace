/* A block's static with a number for a function (doc/core/SPEC.md §15.39, rule 2): it cannot go to the C alone, so its function is refused by name, or left to the C whole.
   Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: a static's function pointer that is a number */
/* c2r-mutant: fn-number */
typedef int pipe(int breath);
#define BROKEN ((void *) (3UL << 62 | 19))
static int reed(int breath) { return 40 - breath; }
int pedal(int foot, int breath) {
	static pipe *const row[] = { reed, reed, BROKEN };
	pipe *p = row[foot];
	return p != BROKEN ? p(breath) * (foot + 1) : 0; }
/* one that the program puts there itself */
int swell(int breath) {
	static struct { int left; pipe *now; } box = { 2, reed };
	if (box.now == BROKEN) return -breath;
	int heard = box.now(breath);
	if (!--box.left) box.now = BROKEN;
	return heard; }
