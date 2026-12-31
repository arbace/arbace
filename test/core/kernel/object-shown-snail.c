/* A snail puts out two horns if the compiler knows how far away the finger is, and else one: the horns are counted as the size of an array type whose length hangs on `__builtin_constant_p`. The finger in pick_it_up is a constant, so once horns is taken in there are two, and the function with the attribute `warning` is called; gcc says its text while compiling and has the call in the object, at -O1, -O2 and -Os. crawl has nothing to do with it.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: horns: an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refused: pick_it_up: an assertion c2r cannot decide: the call of it_has_seen_you under a condition that a type's length may decide */
/* c2r-printed: crawl */
/* c2r-left: horns pick_it_up */
/* c2r-mutant: sites-in-types */
void it_has_seen_you(void) __attribute__((__warning__("both horns are out")));

static inline __attribute__((__always_inline__)) unsigned long horns(int finger)
{
	return sizeof(char[__builtin_constant_p(finger) ? 2 : 1]);
}

/* gives back how many are in the bucket afterwards */
int pick_it_up(int bucket)
{
	if (horns(30) == 2)
		it_has_seen_you();
	return bucket + 1;
}

/* how far up the wall it gets: by day it climbs, by night it slips back a little */
int crawl(int wall, int climbs, int slips)
{
	int height = 0, days = 0;
	while (height < wall && days < 100) {
		height += climbs;
		days++;
		if (height < wall)
			height -= slips;
	}
	return height * 1000 + days;
}
