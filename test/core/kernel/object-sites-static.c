/* A file's own scalar that the unit writes elsewhere (doc/core/SPEC.md §15.55): `gate` is where `hang` last put it, so gcc has no number for it in `posts`, whose assertion wants two
   numbers in order only where it knows both, and leaves no call of it (15.2, -O1 and -O2). c2r could not say, and refused `posts`. One that nothing writes, or that the function or
   one it calls writes, may be known: object-sites-static-refused.c. Judged with object-sites-static.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-undef: past */
/* c2r-mutant: sites-static */
/* c2r-mutant-refused: an assertion c2r cannot decide */
void past(void) __attribute__((__error__("past the end")));
static unsigned int gate;
static long base = 3;
void hang(unsigned int steps) { gate = steps; }
long *lend(void) { return &base; }
/* the posts of a fence from two steps past the gate to the corner, 41 steps from the wall: one every so many steps, and the corner's own */
unsigned int posts(unsigned int every)
{
	unsigned int from = gate + 2, corner = 41, n = 1;
	if (__builtin_constant_p(from > corner) && from > corner) past();
	for (unsigned int at = from; at < corner; at += every) n++;
	return n;
}
int above(long n) { if (__builtin_constant_p(base) && base < 0) past(); return n > base; }
