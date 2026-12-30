/* A call by the name that takes its own function's attributes over (doc/core/SPEC.md §15.53): printed as a call of any alias, for the attributes say nothing to one that calls it. `weigh` calls by the name and by the function's own, and hands the
   name on to one that calls what it is given. Under the mutant c2r refuses the use, as it did before. A mill's scales, beside object-module-pointers.c. Judged with object-copy-called.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: copy-body */
/* c2r-mutant-refused: of attribute copy */
#define A(...) __attribute__((__VA_ARGS__))
static long A(noinline, unused, section(".scales.text")) scale(long sack, int tare) { return sack * 16 - tare; }
long mill_scale(long, int) A(copy(scale)) A(alias("scale"));
static long A(noinline) both_pans(long (*pan)(long, int), long sack) { return pan(sack, 1) + pan(sack + 2, 5); }
long weigh(long sack)
{
	long n = mill_scale(sack, 3);
	n = n * 7 + scale(n, 2);
	return n - both_pans(mill_scale, sack);
}
