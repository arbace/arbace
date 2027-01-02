/* The builtin bzero in the unit's own bzero (doc/core/SPEC.md §15.42): gcc makes it a call of memset, which has an end; as a call by its name it would be the function's own, without one:
   refused by name. Arbace's own. */
/* c2r-refused: __builtin_bzero in bzero itself */
/* c2r-relocs: bzero */
/* c2r-mutant: builtin-own */
unsigned long cleared;
void bzero(void *p, unsigned long n)
{
	if (n)
		__builtin_bzero(p, n);
	cleared += n;
}
