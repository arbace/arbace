// Fixture of c2r's objects: a pointer declared without a value and written once, under a condition that is a constant by itself: the write
// is always come to, so the block's bytes are known where the pointer is asked later, also in a static function that it is handed to. An
// arm that a constant leaves out counts for nothing, unless a `goto` leads into it: then the bytes are those of the way taken. Where the
// running program decides between a new block and one of the caller's, nothing is known. SPEC: doc/core/SPEC.md §15.83.
// Arbace's own, EPL-1.0.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-mutant: run-sure */

#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))
#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))
#define SUMMER (1 || 0)

void *jars(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void told(const char *what, long all, long part);

/* the first operand decides */
void plums_potted(unsigned int n, int ripe, unsigned int from)
{
	int *plum;

	if (sizeof(long) == 8 || ripe)
		plum = jars(n * sizeof(int));
	if (!plum) {
		told("no plums", 0, 0);
		return;
	}
	told("plums", ALL(plum), PART(plum));
	told("plums from", ALL(&plum[from]), PART(&plum[from]));
}

/* a macro does */
void cherries_potted(unsigned int n, unsigned int from)
{
	char *cherry;

	if (SUMMER)
		cherry = jars(n + 1UL);
	if (cherry) {
		told("cherries", ALL(cherry), PART(cherry));
		told("cherries from", ALL(cherry + from), PART(cherry + from));
	}
}

/* called at one place, in a loop; the test for null is here */
static void quince_labelled(long *quince, unsigned int from)
{
	if (!quince)
		return;
	told("quinces from", ALL(&quince[from]), PART(&quince[from]));
}

void quinces_potted(unsigned int n, int ripe)
{
	long *quince;
	unsigned int i;

	if (sizeof(int) == 4 || ripe > 2)
		quince = jars(n * sizeof(long));
	for (i = 0; i < 3; i++)
		quince_labelled(quince, i);
}

/* the running program decides */
void figs_potted(unsigned int n, int ripe, short *bought)
{
	short *fig;

	if (ripe)
		fig = jars(n * sizeof(short));
	else
		fig = bought;
	if (!fig)
		return;
	told("figs", ALL(fig), PART(fig));
}

/* the first arm is left out */
void pears_potted(unsigned int n)
{
	int *pear;

	if (0)
		pear = jars(4);
	else
		pear = jars(n * 2UL * sizeof(int));
	if (!pear)
		return;
	told("pears", ALL(pear), PART(pear));
}

/* the arm that is left out is come to by a jump */
void apples_potted(unsigned int n, int windfall)
{
	long *apple;

	if (windfall)
		goto few;
	if (0) {
few:
		apple = jars(16);
	} else {
		apple = jars(n * 3UL * sizeof(long));
	}
	if (!apple)
		return;
	told("apples", ALL(apple), PART(apple));
}
