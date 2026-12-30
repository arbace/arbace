// Fixture of c2r's objects: the bytes left behind an element of an array member, asked by a function gcc makes part of its caller. Nobody
// knows the whole structure, a parameter's: the member's own bytes give the size, and an element's number under 0 or past the end gives 0.
// SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-mutant: run-part-alone */
/* c2r-mutant: run-ahead */

#define LEFT(p) ((long)__builtin_dynamic_object_size(p, 1))

struct garden {
	int number;
	unsigned char bed[64];
	short rows[12];
	int visits;
};

void counted(const char *who, long left);

/* how many whole boxes of eight still fit from this plant on */
static inline long boxes_from(unsigned char *plant)
{
	long left = LEFT(plant);

	counted("boxes", left);
	return left / 8;
}

/* the same question of wider elements; the marker says on which side of the middle */
static inline __attribute__((__always_inline__)) int side_of(short *row, int marker)
{
	unsigned long left = __builtin_dynamic_object_size(row, 1);

	counted("side", left);
	return left > 12 ? marker : -marker;
}

long garden_boxes(struct garden *g, int plant)
{
	g->visits++;
	return boxes_from(&g->bed[plant]) + g->number;
}

int garden_side(int row, struct garden *g)
{
	int side = side_of(g->rows + row, g->number);

	g->visits += 10;
	return side;
}

/* asked where it stands, no call between */
long garden_left(const struct garden *g, long plant)
{
	return LEFT(&g->bed[plant]);
}
