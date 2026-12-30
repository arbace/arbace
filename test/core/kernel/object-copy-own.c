/* a unit that defines memcpy with copies of constant lengths in them (doc/core/SPEC.md §15.42): each such copy a load and a
   store, no call of the function it stands in, which would never end. Judged against gcc's object of this file, linked with
   object-copy-own.main.c. Arbace's own, EPL-1.0. */
/* c2r-opt: s */
/* c2r-relocs: memcpy */
/* c2r-relocs: memmove */
/* c2r-mutant: copy-call */
void *memcpy(void *to, const void *from, unsigned long n)
{
	char *d = to;
	const char *s = from;
	for (; n >= 8; n -= 8, d += 8, s += 8)
		__builtin_memcpy(d, s, 8);
	if (n & 4) {
		__builtin_memcpy(d, s, 4);
		d += 4, s += 4;
	}
	for (n &= 3; n; n--)
		__builtin_memmove(d++, s++, 1);
	return to;
}
