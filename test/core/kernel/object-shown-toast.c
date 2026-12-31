/* A function that takes more than it names, `...`, called through a pointer (doc/core/SPEC.md §15.55): a host rings a bell where the number of glasses is known. `feast` calls whoever is to do it with two arguments, after it asked that it is `toast`, which names one: gcc 15.2 puts it there and keeps the call (-O2, -Os). The mutant takes for the function called only one with as many parameters as there are arguments. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: toast: an assertion c2r cannot decide */
/* c2r-printed: feast supper */
/* c2r-gcc-refuses: call to 'ring' declared with attribute error */
/* c2r-mutant: sites-pointed-more */
#define KNOWN(x) __builtin_constant_p(x)
void ring(void) __attribute__((__error__("the glasses are counted")));
int pour(int);
static int toast(int glasses, ...)
{
	if (KNOWN(glasses)) ring();
	return pour(glasses);
}
int feast(int (*who)(int, ...))
{
	if (who != toast) return 0;
	return who(3, 4L);
}
int supper(int glasses) { return toast(glasses) + 1; }
