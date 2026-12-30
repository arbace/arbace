/* Bit-fields' accessors, printed only where the unit's text calls them (doc/core/SPEC.md §15.86): of every other field, and of a structure only
   pointed to or copied, the Rust has the bytes and no function. Judged against gcc's object of this file, linked with object-bits-called.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-text: fn c2r_get_flags__read( */
/* c2r-text: fn c2r_set_flags__written( */
/* c2r-text: fn c2r_get_flags__both( */
/* c2r-text: fn c2r_set_flags__both( */
/* c2r-text: fn c2r_vget_flags__watched( */
/* c2r-text: fn c2r_set_flags__given( */
/* c2r-text: fn c2r_get_flags__behind( */
/* c2r-no-text: fn c2r_set_flags__read( */
/* c2r-no-text: fn c2r_get_flags__written( */
/* c2r-no-text: fn c2r_set_flags__watched( */
/* c2r-no-text: flags__unused( */
/* c2r-no-text: flags__placed( */
/* c2r-no-text: parcel__weight( */
/* c2r-mutant: acc-all */
/* c2r-mutant: acc-calls */
struct flags {
	unsigned read : 3, written : 5;
	int both : 9;
	unsigned watched : 4, unused : 7, given : 6, placed : 2;
	unsigned long behind : 40;
};
struct parcel { unsigned weight : 12, kind : 4; };
/* a static's fields are its bytes: no accessor */
struct flags first = { .read = 5, .written = 17, .both = -200, .watched = 9, .unused = 70, .given = 33, .placed = 2, .behind = 0x123456789aUL };
struct parcel kept;
int read_one(const struct flags *f) { return f->read; }
void write_one(struct flags *f, unsigned n) { f->written = n; }
int both_ways(struct flags *f) { return f->both += 3; }
int watch(const volatile struct flags *f) { return f->watched; }
/* only an object's initializer sets this one, and only a function inlined from another reads the last */
struct flags made(int n) { struct flags v = { .given = n }; return v; }
static inline unsigned long far(const struct flags *f) { return f->behind; }
unsigned long twice(const struct flags *f) { return far(f) * 2; }
void copy(struct parcel *to, const struct parcel *from) { *to = *from; kept = *from; }
