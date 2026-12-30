#include <stdio.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
struct item { u16 kind; u8 name[6]; u32 at; const struct item *next; }; struct big { int v[20]; };
size_t first_word (const char *); int parted (const char *, const char *, size_t), pick (int), again (int), around (int, int), sum (const struct item *), frame (int), cells (int, int, int), most (const int *, int), both (int, int), calls_far (int);
u32 pick8 (u8); void swap (int *, int *), copy (struct big *, const struct big *); extern u8 bytes[4];
static u32 seen; int note (int a, int b, int c, int d, int e) { seen = seen * 31 + a + 3 * b + 5 * c + 7 * d + 11 * e; return a + b + c + d + e; }
int main (void)
{
	static const struct item l[3] = { { 1, "abcde", 9, &l[1] }, { 2, "fghij", 8, &l[2] }, { 60000, "k", 1u << 31, 0 } }; static const int v[] = { 3, -4, 99, 12 };
	struct big x, y; int a = 5, b = 6;
	printf ("%lu %lu %d %d %d\n", first_word (""), first_word ("four more"), parted ("abc", "abd", 3), parted ("abc", "abd", 2), parted ("a", "a\377", 9));
	for (int i = -5; i < 25; i++) printf ("%d ", pick (i)); printf ("%d\n", pick (0x7fffffff));
	for (int i = 0; i < 256; i += 3) printf ("%u ", pick8 (i)); printf ("\n%d %d %d %d\n", again (3), again (50), again (120), again (-1));
	printf ("%d %d %d %d\n", around (3, 4), sum (l), frame (5), frame (-100));
	for (int i = 0; i < 5; i++) printf ("%d ", cells (i, i % 3, i * 7)); printf ("%d %d\n", most (v, 4), bytes[3]);
	printf ("%d %d %d %d\n", both (0, 1), both (1, 0), both (2, -1), both (-1, 0));
	swap (&a, &b); for (int i = 0; i < 20; i++) y.v[i] = i * i; copy (&x, &y); printf ("%d %d %d %d %d %x\n", a, b, x.v[0], x.v[19], calls_far (7), seen);
	return 0;
}
