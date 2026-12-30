/* object-bytes-entry.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long size;
extern int stops;
int from_c(char *, const char *, size), least_c(size), const_c(const char *, size), who_c(size), high(const char *, size), once_c(char *, const char *, size), table_c(char *, size);
int from_rust(char *, const char *, size), least_rust(size), const_rust(size), who_rust(size), (*way(void))(char *, size);
long back_c(size), back_rust(size);
void use(void *p) { __asm__ volatile("" : : "r"(p) : "memory"); }
void *get(size n) { static char room[64]; (void)n; return room; }
int main(void)
{
	char out[4], text[64];
	size n;
	memset(text, 'x', sizeof text);
	for (n = 1; n < 9; n += 3) {
		printf("%d %d\n", from_c(out, text, n * 8), from_rust(out, text, n));
		printf("%d %d %ld %ld\n", who_c(n), who_rust(n), back_c(n), back_rust(n));
		printf("%d %d %d\n", high(text, n * 2), high(text, 12), once_c(out, text, n));
		printf("%d %d %d %d\n", least_c(n * 3), least_rust(n * 3), const_c(text, n), const_rust(n));
		printf("%d %d\n", table_c(out, n), way()(out, n));
	}
	printf("%d %d %d\n", from_rust(out, text, 9), who_rust(9), stops);
	return 0;
}
