/* A number counted down as it is asked for (doc/core/SPEC.md §15.55): a doorman tears off a ticket and lets nobody in where it wasn't the last. gcc 15.2 knows then that none is left, and keeps the call in `last` (-O1, -O2, -Os): what `n--` gives is the number that stood there. `next` counts and asks nothing before: the call goes. The mutant has the counting give a number that says nothing of any other. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: last: an assertion c2r cannot decide */
/* c2r-printed: next */
/* c2r-gcc-refuses: call to 'sold_out' declared with attribute error */
/* c2r-mutant: witness-counted */
#define ALWAYS static inline __attribute__((__always_inline__))
void sold_out(void) __attribute__((__error__("the tickets are counted")));
int admit(int);
int last(int tickets)
{
	if (tickets-- != 1) return 0;
	if (__builtin_constant_p(tickets)) sold_out();
	return admit(tickets);
}
int next(int tickets)
{
	int before = tickets--;
	if (__builtin_constant_p(tickets > 3)) sold_out();
	return admit(before);
}
