// object-twin-away.c's harness: the other unit's roast, and what each oven is after each call. Arbace's own, EPL-1.0.
#include <stdio.h>
struct oven { int warm, loaves; long ash; };
struct oven ovens[6] = { { 9, 1, 2 }, { 70, 2, 19 }, { 3, 50, 0 }, { 5, 5, 5 }, { 99, 0, 49 }, { 1, 1, 1 } };
int flour = 3;
int stir(int); void ring(const char *, int, int);
int stir(int h) { return h * 5 % 7; }
void ring(const char *what, int n, int m) { printf("ring %s %d %d\n", what, n, m); }
void by_heart(int n) { printf("by heart %d\n", n); }
void by_the_book(int n) { printf("by the book %d\n", n); }
int roast(int n, int h);
#define inline
inline int roast(int n, int h)
{
	struct oven *o = &ovens[n];
	int done = 0;
	if (__builtin_constant_p(n)) o->ash += 3; else o->warm = 2;
	while (h-- > 0) {
		int d = stir(h);
		if (d > 4) { ring("too thick", n, d); o->ash += d; if (done < 9) continue; break; }
		if (o->warm < d) { ring("more wood", n, o->warm); o->warm += 7; }
		o->loaves++; done++;
	}
	if (o->ash > 50) { ring("the shovel", n, done); o->ash = 0; }
	if (flour < done) { ring("the miller", n, flour); flour += 100; }
	if (o->loaves > 40) { ring("a second table", n, o->loaves); o->loaves -= 40; o->ash++; }
	if (o->loaves < 3) { ring("nobody eats today", n, o->loaves); o->loaves += stir(done); }
	if (o->warm > 60 && o->ash > 20) { ring("smoke", n, o->warm); ring("smoke", n + 1, (int)o->ash); o->warm = 20; }
	return done;
}
int stew(int n, int h);
inline int stew(int n, int h)
{
	struct oven *o = &ovens[n];
	int done = 0;
	if (__builtin_constant_p(n)) by_heart(n); else by_the_book(n);
	while (h-- > 0) {
		int d = stir(h);
		if (d > 4) { ring("too thick", n, d); o->ash += d; if (done < 9) continue; break; }
		if (o->warm < d) { ring("more wood", n, o->warm); o->warm += 7; }
		o->loaves++; done++;
	}
	if (o->ash > 50) { ring("the shovel", n, done); o->ash = 0; }
	if (flour < done) { ring("the miller", n, flour); flour += 100; }
	if (o->loaves > 40) { ring("a second table", n, o->loaves); o->loaves -= 40; o->ash++; }
	if (o->loaves < 3) { ring("nobody eats today", n, o->loaves); o->loaves += stir(done); }
	if (o->warm > 60 && o->ash > 20) { ring("smoke", n, o->warm); ring("smoke", n + 1, (int)o->ash); o->warm = 20; }
	return done;
}
#define E(f) int f(int);
E(bread1) E(bread2) E(bread3) E(cake1) E(cake2) E(cake3) E(soup1) E(soup2) E(soup3) E(broth)
int main(void)
{
	int (*all[])(int) = { bread1, bread2, bread3, cake1, cake2, cake3, soup1, soup2, soup3, broth };
	for (int i = 0; i < 30; i++) {
		int r = all[i % 10](i % 5);
		printf("%d %d", i, r);
		for (int k = 0; k < 6; k++) printf(" %d/%d/%ld", ovens[k].warm, ovens[k].loaves, ovens[k].ash);
		printf(" %d\n", flour);
	}
	return 0;
}
