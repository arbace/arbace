/* a unit that defines memset, memcpy, memmove, memcmp and strlen where its options leave them builtins (doc/core/SPEC.md §15.42): a loop
   of theirs, in a function of the unit's inlined into them too, and a builtin of a constant length in them never become a call of the
   function itself. Judged against gcc's object of this file, linked with object-idiom-own.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fbuiltin */
/* c2r-mutant: own-idiom */
/* c2r-opt: s */
/* c2r-opt: 2 */
/* c2r-opt: 3 */
/* c2r-relocs: memset */
/* c2r-relocs: memcpy */
/* c2r-relocs: memmove */
/* c2r-relocs: memcmp */
/* c2r-relocs: bcmp */
/* c2r-relocs: strlen */
/* c2r-mutant: copy-call */
typedef unsigned long size;

static void bytes(char *d, char c, size n) { for (size i = 0; i < n; i++) d[i] = c; }
static void across(char *restrict d, const char *restrict s, size n) { for (size i = 0; i < n; i++) d[i] = s[i]; }

void *memset(void *to, int c, size n)
{
	char *d = to;
	for (; n >= 64; n -= 64, d += 64)
		__builtin_memset(d, c, 64);
	bytes(d, c, n);
	return to;
}
void *memcpy(void *to, const void *from, size n)
{
	char *d = to;
	const char *s = from;
	for (; n >= 32; n -= 32, d += 32, s += 32)
		__builtin_memcpy(d, s, 32);
	across(d, s, n);
	return to;
}
void *memmove(void *to, const void *from, size n)
{
	char *d = to;
	const char *s = from;
	if (d < s)
		for (size i = 0; i < n; i++)
			d[i] = s[i];
	else
		while (n--)
			d[n] = s[n];
	return to;
}
int memcmp(const void *a, const void *b, size n)
{
	const unsigned char *x = a, *y = b;
	for (; n; n--, x++, y++)
		if (*x != *y)
			return *x - *y;
	return 0;
}
size strlen(const char *s)
{
	const char *p = s;
	while (*p)
		p++;
	return p - s;
}
