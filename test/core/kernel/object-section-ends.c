/* the ends of a section, which the linker names, in an object (doc/core/SPEC.md §15.39): the unit fills the section with the entries of
   two objects and walks it from its start to its stop; the harness's file adds a third. Judged against gcc's object of this file, linked
   with object-section-ends.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: __start_notes */
/* c2r-mutant: section-bound-object */
struct note { int id, weight; };
extern struct note __start_notes[], __stop_notes[];

static struct note first __attribute__((used, section("notes"))) = { 1, 10 };
struct note second __attribute__((section("notes"))) = { 2, 200 };

int weigh(void)
{
	int s = 0;
	for (struct note *n = __start_notes; n < __stop_notes; n++)
		s += n->weight;
	return s;
}

long count(void) { return __stop_notes - __start_notes; }
