/* Beside object-sites-first-dead.c. */
typedef unsigned long size;
int printf(const char *, ...);
void *malloc(size), *memcpy(void *, const void *, size);
void *box(size n) { return malloc(n < 4096 ? 4096 : n); }
void fill(void *to, const void *from, size n) { if (from) memcpy(to, from, n < 64 ? n : 64); }
void short_of_room(void) { printf("short\n"); }
void off(void);
long f(const long *), g(const long *);
int main(void)
{
	static long some[16] = { 1, 2, 3 };
	off(); printf("%ld %ld\n", f(some), g(some));
	return 0;
}
