// Fixture of c2r's objects: crates come as bytes into a buffer of a function's own and are read there as a structure. By Rust's rules a member may be read by way of
// a pointer only where the pointer is aligned as the whole structure asks, though the member is a byte; so the buffer is aligned as the structure that it is cast to. gcc gives an array of
// this length 16. A buffer that is read as bytes alone stays as it is. SPEC: doc/core/SPEC.md §15.20. Arbace's own.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: lent-align */

struct crate { unsigned owner; unsigned char size, colour; unsigned char goods[2]; };
struct pallet { long weight; struct crate crate; };

void unloaded(void *to, unsigned long n, unsigned long at_least);
void shown(const char *what, long a, long b);
int looked_at(unsigned char *a, unsigned char *b);

/* a pointer kept, a byte in front and a byte behind */
int crate_read(char c)
{
	unsigned char near = c, buf[sizeof(struct crate) + 1021], after = c;
	struct crate *crate = (struct crate *)buf;

	crate->size = 0;
	unloaded(buf, sizeof(buf), __alignof__(struct crate));
	shown("crate", crate->size, crate->colour);
	return looked_at(&near, &after);
}

/* cast where it is read, by its first byte's address */
int pallet_read(char c)
{
	unsigned char near = c, buf[sizeof(struct pallet) + 1025], after = c;

	unloaded(buf, sizeof(buf), __alignof__(struct pallet));
	shown("pallet", ((struct pallet *)&buf[0])->crate.colour, ((struct pallet *)&buf[0])->weight);
	return looked_at(&near, &after);
}

/* by way of a pointer to nothing in particular */
int void_read(char c)
{
	unsigned char near = c, buf[sizeof(struct pallet) + 1027], after = c;
	struct pallet *p = (void *)buf;

	unloaded(buf, sizeof(buf), __alignof__(struct pallet));
	shown("pallet again", p->crate.goods[1], p->crate.owner);
	return looked_at(&near, &after);
}

/* two words read as one long */
long words_read(char c)
{
	unsigned char near = c, after = c;
	unsigned words[257];

	unloaded(words, sizeof(words), sizeof(long));
	return *(long *)words + looked_at(&near, &after);
}

/* bytes, and nothing else */
int bytes_read(char c)
{
	unsigned char near = c, buf[1021], after = c;

	unloaded((char *)buf, sizeof(buf), 1);
	return buf[3] + looked_at(&near, &after);
}
