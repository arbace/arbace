/* A call within the question itself (doc/core/SPEC.md §15.55): `weigh` is a constant function by its type alone, a qualified one, and says so nowhere else. A miller weighs a sack twice, gcc 15.2 weighs it once, knows the two to be alike and keeps the call in `twice` (-O1, -O2, -Os); the front end's own 0, for an operand that does something, is not said there. Of `look` nobody says a thing: 0, and the call goes. The mutant has every such call do something. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: twice: an assertion c2r cannot decide */
/* c2r-printed: glance */
/* c2r-gcc-refuses: call to 'alike' declared with attribute error */
/* c2r-mutant: sites-told-call */
#define KNOWN(x) __builtin_constant_p(x)
typedef int scales(long);
extern const scales weigh;
int look(long);
void alike(void) __attribute__((__error__("weighed twice")));
int pay(int);
int twice(long sack)
{
	int stones = weigh(sack);
	if (KNOWN(stones == weigh(sack))) alike();
	return pay(stones);
}
int glance(long sack)
{
	int stones = look(sack);
	if (KNOWN(stones == look(sack))) alike();
	return pay(stones);
}
