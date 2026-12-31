/* A jug that a function chooses (doc/core/SPEC.md §15.55): `shelf` hands the innkeeper the house's small jug for few guests, and for many the one he brings himself, whose size nobody knows. Once the many are gone, gcc 15.2 knows which jug it was, has its size, four, and keeps the call in `serve` (-O1, -O2, -Os), where c2r's rules for sizes say the unknown. That is an answer only where nobody can know more: in `borrow` the jug comes from another unit, and the call goes. The mutant takes a pointer for one of several only where a `?:` stands before its eyes. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: serve: an assertion c2r cannot decide */
/* c2r-printed: borrow */
/* c2r-gcc-refuses: call to 'spilt' declared with attribute error */
/* c2r-mutant: sites-runs-maker */
#define ALWAYS static inline __attribute__((__always_inline__))
void spilt(void) __attribute__((__error__("the jug is known")));
int pour(char *, int);
char *lent(int);
static char small[4];
ALWAYS char *shelf(int guests, char *own)
{
	return guests < 5 ? small : own;
}
int serve(int guests, char *own)
{
	char *jug = shelf(guests, own);
	if (guests >= 5) return 0;
	if (__builtin_constant_p(guests < 5) && __builtin_object_size(jug, 0) == 4) spilt();
	return pour(jug, guests);
}
int borrow(int guests)
{
	char *jug = lent(guests);
	if (guests >= 5) return 0;
	if (__builtin_constant_p(guests < 5) && __builtin_object_size(jug, 0) == 4) spilt();
	return pour(jug, guests);
}
