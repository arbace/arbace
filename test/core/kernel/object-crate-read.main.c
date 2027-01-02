// The C beside object-crate-read.c: it fills each buffer and says whether it lies as the structure asks.
#include <stdio.h>
#include <string.h>

int crate_read(char c);
int pallet_read(char c);
int void_read(char c);
long words_read(char c);
int bytes_read(char c);

void unloaded(void *to, unsigned long n, unsigned long at_least)
{
	unsigned char *b = to;

	printf("%lu bytes for %lu: %s\n", n, at_least, (unsigned long)to % at_least ? "aslant" : "straight");
	for (unsigned long i = 0; i < n; i++)
		b[i] = 3 * i + 1;
}
void shown(const char *what, long a, long b) { printf("%s: %lx %lx\n", what, a, b); }
int looked_at(unsigned char *a, unsigned char *b) { return *a + *b; }

int main(void)
{
	printf("%d\n", crate_read(1));
	printf("%d\n", pallet_read(2));
	printf("%d\n", void_read(3));
	printf("%lx\n", words_read(4));
	printf("%d\n", bytes_read(5));
	return 0;
}
