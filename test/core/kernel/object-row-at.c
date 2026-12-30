// Fixture of c2r's objects: a step back by the running program's number from a row at a fixed index of a member with two dimensions: the part is
// the whole member, so the rows before are reached and nothing in front of the first; with three dimensions it is the row of rows alone.
// SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: run-row-at */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

struct theatre { int doors; char seats[4][10]; short prices[2][3][5]; long owner; };

void counted(const char *what, long bytes);
void swept(struct theatre *o);

/* the third row of four */
void seats_from(struct theatre *o, int step)
{
	char *seat = o->seats[2] + step;

	o->doors++;
	counted("seats", PART(seat));
}

/* the first row: nothing before it */
void front_from(struct theatre *o, int step)
{
	char *seat = o->seats[0] + step;

	counted("front", PART(seat));
}

/* the last row of the second price list */
void prices_from(struct theatre *o, long step)
{
	short *price = o->prices[1][2] + step;

	counted("prices", PART(price));
}

/* a pointer kept to the row, moved after */
void seats_back(struct theatre *o, int by)
{
	char *seat = o->seats[3];

	seat -= by;
	counted("back", PART(seat));
}

/* the second row of a named object's */
void seats_own(int step)
{
	struct theatre here;
	char *seat = here.seats[1] + step;

	swept(&here);
	counted("own", PART(seat));
}
