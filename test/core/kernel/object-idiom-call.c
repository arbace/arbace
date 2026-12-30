/* a call of the builtin memcmp of a constant length in memcmp itself (doc/core/SPEC.md §15.42): gcc may expand it; as a call it would be the
   function's own, without an end: refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: a call of the builtin memcmp in memcmp itself */
/* c2r-relocs: memcmp */
/* c2r-mutant: copy-own */
int memcmp(const void *a, const void *b, unsigned long n)
{
	const unsigned char *x = a, *y = b;
	for (; n >= 1; n--, x++, y++)
		if (__builtin_memcmp(x, y, 1))
			return *x - *y;
	return 0;
}
