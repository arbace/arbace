/* Beside object-sites-kept-behind.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *malloc(size), *memcpy(void *, const void *, size);
struct jar { int id; long *notes, *more; };
void *box(size n) { return malloc(n < 4096 ? 4096 : n); }
void fill(void *to, const void *from, size n) { if (from) memcpy(to, from, n); printf("%ld ", ((long *)to)[1]); }
void short_of_room(void) { printf("short\n"); }
void by_address(struct jar *, struct jar *), at_address(struct jar *, struct jar *), not_lent(long **, struct jar *, struct jar *);
int main(void)
{
	static long some[512], old[512], *one;
	struct jar a = { 1, old, old }, b = { 2, some, 0 };
	for (int i = 0; i < 512; i++) some[i] = i * 3 + 1;
	by_address(&a, &b); at_address(&a, &b); not_lent(&one, &a, &b); printf("%ld\n", old[5]);
	return 0;
}
