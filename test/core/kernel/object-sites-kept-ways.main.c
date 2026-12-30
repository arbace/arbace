/* Beside object-sites-kept-ways.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *malloc(size), *memcpy(void *, const void *, size);
struct jar { int id; long *notes, *more; };
void *box(size n) { return malloc(n < 4096 ? 4096 : n); }
void fill(void *to, const void *from, size n) { if (from) memcpy(to, from, n); printf("%ld ", ((long *)to)[1]); }
void short_of_room(void) { printf("short\n"); }
union two { long *a; char *b; };
struct outer { int n; struct jar in; };
struct shelf { long *rows[4]; };
struct still { long *volatile notes; };
void by_value(struct jar *), by_copy(struct jar *, struct jar *), by_literal(struct jar *, struct jar *), by_nested(struct outer *, struct jar *), by_memcpy(struct jar *, struct jar *), by_outer(struct jar *),
	by_row(struct jar *, int), by_static(struct jar *), by_union(union two *, struct jar *), by_shelf(struct shelf *, struct jar *, int), lent_after(struct jar *, void (*)(long **)),
	nothing(struct jar *, struct jar *), another(struct jar *, struct jar *), no_size(struct jar *, struct jar *), restless(struct still *, struct jar *);
static void use(long **p) { printf("%ld\n", (*p)[2]); }
int main(void)
{
	static long some[512], old[512], more[512];
	struct jar a = { 1, old, 0 }, b = { 2, some, more }; union two u; struct outer o; struct shelf s; struct still t;
	for (int i = 0; i < 512; i++) some[i] = i * 3 + 1;
	by_value(&b); by_copy(&a, &b); by_literal(&a, &b); by_nested(&o, &b); by_memcpy(&a, &b); by_outer(&b); by_row(&b, 3); by_static(&b); by_union(&u, &b); by_shelf(&s, &b, 2); lent_after(&b, use);
	a.notes = old; nothing(&a, &b); another(&a, &b); no_size(&a, &b); restless(&t, &b); printf("%ld\n", more[5]);
	return 0;
}
