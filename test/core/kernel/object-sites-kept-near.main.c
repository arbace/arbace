/* Beside object-sites-kept-near.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *malloc(size), *memcpy(void *, const void *, size);
struct jar { int id; long *notes, *more; };
void *box(size n) { return malloc(n < 4096 ? 4096 : n); }
void fill(void *to, const void *from, size n) { if (from) memcpy(to, from, n); printf("%ld ", ((long *)to)[1]); }
void short_of_room(void) { printf("short\n"); }
void by_helper(struct jar *, struct jar *), by_caller(struct jar *, struct jar *), by_both(struct jar *, struct jar *), alone(struct jar *, struct jar *), by_apart(struct jar *, struct jar *);
int main(void)
{
	static long some[512], old[512];
	struct jar a = { 1, old, old }, b = { 2, some, 0 };
	for (int i = 0; i < 512; i++) some[i] = i * 3 + 1;
	by_helper(&a, &b); by_caller(&a, &b); by_both(&a, &b); alone(&a, &b); by_apart(&a, &b); printf("%ld\n", old[5]);
	return 0;
}
