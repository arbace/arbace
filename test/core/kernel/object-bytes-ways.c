/* The bytes behind a pointer that more than one write may have given: the most of what these give, where all are known; null, or a pointer of which nothing is known, among them: unknown
   (doc/core/SPEC.md §15.83). A bookshelf that is one of two, of one length or of two, and how many books of a breadth that only the running program has stand on it; one book more is told, in both.
   Judged with object-bytes-ways.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-ways */
typedef unsigned long size;
#define ALWAYS static inline __attribute__((__always_inline__))
void *room(size n) __attribute__((alloc_size(1)));
void *plain(size n);
void *niche(int wall, size n) __attribute__((alloc_size(2)));
void fill(void *to, size n);
void floor_has(int books, size broad);
extern int counting, other;
ALWAYS long rest(const void *p) { return __builtin_object_size(p, 0); }
ALWAYS long part(const void *p) { return __builtin_object_size(p, 1); }
struct label { int no; char name[6]; char owner[9]; };

/* how many of MANY books stand on the shelf, a book as long as it is broad; the others lie on the floor */
ALWAYS int stands(void *shelf, int many, size broad)
{
	int most = rest(shelf) / (long)broad;
	if (many <= most) { fill(shelf, many * broad); return many; }
	fill(shelf, most * broad);
	floor_has(many - most, broad);
	return most;
}
int alike(int many, size broad)
{
	void *shelf = ({ char *s; if (counting) { counting++; s = room(960); } else s = room(960); s; });
	return stands(shelf, many, broad);
}
int one_longer(int many, size broad)
{
	char *shelf = room(700);
	if (other) shelf = niche(many & 3, 1200);
	return stands(shelf + 40, many, broad);
}
void sizes(long *a, char *u, struct label *l)
{
	static char ten[10], twenty[20];
	char own[7], *p, *q;
	fill(own, 0);
	if (counting) p = room(100); else p = room(40);
	a[0] = rest(p); a[1] = part(p + 1);
	if (other) q = p; else q = room(120);
	a[2] = rest(q);
	if (counting) p = room(100); else p = 0;
	a[3] = rest(p);
	if (counting) p = room(100); else p = plain(100);
	a[4] = rest(p);
	if (counting) p = room(100); else if (other) p = ten; else p = twenty;
	a[5] = rest(p); a[6] = part(p);
	p = own; if (other) p = p + 2;
	a[7] = rest(p);
	if (counting) u = room(9);
	a[8] = rest(u);
	if (counting) p = l->name; else p = l->owner;
	a[9] = rest(p); a[10] = part(p);
}
