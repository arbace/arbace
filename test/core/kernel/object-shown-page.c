/* A function that says how large what it is handed is (doc/core/SPEC.md §15.55): a clerk marks a page of so many letters. `mark` has GNU's `access`, `rule` an array whose length is its other parameter; once that is four, gcc 15.2 has the page's size, and keeps the call in both (-O1, -O2, -Os). `leaf` says nothing of its page: the call goes. The mutant doesn't ask what a function says of its own parameters. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: mark: an assertion c2r cannot decide */
/* c2r-refused: rule: an assertion c2r cannot decide */
/* c2r-printed: leaf */
/* c2r-gcc-refuses: call to 'blot' declared with attribute error */
/* c2r-mutant: sites-runs-access */
void blot(void) __attribute__((__error__("four letters")));
int ink(char *);
__attribute__((__access__(__read_write__, 1, 2))) int mark(char *page, int letters)
{
	if (letters != 4) return 0;
	if (__builtin_dynamic_object_size(page, 0) == 4) blot();
	return ink(page);
}
int rule(int letters, char page[letters])
{
	if (letters != 4) return 0;
	if (__builtin_dynamic_object_size(page, 0) == 4) blot();
	return ink(page);
}
int leaf(char *page, int letters)
{
	if (letters != 4) return 0;
	if (__builtin_dynamic_object_size(page, 0) == 4) blot();
	return ink(page);
}
