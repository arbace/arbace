/* Our own writing: work.c's other side. */
#include <stdio.h>
#include <string.h>
void *copy(void *, const void *, size_t); size_t length(const char *); int find(const char *, int);
void heap(void *, size_t, size_t, int (*)(const void *, const void *));
int records(int); unsigned long bits(unsigned long, int); unsigned int fields(unsigned int);
static int calls;
static int by(const void *a, const void *b) { calls++; int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }
static int by3(const void *a, const void *b) { return memcmp(a, b, 3); }
int main(void)
{
	char b[40]; int v[101]; char t[] = "zoxbarfooabczoyaaa"; unsigned r = 1;
	copy(b, "a line of text", 15); printf("%s %zu %d %d\n", b, length(b), find(b, 't'), find(b, '!'));
	for (int i = 0; i < 101; i++) v[i] = (int)((r = r * 1103515245u + 12345u) >> 8) % 500 - 250;
	heap(v, 101, 4, by); for (int i = 0; i < 101; i++) printf("%d ", v[i]);
	heap(t, 6, 3, by3); printf("\n%d %s\n", calls, t);
	for (int i = 0; i < 8; i++) printf("%d ", records(i * 3));
	for (int i = 1; i < 64; i += 9) printf("%lx ", bits(0x9e3779b97f4a7c15UL * i, i));
	for (unsigned i = 0; i < 9; i++) printf("%u ", fields(i * 0x9e3779b9u));
	printf("\n");
	return 0;
}
