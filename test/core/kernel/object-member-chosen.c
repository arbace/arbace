// Fixture of c2r's objects: a wardrobe's compartments. An inline function gives back one of its arrays, chosen by a kind, or a null pointer
// for a kind it doesn't know. Once the caller has tested that pointer, the bytes left in the member (type 1) are those of the array it came
// by, also after it was moved on. The block of a parameter or of an allocation may end sooner, so the rows say `wide` there, with gcc's
// numbers. Two rails lie at one place with different lengths: c2r says the longer one's bytes for both, so no number is printed there.
// SPEC: doc/core/SPEC.md §15.83. Arbace's own, EPL-1.0.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: wide compartment_filled wardrobe_built coat_hung */
/* c2r-mutant: run-members */
/* c2r-mutant: run-members-first */

#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))

enum kind { HATS, SOCKS, TIES, SCARVES, SHOES };

struct wardrobe {
	int doors;
	char hats[12];
	union {
		struct { char socks[20]; char ties[7]; } summer;
		struct { int moths; char scarves[48]; } winter;
	} season;
	char shoes[30];
};

struct hall { int lamps; union { char coats[24]; char jackets[16]; } rail; int mat; };
struct house { int rooms; struct wardrobe *wardrobe; };

void *carpenter(unsigned long bytes) __attribute__((__alloc_size__(1), __malloc__));
void told(const char *what, int kind, long part);
void covers(const char *what, unsigned long part, unsigned long there);

static inline __attribute__((__always_inline__)) char *compartment(struct wardrobe *w, int kind)
{
	switch (kind) {
	case HATS:
		return w->hats;
	case SOCKS:
		return w->season.summer.socks;
	case TIES:
		return w->season.summer.ties;
	case SCARVES:
		return w->season.winter.scarves;
	case SHOES:
		return w->shoes;
	}
	return 0;
}

/* the wardrobe is a parameter */
void compartment_filled(struct wardrobe *w, int kind, unsigned int used)
{
	char *room = compartment(w, kind);

	if (!room) {
		told("no such compartment", kind, 0);
		return;
	}
	told("compartment", kind, PART(room));
	room += used;
	told("still free", kind, PART(room));
}

/* a pointer in memory leads to it */
void house_searched(struct house *h, int kind, unsigned int used)
{
	struct wardrobe *w = h->wardrobe;
	char *room = compartment(w, kind);

	if (!room)
		return;
	told("in the house", kind, PART(room));
	room += used;
	told("not yet searched", kind, PART(room));
}

/* it was just built */
void wardrobe_built(int kind, unsigned int used)
{
	struct wardrobe *w = carpenter(sizeof(*w));
	char *room;

	if (!w)
		return;
	room = compartment(w, kind);
	if (!room)
		return;
	told("built", kind, PART(room));
	room += used;
	told("built and used", kind, PART(room));
}

/* two arrays at one place, by an `if` */
static inline __attribute__((__always_inline__)) char *rail_of(struct hall *h, int kind)
{
	if (kind == 0)
		return h->rail.coats;
	if (kind == 1)
		return h->rail.jackets;
	return 0;
}

void coat_hung(struct hall *h, int kind, unsigned int hung)
{
	char *rail = rail_of(h, kind);

	if (!rail)
		return;
	covers("rail", PART(rail), kind ? 16 : 24);
	rail += hung;
	covers("rest of the rail", PART(rail), (kind ? 16 : 24) - hung);
}
