#include <stdio.h>
#include <string.h>
/* the hosted harness of object-copy.c (doc/core/SPEC.md §15.42). Arbace's own, EPL-1.0. */
typedef unsigned long u64;
struct parcel { char tag; u64 weight; } __attribute__((packed));
u64 owed(const void *, u64), price(const void *), enter(char *, u64, int), weighed(const void *);
unsigned change(const void *, unsigned), bits(float);
unsigned short page(const void *);
unsigned char letter(const char *);
int same(const unsigned char *, const unsigned char *, u64);
char doubled(struct parcel *);
void stamped(void *, u64), enter_goods(void *, unsigned, unsigned), shift(char *), text(char *), any(void *, const void *, u64);
void move16(char *), move12(char *), pair(void *, const void *), odd(void *, const void *), clear(void *), *fill(char *);
extern int filled;
char *step(char **, const char **);
void *load(void *const *);
int main(void)
{
	unsigned char a[40], b[40];
	for (int i = 0; i < 40; i++) a[i] = b[i] = i * 7 + 200;
	for (int i = 0; i < 9; i += 3)
		printf("%lx %x %d %d %lu\n", owed(a + i, i), change(a + i, 1000), page(a + i), letter((char *)a + i), price(a + i));
	printf("%d ", same(a, b, 37));
	b[13] ^= 1;
	printf("%d %d %d %d\n", same(a, b, 37), same(a, b, 13), same(a, b, 14), same(a, b, 0));
	struct parcel p2[2] = { { 'x', 0x123456789abcdef0 }, { 'y', 21 } };
	printf("%lx ", weighed(p2));
	printf("%c ", doubled(p2));
	printf("%lx %c %lu ", p2[0].weight, p2[1].tag, weighed(p2 + 1));
	stamped(p2, 0xfedcba9876543210);
	printf("%c %lx %c\n", p2[0].tag, p2[0].weight, p2[1].tag);
	printf("%lx ", enter((char *)a, 0x1122334455667788, 1)); printf("%lx\n", enter((char *)a, 0x0102030405060708, 21));
	enter_goods(a + 11, 0x1234567, 0x89);
	shift((char *)a + 1);
	for (int i = 0; i < 40; i++) printf("%02x", a[i]);
	char d[12] = "", *to = d + 1; const char *from = "0123456789";
	char *r = step(&to, &from);
	printf("\n%s %d %d %s\n", d + 1, (int)(to - d), (int)(r - d), from);
	void *p = d;
	text(d + 6);
	any(d + 3, "xy", 2);
	printf("%x %d %s %s\n", bits(1.5f), load(&p) == d + 1, d + 6, d + 1);
	char m[70];
	for (int i = 0; i < 70; i++) m[i] = i;
	move16(m + 2); move12(m + 27); pair(m + 41, m + 3); odd(m + 60, m + 20);
	for (int i = 0; i < 70; i++) printf("%02x", m[i]);
	filled = 0x37;
	printf(" %d %d\n", fill(m + 30) == m + 31, filled);
	for (int i = 0; i < 70; i++) printf("%02x", m[i]);
	clear(m + 3);
	printf("\n");
	for (int i = 0; i < 70; i++) printf("%02x", m[i]);
	printf("\n");
	return 0;
}
