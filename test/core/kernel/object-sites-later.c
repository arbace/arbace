/* What a local or parameter may hold where an assertion reads it (doc/core/SPEC.md §15.55): a write that stands after it, no loop around both
   and no label before, is none of it. `lamp` and `level` are written a constant only after the assertion, so gcc's answer is the parameter's,
   0; `turns`' local begins anew in each turn. The mutant takes every write, and refuses the unit by name.
   (What a turn of `turns` reads is no more than 7, so no number there makes the call; of any number c2r could not show within a loop that gcc has none.) Arbace's own, EPL-1.0. */
/* c2r-mutant: sites-later */
/* c2r-no-undef: too_large */
typedef unsigned char u8;
void too_large(void) __attribute__((__error__("larger than a box holds")));
static inline __attribute__((__always_inline__)) int boxed(int n)
{
	if (__builtin_constant_p(n) && n > 9)
		too_large();
	return n * 3;
}
int lamp(int port, u8 v)
{
	if (v)
		v = boxed(v);
	else
		v = 200;
	return port + v;
}
int level(u8 v)
{
	int r = boxed(v);
	v = 100;
	return r + v;
}
int turns(const u8 *p, int n)
{
	int s = 0;
	for (int i = 0; i < n; i++) {
		u8 v = p[i] & 7;
		s += boxed(v);
		v = 50;
		s += v;
	}
	return s;
}
