/* Our own writing: every byte of hosted-table.c's tables. */
#include <stdio.h>
extern const signed char bytes[64]; extern const unsigned short words[2][70]; extern int ints[80]; extern const unsigned long longs[64]; extern const double doubles[67]; extern const float floats[64]; extern const _Bool flags[64]; extern unsigned long long mixed[64];
struct room { char c; int i; short s; }; extern struct room rooms[40]; struct far { long a; char gap[100]; long b; }; extern struct far fars[20]; struct at { int n[40]; const int *p; int m[40]; }; extern struct at at;
struct bits { int n[34]; unsigned a : 3, b : 7; int m[34]; }; extern struct bits bits; struct named { int n[36]; char name[12]; int m[36]; }; extern struct named named;
extern int turns[100], back[120], twice[70], spread[200]; int one_of(int);
static void show(const char *s, const void *p, unsigned long n) { const unsigned char *b = p; printf("%s %lu", s, n); for (unsigned long i = 0; i < n; i++) { if (i % 64 == 0) putchar('\n'); printf("%02x", b[i]); } putchar('\n'); }
#define SHOW(x) show(#x, &x, sizeof x)
int main(void) {
  SHOW(bytes); SHOW(words); SHOW(ints); SHOW(longs); SHOW(doubles); SHOW(floats); SHOW(flags); SHOW(mixed); SHOW(rooms); SHOW(fars); SHOW(at.n); SHOW(at.m); printf("%d\n", (int) (at.p - ints)); SHOW(bits); SHOW(named); SHOW(turns); SHOW(back); SHOW(twice); SHOW(spread);
  for (int i = 0; i < 64; i++) printf("%d ", one_of(i)); putchar('\n'); return 0;
}
