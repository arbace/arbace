/* A function of GNU's `error` that isn't called by its name (doc/core/SPEC.md §15.55): a postman may only ring where the house is known. `ring` calls through the name's address, `choose` keeps one of two in a local, `round` finds it in a table: gcc 15.2 has each call for the function itself and keeps it (-O1, -O2, -Os). c2r follows no such call, so each that uses the function so goes to C. `knock` calls it by its name, of a house nobody knows: the call goes. The mutant says nothing of such a use. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: ring: an assertion c2r cannot decide */
/* c2r-refused: choose: an assertion c2r cannot decide */
/* c2r-refused: round: an assertion c2r cannot decide */
/* c2r-printed: knock */
/* c2r-gcc-refuses: call to 'known' declared with attribute error */
/* c2r-mutant: sites-by-address */
#define KNOWN(x) __builtin_constant_p(x)
typedef void bell(void);
void known(void) __attribute__((__error__("the house is known")));
int leave(long);
static bell *const bells[] = { 0, known };
int ring(long house)
{
	if (house != 7) return 0;
	if (KNOWN(house)) (*known)();
	return leave(house);
}
int choose(long house)
{
	if (house != 7) return 0;
	bell *b = KNOWN(house) ? known : 0;
	if (b) b();
	return leave(house);
}
int round(long house)
{
	if (house != 7) return 0;
	if (KNOWN(house)) bells[1]();
	return leave(house);
}
int knock(long house)
{
	if (KNOWN(house)) known();
	return leave(house);
}
