/* A question that enters a type (doc/core/SPEC.md §15.55): a tailor takes a longer strip where the ells are known. `cut` asks how long the strip is, `strip` has it as a local; gcc 15.2 makes each as long as it finds, two, and keeps the call (-O1, -O2, -Os), where the type was read with the front end's 0 and nothing in the text said whence its length came. So both are refused for the length itself. In `hem` the length asks nothing, and the call goes. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: cut: an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refused: strip: an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-printed: hem */
/* c2r-gcc-refuses: call to 'wasted' declared with attribute error */
#define KNOWN(x) __builtin_constant_p(x)
void wasted(void) __attribute__((__error__("two ells")));
int sew(const char *, long);
int cut(long ells)
{
	if (ells != 3) return 0;
	if (sizeof(char[KNOWN(ells) ? 2 : 1]) == 2) wasted();
	return sew("cut", ells);
}
int strip(long ells)
{
	if (ells != 3) return 0;
	char cloth[KNOWN(ells) + 1];
	cloth[0] = 'c';
	if (sizeof cloth == 2) wasted();
	return sew(cloth, ells);
}
int hem(long ells)
{
	char cloth[1] = { 'h' };
	if (sizeof cloth == 1 && KNOWN(ells)) wasted();
	return sew(cloth, ells);
}
