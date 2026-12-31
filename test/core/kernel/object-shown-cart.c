/* A pointer kept in memory and followed at once, `cart->on->straw` (doc/core/SPEC.md §15.55): a carter puts a lent bale or the farm's own on the cart, and past the late hour it was the farm's. gcc 15.2 knows which one it was and how large, and keeps the call in `load` (-O1, -O2, -Os). `pass` finds the cart as it stands, loaded by who knows whom: the call goes. The mutant takes what stands behind the second arrow for something from outside. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: load: an assertion c2r cannot decide */
/* c2r-printed: pass */
/* c2r-gcc-refuses: call to 'tipped' declared with attribute error */
/* c2r-mutant: sites-runs-arrow */
struct bale { long weight; char straw[8]; };
struct cart { struct bale *on; long miles; };
void tipped(void) __attribute__((__error__("the bale is known")));
int tie(const char *, long);
int load(struct cart *cart, struct bale *lent, int hour)
{
	static struct bale own;
	cart->on = hour > 9 ? lent : &own;
	if (hour > 9) return 0;
	if (__builtin_object_size(cart->on->straw, 0) == 8) tipped();
	return tie(cart->on->straw, hour);
}
int pass(struct cart *cart, int hour)
{
	if (hour > 9) return 0;
	if (__builtin_object_size(cart->on->straw, 0) == 8) tipped();
	return tie(cart->on->straw, hour);
}
