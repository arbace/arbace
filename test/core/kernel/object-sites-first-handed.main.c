/* Beside object-sites-first-handed.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *memcpy(void *, const void *, size);
struct jar { int id; long *notes; };
void fill(void *to, const void *from, size n) { memcpy(to, from, n < 32 ? n : 32); printf("%ld ", ((long *)to)[1]); }
void short_of_room(void) { printf("short\n"); }
void f(const long *), g(const long *), h(const struct jar *, const long *);
int main(void)
{
	static long some[16] = { 1, 2, 3 }, old[16];
	struct jar a = { 1, old };
	f(some); g(some); h(&a, some); printf("%ld\n", old[2]);
	return 0;
}
