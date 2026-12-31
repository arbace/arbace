/* The size of one of two objects (doc/core/SPEC.md §15.55): a cook takes the big pot where more than five come to supper, which is somebody else's, else a bowl of eight. `lunch` has said that fewer than six come, so gcc 15.2 has the bowl and its eight bytes for __builtin_dynamic_object_size, and keeps the call (-O1, -O2, -Os). c2r reads the size of a pointer that a condition chose without the conditions before it, and has none; that is no answer of gcc's, so the function goes to C. `feast` is handed the big pot alone: nobody knows its size, the call goes. The mutant takes the size for unknown to gcc too. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: lunch: an assertion c2r cannot decide */
/* c2r-printed: feast */
/* c2r-gcc-refuses: call to 'bowl' declared with attribute error */
/* c2r-mutant: sites-runs-chosen */
#define ALWAYS static inline __attribute__((__always_inline__))
void bowl(void) __attribute__((__error__("it is the bowl")));
int serve(long, const char *);
ALWAYS int fill(long guests, char *pot)
{
	if (__builtin_constant_p(__builtin_dynamic_object_size(pot, 0)) && __builtin_dynamic_object_size(pot, 0) == 8) bowl();
	pot[1] = (char)guests;
	return serve(guests, pot);
}
int lunch(long guests, char *big)
{
	char small[8];
	small[1] = 0;
	if (guests < 6) return fill(guests, guests > 5 ? big : small);
	return 0;
}
int feast(long guests, char *big)
{
	return fill(guests, big);
}
