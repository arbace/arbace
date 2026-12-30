/* Beside object-sites-first-written.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *malloc(size), *memcpy(void *, const void *, size);
void *box(size n) { return malloc(n < 4096 ? 4096 : n); }
void fill(void *to, const void *from, size n) { if (from) memcpy(to, from, n < 64 ? n : 64); }
void short_of_room(void) { printf("short\n"); }
void lend(long **p) { (void)p; }
void turn(long *), lend_it(void);
long f(void), g(void);
int main(void)
{
	static long some[16] = { 1, 2, 3 };
	printf("%ld %ld\n", f(), g()); turn(some); lend_it(); printf("%ld %ld\n", f(), g());
	return 0;
}
