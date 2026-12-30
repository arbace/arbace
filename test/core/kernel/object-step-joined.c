// Fixture of c2r's objects: steps that gcc doesn't add up. A number added under a condition and a number taken off after it are two to gcc,
// and so are a number kept in the pointer and the running program's after it. The last member of a named object ends where the object
// does and begins later, so it isn't the whole of it. SPEC: doc/core/SPEC.md §15.83. No size is printed (`sure` is 0): the mutants
// show in the rows alone. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-rows: wide rim_gone_round */
/* c2r-mutant: run-joined */
/* c2r-mutant: run-part-end */

struct pan { int size; char handle[4]; char base[16]; };

void *cast(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void oiled(struct pan *p);
void scraped(const char *what, int sure, long left);

/* eight on under a condition, then twelve back */
void rim_gone_round(unsigned long bytes, int on)
{
	char *rim = cast(bytes);

	if (on)
		rim += 8;
	rim -= 12;
	scraped("rim", 0, (long)__builtin_dynamic_object_size(rim, 0));
}

/* two in front of the last member, then further */
void base_scraped(int back)
{
	struct pan p;
	char *at;

	oiled(&p);
	at = p.base - 2;
	at -= back;
	scraped("base", 0, (long)__builtin_dynamic_object_size(at, 1));
}
