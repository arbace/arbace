/* A question that an assertion hangs on, in functions that are `inline` alone (doc/core/SPEC.md §15.56). gcc 15.2's object of this text holds none of them but `rinsed`, so each call of the others was inlined, and not `half_turned` either, so what it stands for held in every copy: the answer of `soak`'s questions is the
   call's own, 1 for `brief`, 0 for `long_one`. `dyed`'s hangs on a warning's, `unusual`, which the object doesn't name
   either: 1. `faded`'s hangs on `bleached`, a warning's too, and that one the object names, for `why` gives its address: its answer stays 0, though gcc says 1, and `stir` is asked for the rest of the colour. So does `rinsed`'s, for the object holds a copy of it: which calls were inlined, `plain`'s here, is then not to be told by the names. A dyer's vats. Arbace's own, EPL-1.0. */
/* c2r-flags: -Os */
/* c2r-gcc-object: a64-inlined-held.o */
/* c2r-text: soak(vat, 6, true) */
/* c2r-text: soak(vat, hours, false) */
/* c2r-text: dyed(vat, 3, true) */
/* c2r-text: faded(vat, 4) */
/* c2r-no-text: faded(vat, 4, */
/* c2r-text: rinsed(vat, 5) */
/* c2r-no-text: rinsed(vat, 5, */
/* c2r-mutant: ck-bound */
/* c2r-mutant: ck-copy */
/* c2r-mutant: ck-loose */
#define FIXED(x) __builtin_constant_p(x)
void half_turned(void) __attribute__((__error__("the cloth is turned every second hour")));
void unusual(void) __attribute__((__warning__("a colour of the seventh row")));
void bleached(void) __attribute__((__warning__("ten days in the sun")));
int stir(int, int);
int quick(int);
/* how much salt: three spoons for a number of hours that is known, else as the vat is stirred */
static inline int soak(int vat, int hours)
{
	int salt = FIXED(hours) ? 3 : stir(vat, hours), turns = hours / 2;
	if (turns * 2 != hours && FIXED(hours)) half_turned();
	return quick(vat + turns) * salt;
}
static inline int dyed(int vat, int colour)
{
	int cups;
	if (FIXED(colour)) { cups = 2; if (colour % 7 == 0) unusual(); } else cups = stir(colour, vat);
	return quick(vat) - cups * colour;
}
/* what is left of a colour after so many days on the line */
static inline int faded(int vat, int days)
{
	int rest;
	if (FIXED(days)) { rest = 40 - days; if (days > 9) bleached(); } else rest = stir(days, vat);
	return rest - quick(vat);
}
static inline int rinsed(int vat, int times)
{
	int clean = FIXED(times) ? 5 : stir(times, vat);
	if (!FIXED(times)) {
		for (int i = 0; i < times; i++) { clean += stir(vat, i) * quick(i); clean ^= stir(i, clean) + quick(vat + i); if (clean > 99) clean -= stir(clean, vat) + quick(clean); vat += stir(clean, i) - quick(vat); }
		clean += stir(vat, clean) * quick(times); clean ^= stir(times, vat) + quick(clean); clean -= stir(clean, times) * quick(vat);
	}
	if (times % 2 == 0 && FIXED(times)) half_turned();
	return quick(clean ^ times);
}
int brief(int vat) { return soak(vat, 6); }
int long_one(int vat, int hours) { return soak(vat, hours); }
int red(int vat) { return dyed(vat, 3); }
int pale(int vat) { return faded(vat, 4); }
void (*why(void))(void) { return bleached; }
int plain(int vat) { return rinsed(vat, 5); }
int often(int vat, int times) { return rinsed(vat, times) + rinsed(vat + 1, times + 1); }
