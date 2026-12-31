/* Calls that stand in the Rust's text and that gcc 15.2's object names nowhere (doc/core/SPEC.md §15.55): each is told of, by whatever way the text comes to it, or doesn't. A parcel office. `hatch` has the answer from `asked`, a way that no reading here follows, and our 0 comes to `lost`; at `belt` the 0 leaves out a `break`, and the next case calls it. `scales` weighs
   at run time what gcc knows to be light already, and never comes to `heavy`. `strapped`, of a kind of inline function that makes no symbol, does as `scales` for `cart`. `label` has none. The object proves none of this, so the unit is not "whole", and which calls rustc keeps `c2r-objects-told` says. The mutants are silent, or don't find `strapped`. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-parcel-shelf.o */
/* c2r-accepted: belt lost unnamed 1 0 */
/* c2r-accepted: hatch lost unnamed 1 0 */
/* c2r-accepted: scales heavy unnamed 1 0 */
/* c2r-accepted: strapped heavy unnamed 1 0 */
/* c2r-says: ok, told: 4 calls of 2 error or warning functions in the text that gcc's object doesn't make by that name */
/* c2r-mutant: unnamed-silent */
/* c2r-mutant: unnamed-inline */
#define KNOWN(x) __builtin_constant_p(x)
void lost(void) __attribute__((__error__("a parcel is lost")));
void heavy(void) __attribute__((__warning__("a parcel is heavy")));
int post(long);
static inline __attribute__((__always_inline__)) int asked(long number) { return KNOWN(number); }
int hatch(long number)
{
	if (number != 5) return 0;
	int sure = asked(number);
	if (!sure) lost();
	return post(number);
}
int belt(long number)
{
	if (number != 5) return 0;
	switch (number) {
	case 5: if (KNOWN(number)) break;
	case 6: lost();
	}
	return post(1);
}
int scales(unsigned long weight)
{
	if (weight > 20) return 0;
	if (weight > 30) heavy();
	return post(weight);
}
extern inline __attribute__((__gnu_inline__, __always_inline__)) int strapped(unsigned long weight) { if (weight > 40) heavy(); return post(weight); }
int cart(unsigned long weight) { return weight > 20 ? 0 : strapped(weight); }
int label(long number) { return post(KNOWN(number)); }
