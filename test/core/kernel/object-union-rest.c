/* A union's bytes past the member its value is made from, read by another: C's are zero for empty braces, a member left out and a static; Rust's were undefined,
   whose read LLVM makes a trap at opt-level 2 (gcc's pr19687; doc/core/SPEC.md §15.3, §15.67). Arbace's own, EPL-1.0. */
/* c2r-mutant: union-rest */
union wide { char c; int all[4]; };
struct box { int before; union wide w; };
static union wide first = { .c = 7 };
static const union wide fixed = { .c = 9 };
static struct box part = { 3 };
static inline int sum(const union wide *w)
{
	int s = 0;
	for (int i = 0; i < 4; i++)
		s += w->all[i];
	return s;
}
int empty(void)
{
	union wide t = {};
	return sum(&t);
}
int named(int v)
{
	union wide t = { .c = v };
	return t.all[0] & 0xff;
}
int inside(int v)
{
	struct box b = { v };
	return b.before + sum(&b.w);
}
int statics(void)
{
	return sum(&first) + 100 * sum(&fixed) + 10000 * sum(&part.w);
}
