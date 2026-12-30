/* a copy of a constant 1 to 32 bytes, a move of 1 to 16, a memset of 1 to 64 (doc/core/SPEC.md §15.42), loads and stores, as gcc expands its builtin: a number read and
   written at any address by __builtin_memcpy, two at once into a local of two members, in a packed structure, with an effect in an address, its value used, a move of
   bytes that overlap, a float's bits, a pointer; and a copy of no constant length and a move of 12, calls on both sides. A shop's book, its sums where the last word ended: the tasks are this file's own.
   Judged against gcc's object of this file, linked with object-copy.main.c. Arbace's own, EPL-1.0. */
/* c2r-opt: s */
/* c2r-relocs: memcpy */
/* c2r-relocs: memmove */
/* c2r-relocs: memset */
/* c2r-one-access: owed mov|movq|imul|imulq */
/* c2r-one-access: change mov|movl|sub|subl */
/* c2r-one-access: weighed mov|movq|add|addq */
/* c2r-mutant: copy-call */
/* c2r-mutant: copy-short */
typedef unsigned long u64;
struct price { unsigned pounds, pence; };
struct parcel { char tag; u64 weight; } __attribute__((packed));

/* sums read out of the book, eight bytes, four, two, one, and a price in one piece */
u64 owed(const void *book, u64 tip) { u64 sum; __builtin_memcpy(&sum, book, sizeof sum); return sum * 3 + tip; }
unsigned change(const void *book, unsigned paid) { unsigned sum; __builtin_memcpy(&sum, (const char *)book + 6, sizeof sum); return paid - sum; }
unsigned short page(const void *book) { return ({ unsigned short n; __builtin_memcpy(&n, book, 2); n; }) % 500; }
unsigned char letter(const char *book) { return ({ unsigned char c; __builtin_memcpy(&c, book + 1, 1); c; }) ^ 32; }
u64 price(const void *book) { struct price p; __builtin_memcpy(&p, book, sizeof p); return p.pounds * 240ul + p.pence; }
/* and written into it */
u64 enter(char *book, u64 sum, int line) { sum -= line; __builtin_memcpy(book + line, &sum, sizeof sum); return sum; }
void enter_goods(void *book, unsigned each, unsigned pieces) { ({ __typeof__(each) sum = each * pieces; __builtin_memcpy(book, &sum, sizeof sum); }); }
/* a parcel's weight stands behind its tag, at an odd place */
u64 weighed(const void *p) { return ((const struct parcel *)p)->weight + 5; }
void stamped(void *p, u64 weight) { ((struct parcel *)p)->weight = weight - 5; }
char doubled(struct parcel *p) { p->weight *= 2; return p->tag; }

int same(const unsigned char *a, const unsigned char *b, u64 n)
{
	while (n >= 8) {
		if (({ u64 word; __builtin_memcpy(&word, a, 8); word; }) != ({ u64 word; __builtin_memcpy(&word, b, 8); word; }))
			return 0;
		a += 8, b += 8, n -= 8;
	}
	while (n--)
		if (*a++ != *b++)
			return 0;
	return 1;
}

char *step(char **to, const char **from)
{
	char *r = __builtin_memcpy((*to)++, (*from) += 2, 4);
	return r + 1;
}
void shift(char *p) { __builtin_memmove(p + 1, p, 8); }
unsigned bits(float f) { unsigned u; __builtin_memcpy(&u, &f, sizeof f); return u; }
void *load(void *const *p) { return (char *)({ void *v; __builtin_memcpy(&v, p, sizeof v); v; }) + 1; }
void text(char *p) { __builtin_memcpy(p, "abc", 4); }
void move16(char *p) { __builtin_memmove(p + 5, p, 16); }
void move12(char *p) { __builtin_memmove(p + 5, p, 12); }
void pair(void *d, const void *s) { __builtin_memcpy(d, s, 16); }
void odd(void *d, const void *s) { __builtin_memcpy(d, s, 7); }
void clear(void *d) { __builtin_memset(d, 0, 64); }
int filled;
void *fill(char *d) { return __builtin_memset(d + 1, 0x100 + filled++, 12); }
void any(void *d, const void *s, u64 n) { __builtin_memcpy(d, s, n); }
