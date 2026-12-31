/* A `warning` where gcc's object isn't at hand (doc/core/SPEC.md §15.55): a lifeguard hoists a flag where the sea is known to be high, and gcc 15.2 keeps the call in `noon` (-O1, -O2, -Os), with a warning and no error. Without the object c2r judges the call as that of an `error`: what isn't shown to go is left to C. `dawn` asks before anything was said of the sea: the call goes. The mutant says a line, `read`, and leaves the call out. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: noon: an assertion c2r cannot decide */
/* c2r-printed: dawn */
/* c2r-gcc-refuses: declared with attribute warning: */
/* c2r-mutant: warned-lone */
#define ALWAYS static inline __attribute__((__always_inline__))
void hoist(void) __attribute__((__warning__("the sea is high")));
int swim(int);
struct shore { int waves; };
int noon(struct shore *s, int waves)
{
	s->waves = waves;
	if (s->waves != 3) return 0;
	if (__builtin_constant_p(waves)) hoist();
	return swim(waves);
}
int dawn(int waves)
{
	if (__builtin_constant_p(waves)) hoist();
	return swim(waves);
}
