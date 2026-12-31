/* A place that was written before it is read (doc/core/SPEC.md §15.55): a clerk enters as many seals in one book as in another, then compares the first book with the number entered. The two may be one book, but it holds the same number all the same: gcc 15.2 knows, and keeps the call in `enter` (-O1, -O2, -Os). A number loaded through a pointer from outside is free only as long as the function has stored nothing and called nobody. `open_book` looks first: the call goes. The mutant takes it for free at any time. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: enter: an assertion c2r cannot decide */
/* c2r-printed: open_book */
/* c2r-gcc-refuses: call to 'sealed' declared with attribute error */
/* c2r-mutant: witness-first */
#define ALWAYS static inline __attribute__((__always_inline__))
void sealed(void) __attribute__((__error__("the seals are as entered")));
int stamp(int);
struct book { int leaves, seals; };
int enter(struct book *mine, struct book *yours, int seals)
{
	mine->seals = seals;
	yours->seals = seals;
	if (__builtin_constant_p(mine->seals == seals)) sealed();
	return stamp(mine->leaves);
}
int open_book(struct book *mine, int seals)
{
	if (__builtin_constant_p(mine->seals == seals)) sealed();
	mine->seals = seals;
	return stamp(mine->leaves);
}
