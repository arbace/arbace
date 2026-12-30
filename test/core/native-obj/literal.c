/* Our own writing (knative-1226): objects whose initializer is a compound literal, its bytes and addresses copied, the literal itself no object of the unit's.
 * nobj-regs: body
 * nobj-absent: one.clit
 * nobj-absent: two.clit
 * nobj-absent: three.clit
 * nobj-absent: four.clit
 * nobj-absent: get.clit
 * nobj-absent: none.clit
 * nobj-absent: seven.clit
 * nobj-mutant: literal-kept
 * nobj-mutant: copy-bytes
 */
struct fruit { const char *name; int ripe; }; typedef struct { short jars; struct fruit of; } jam;
struct spoon { short size; int *stirs; char mark; };
static int stirred;
static jam one = (jam) { .jars = 9, .of = { "plum", 5 } };
jam two = { 1, .of = (struct fruit) { .ripe = 3, .name = "pear" } };
struct spoon three[2] = { [1] = (struct spoon) { 4, &stirred, 'x' }, [0] = { .mark = 'y' } };
static jam none = (jam) { 0 }, nothing = (jam) { .of = (struct fruit) { 0 }, .jars = 0 }; /* a literal without a byte to store */
jam seven = { .of = (struct fruit) { 0 }, .jars = 7 };
static struct { jam in; int shelf; } four = { (jam) { .of = { .ripe = 1 } }, 4 };
struct spoon *far = &(struct spoon) { 6, &stirred, 'z' }; /* this one's address is held: it stays */
long get(int i)
{
	static jam in = (jam) { 8, { "fig", 7 } };
	if (!i) return stirred++ * 100 + four.shelf * 10 + four.in.of.ripe;
	long sum = ++in.jars * 1000 + in.of.ripe * 100 + in.of.name[2];
	one.jars -= 2; sum += one.jars + one.of.ripe * 7 + one.of.name[1];
	return sum + (none.of.name == 0) * 5 + ++nothing.jars + ++none.jars * 3 + seven.jars - seven.of.ripe;
}
int *which(int i) { return i ? far->stirs : three[1].stirs; }
