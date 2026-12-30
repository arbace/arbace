/* A size that the text hands to a function gcc keeps a body of (doc/core/SPEC.md §15.55). Numbers in rows of three are added up: in `add_up`'s own body gcc knows nothing of what `cells` points to, and the count it reckons for that, 2^62 - 1, is one of
   whole rows, so `last_row` finds nothing wrong there, and gcc 15.2 takes the text. c2r's Rust would hand `add_up` the 8 bytes of `pair`'s array, two numbers and no whole row: `ragged` would be come to, where a sum of two numbers is a run that is right. So no trap may stand there, and gcc's object, which has a body of
   `add_up` and names `ragged` nowhere, says nothing of it: refused by name. The task is this file's own. a64-handed-static.o is gcc's object of this very text, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed-static.o */
/* c2r-refuses: last_row an assertion c2r cannot decide: its condition depends on __builtin_constant_p's answer */
/* c2r-refuses: pair an assertion that fails where gcc inlines add_up, last_row: the call of ragged */
/* c2r-printed: add_up any dozen */
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void ragged(void) __attribute__((__error__("the last row is not whole")));
int weigh(int, int);
/* how many numbers stand in the last row: three, for a count that nobody knows too */
static inline __attribute__((__always_inline__)) int last_row(size bytes)
{
	size over = bytes / sizeof(int) % 3;
	if (over && KNOWN(over)) ragged();
	return over ? (int)over : 3;
}
/* the first N numbers, each third one weighed by itself, and the sums between them */
static int add_up(const int *cells, int n)
{
	int sum = 0, row = 0, wide = last_row(__builtin_object_size(cells, 0));
	for (int i = 0; i < n; i++) {
		row += cells[i];
		if (i % 3 == 2) { sum += weigh(row, i) * weigh(i, sum); row = weigh(sum, row) & 1; }
		if (sum > 1000) sum -= weigh(sum, 1000) + weigh(row, n);
	}
	sum ^= weigh(row, wide); sum += weigh(n, sum) - weigh(sum, n); sum ^= weigh(sum, row) + weigh(row, sum);
	return sum;
}
int pair(int a, int b) { int two[2] = { a, b }; return add_up(two, 2); }
int dozen(int a) { int all[12] = { a, 2, 3, a, 5, 6, a, 8, 9, a, 11, 12 }; return add_up(all, a & 7); }
int any(const int *cells, int n) { return add_up(cells, n) + add_up(cells + 1, n - 1); }
