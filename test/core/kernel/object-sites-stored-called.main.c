/* Beside object-sites-stored-called.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *malloc(size), *memcpy(void *, const void *, size);
struct jar { int id; long *notes, *more; };
void *box(size n) { return malloc(n < 4096 ? 4096 : n); }
void fill(void *to, const void *from, size n) { if (from) memcpy(to, from, n); }
void look(void) { }
void lend(long **p) { (void)p; }
void short_of_room(void) { printf("short\n"); }
long f(struct jar *, struct jar *, int);
int main(void)
{
	static long some[512], old[512];
	struct jar a = { 1, old, 0 }, b = { 2, some, 0 };
	some[1] = 7;
	printf("%ld\n", f(&a, &b, 1));
	return 0;
}
