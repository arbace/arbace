/* A computed goto that leaves the scope of an object with a cleanup: gcc runs no handler on that way, whose target it does not know, where a `goto`
   runs it; a Rust guard's drop would run it. Refused by name (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: a computed goto in the scope of an object with a cleanup, whose handler gcc does not run on that way */
/* c2r-mutant: computed-exit */
void let_go(int *h);
extern int calls;
int way(int x)
{
	static void *const to[] = { &&one, &&two };
	{
		int h __attribute__((__cleanup__(let_go))) = x;
		if (x < 2)
			goto *to[x];
		calls += h;
	}
one:
	return 10 + calls;
two:
	return 20 + calls;
}
