// Fixture of c2r's objects: a pointer that is one of two members of a named object, and a row at an index that an always_inline function is
// handed as a number. Of the first gcc has the longer member's bytes for both, and c2r all that is left of the object, a row `wide`; of the
// row both have forgotten the array, and say what is left of the object. SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-rows: wide label_turned label_picked */
/* c2r-mutant: run-part-joined */
/* c2r-mutant: os-folded */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

struct label { char from[8]; char to[20]; struct { int stamps; char text[12]; } side[4]; };

void inked(struct label *l);
void glued(const char *what, const char *at, long left, int letters);

/* by the running program's number, one expression */
void label_turned(int turn, int letters)
{
	struct label l, *o = &l;
	char *at;

	inked(&l);
	at = turn & 1 ? o->from : o->to;
	glued("turned", at, PART(at), letters);
}

/* the same by two ways through the function */
void label_picked(int turn, int letters)
{
	struct label l, *o = &l;
	char *at;

	inked(&l);
	if (turn > 3)
		at = o->from;
	else
		at = o->to;
	glued("picked", at, PART(at), letters);
}

static inline __attribute__((__always_inline__)) char *side_text(struct label *l, int k)
{
	return l->side[k & 3].text;
}

void label_sided(void)
{
	struct label l, *o = &l;
	char *at;

	inked(&l);
	at = side_text(o, 1);
	glued("side", at, PART(at), -1);
}
