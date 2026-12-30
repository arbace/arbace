// Fixture of c2r's objects: an array that is a member of a union and shorter than it, asked in a static function that isn't declared inline.
// Where each call hands a whole named object, the bytes left in the member (type 1) are the array's own. Where a call hands a member of
// something larger, or a pointer kept in a local, c2r knows nothing (`lost`), so no number is printed there. SPEC: doc/core/SPEC.md §15.83.
// Arbace's own, EPL-1.0.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: lost parcel_read letter_read */
/* c2r-mutant: os-union */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

union card { char text[20]; long codes[5]; };
struct parcel { int grams; union card card; int stamps; };

void written(union card *v, int kind);
void told(const char *what, int kind, long part);
void covers(const char *what, unsigned long part, unsigned long there);

/* its calls hand whole objects */
static int postcard_read(union card *v, int kind)
{
	told("postcard", kind, PART(v->text));
	return kind == 2 ? v->text[1] : v->text[0];
}

/* one of its calls hands a parcel's card */
static int parcel_read(union card *v, int kind)
{
	covers("parcel's card", PART(v->text), sizeof(v->text));
	return (int)v->codes[1] + kind;
}

/* its call hands a pointer from a local */
static int letter_read(union card *v, int kind)
{
	int last = v->text[3] * 2;

	covers("letter", PART(v->text), sizeof(v->text));
	return last - kind;
}

int holiday(int kind)
{
	union card sea;

	written(&sea, kind);
	return postcard_read(&sea, kind);
}

int journey(int kind)
{
	union card hills, town;

	written(&hills, kind);
	written(&town, kind + 1);
	return postcard_read(&hills, kind) + postcard_read(&town, kind + 1);
}

int birthday(int kind)
{
	struct parcel p;

	written(&p.card, kind);
	return parcel_read(&p.card, kind);
}

int answer(int kind)
{
	union card first, second, *v = &first;

	written(&first, kind);
	written(&second, kind + 3);
	if (kind > 1)
		v = &second;
	return letter_read(v, kind);
}
