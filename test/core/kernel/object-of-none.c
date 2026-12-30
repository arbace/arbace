/* GNU's union of no member, which Rust has not (a structure of no field), and its array of no element never written, read past its end
   by a loop that does not run: no `&raw mut` of a static that is not mut (doc/core/SPEC.md §15.67). Arbace's own, EPL-1.0. */
/* c2r-mutant: union-none */
union none { };
struct holds { union none n; int a; };
union none one;
static union none two = { };
static int rows[][4] = { };
static union none passed(union none a) { return a; }
int members(int x)
{
	union none n = { };
	struct holds h = { { }, x };
	one = passed(n);
	n = two;
	return h.a + 10 * (int)sizeof n + 100 * (int)sizeof h;
}
int past(int stop)
{
	int sum = 1;
	for (int i = 0; i < stop; i++)
		sum += rows[3][0];
	return sum;
}
