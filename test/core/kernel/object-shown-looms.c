/* Two pointers that may overlap (doc/core/SPEC.md §15.55): a weaver looks whether the warp of one loom is over nine, sets the weft of another, and looks again. The kernel's flag -fno-strict-aliasing lets the second pointer lead into the middle of the first loom, so gcc 15.2 reads the warp anew, and keeps the call behind the second look in `weave` (-O1, -O2, -Os). `mend` sets the weft of the same loom by the same pointer: two members keep apart there, what follows the second look is never come to, and the call goes. The mutant holds the warp over any store to a member of another name. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow -fno-strict-aliasing */
/* c2r-refused: weave: an assertion c2r cannot decide */
/* c2r-printed: mend */
/* c2r-gcc-refuses: call to 'tangled' declared with attribute error */
/* c2r-mutant: sites-runs-apart */
#define ALWAYS static inline __attribute__((__always_inline__))
void tangled(void) __attribute__((__error__("the warp is counted")));
struct loom { long weft, warp; };
int tread(int);
int weave(struct loom *near, struct loom *far)
{
	if (far->warp <= 9) return 0;
	near->weft = 8;
	if (far->warp > 9) return tread(1);
	if (__builtin_constant_p(far->warp > 9)) tangled();
	return tread(2);
}
int mend(struct loom *far)
{
	if (far->warp <= 9) return 0;
	far->weft = 8;
	if (far->warp > 9) return tread(1);
	if (__builtin_constant_p(far->warp > 9)) tangled();
	return tread(2);
}
