/* A call that the last number of a counter alone comes to (doc/core/SPEC.md §15.55): 12 where the loop ends, one past its last turn, and less than nothing once it is taken from 11, a great size
   where it is compared. gcc 15.2 keeps the call at -O1, -O2 and -Os. A reckoning with a bound one less, without the step, without what the loop leaves, without the sign's turn, or with
   the number for a size that nobody knows, which is what the check alone is told of its tray, finds no run that comes to it. Refused by name. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-range-edge */
/* c2r-mutant: sites-range-write */
/* c2r-mutant: sites-range-end */
/* c2r-mutant: sites-range-sign */
/* c2r-mutant: sites-range-size */
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
int ask(int);
int fill(void *, size);
static inline __attribute__((__always_inline__)) void fits(void *tray, size n) { if (n > __builtin_object_size(tray, 0) && __builtin_constant_p(n)) past(); }
/* muffins, one tin after the other from the fourth on, and a tray for what the oven has room for besides */
int last(void)
{
	char tray[16];
	int tins;
	for (tins = 3; tins < 12; tins++) ask(tins);
	fits(tray, 11 - tins);
	return fill(tray, 3) + tins;
}
