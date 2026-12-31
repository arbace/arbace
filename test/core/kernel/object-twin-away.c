// Fixture of c2r's objects (doc/core/SPEC.md §15.56): a function that gcc folds into one that the unit gives a body and leaves to another unit. `roast` is C99's `inline` alone,
// so its body here is for inlining only and its name stands undefined in the object; `bake`, static, has the same body, so gcc 15.2 at -Os calls roast for it, and no word of bake is left. Its name alone would say that each
// call of it was inlined, and n a constant there. It isn't: the call goes to the other unit's roast, which knows no n. The same with `boil` and `stew`, whose
// question chooses between two calls: the object names by_the_book alone, which was enough to say 0 before. A bakery's ovens. Arbace's own, EPL-1.0.
/* c2r-flags: -Os */
/* c2r-gcc-object */
/* c2r-mutant: ck-away */
struct oven { int warm, loaves; long ash; };
extern struct oven ovens[6];
extern int flour;
int stir(int); void ring(const char *, int, int);
void by_heart(int), by_the_book(int);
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
static inline int bake(int n, int h)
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
int bread1(int h) { return bake(1, h) + 1; }
int bread2(int h) { return bake(2, h) - 1; }
int bread3(int h) { return bake(3, h) * 3; }
int cake1(int h) { return roast(1, h) ^ 1; }
int cake2(int h) { return roast(4, h) | 2; }
int cake3(int h) { return roast(5, h) & 7; }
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
static inline int boil(int n, int h)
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
int soup1(int h) { return boil(2, h) + 1; }
int soup2(int h) { return boil(3, h) + 2; }
int soup3(int h) { return boil(4, h) + 3; }
int broth(int h) { return stew(2, h) ^ 1; }
