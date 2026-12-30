/* asm1-1226 (doc/core/SPEC.md §15.3): a struct of bit-fields, aligned as their declared type, inside a packed struct (through an
   anonymous union, an array, a struct of its own): Rust lets no type with repr(align) stand there, so its alignment is a field's of
   no size. A struct outside of any packed one keeps the attribute. */
/* c2r-text: c2r_al_0: [u32; 0] */
/* c2r-text: c2r_al_0: [u64; 0] */
/* c2r-text: align(4) */
/* c2r-mutant: packed-align */
struct __attribute__((packed)) entry {
	unsigned short port;
	union {
		unsigned int both;
		struct { unsigned int id : 16, flags : 16; } parts;
	};
	unsigned long due;
	char kind;
};
struct wide { unsigned long low : 40; unsigned long high : 24; };
struct holder { struct wide w[2]; };
struct __attribute__((packed)) deep { char tag; struct holder h; };
struct plain { unsigned int a : 3; unsigned int b : 29; };

struct entry table[2] = {
	{ 80, { 0x00030007 }, 1UL << 33, 'a' },
	{ .kind = 'b', .parts = { .flags = 9, .id = 21 }, .due = 77 },
};
struct deep one = { 'x', { { { 1, 2 }, { 3, 4 } } } };
struct plain p = { 5, 6 };

int sizes(int which)
{
	switch (which) {
	case 0: return sizeof(struct entry);
	case 1: return _Alignof(struct entry);
	case 2: return sizeof(struct deep);
	case 3: return _Alignof(struct holder);
	default: return _Alignof(struct plain);
	}
}
unsigned int id_of(const struct entry *e) { return e->parts.id * 100000u + e->parts.flags; }
void set(struct entry *e, unsigned int id, unsigned int flags) { e->parts.flags = flags; e->parts.id = id; e->port++; }
unsigned long sum(const struct deep *d) { return d->h.w[0].low + d->h.w[0].high + d->h.w[1].low * d->h.w[1].high; }
struct deep made(unsigned long high) { struct deep d = one; d.h.w[1].high = high; return d; }
unsigned int plain_of(struct plain q) { return q.a * 1000u + q.b; }
