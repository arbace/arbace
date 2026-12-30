/* An assertion in a function whose every call stands where gcc never comes (doc/core/SPEC.md §15.55): `blank` of a known, short row clears it itself, so gcc makes
   no call of `fits`, whose answer for 8 would be too large. In the Rust, whose __builtin_constant_p is 0, the other arm runs, and `fits` asks the
   same question there: 0. So the assertion is made nowhere. The mutant doesn't know it and refuses `fits`. Arbace's own, EPL-1.0. */
/* c2r-no-undef: too_large */
/* c2r-mutant: sites-dead */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
ALWAYS size fits(size n, const size place)
{
	if (KNOWN(n) && place < n)
		too_large();
	return n;
}
ALWAYS void blank(char *row, size n)
{
	if (KNOWN(n) && n <= 8) {
		row[0] = row[n / 2] = row[n - 1] = 0;
		row[1] = row[2] = row[3] = row[5] = row[6] = 0;
	} else {
		size k = fits(n, 4);
		while (k)
			row[--k] = 0;
	}
}
int left(char *row) { int sum = 0; for (int i = 0; i < 10; i++) sum += row[i]; return sum; }
int cleared(char *row) { blank(row, 8); return left(row); }
