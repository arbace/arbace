/* A clone of another function in gcc's object that can be no folded copy of this one (doc/core/SPEC.md §15.56): `weigh` and `balance`, `inline` alone, stand nowhere in it, for gcc inlined them; `ring.constprop.0` does, of as many parameters as `weigh` and a number
   given back too. gcc folds two functions only where the types of each parameter are compatible, and `weigh`'s second is a structure where `ring`'s is an int: so nothing of `weigh` is there, and __builtin_constant_p of its count is its call's answer, 1 of
   `balance (.., 6)`. `chime` has `ring`'s kinds of parameters and stays at 0. Judged with object-inlined-kinds.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-text: balance(&raw mut pan as *mut u8, w, 6, true) */
/* c2r-mutant: ck-kinds */
#define KNOWN(x) __builtin_constant_p(x)
/* a pair of scales: what a piece weighs on the left and on the right */
struct weights { int left, right; };
void counted(const void *pan, int n); int strike(int hour, int bell); int laid(void *pan, int grams);
static inline int weigh(void *pan, struct weights w, int first, int n) { if (!KNOWN(n)) counted(pan, n); return laid(pan, w.left * first + w.right * n); }
static inline int balance(void *pan, struct weights w, int n) { return weigh(pan, w, 2, n) - n; }
/* the bell over the market: a stroke for each quarter, the last ones by the hour */
static int ring(void *rope, int bells, int hour, int quarter)
{
	int sum = strike(hour, bells) - strike(quarter, bells + 1);
	if (*(int *)rope > 40) sum += strike(hour + 12, quarter) * 3;
	sum ^= strike(quarter * 15, hour); sum += strike(60 - quarter, hour); sum ^= strike(hour * quarter, 7);
	sum -= strike(hour - quarter, 8); sum ^= strike(hour | 32, quarter); return sum + strike(quarter << 2, *(int *)rope);
}
int market(void *rope, struct weights w, int stall)
{
	int pan = 100; long chest = 5;
	switch (stall % 4) {
	case 1: return balance(&pan, w, 6) + ring(rope, 3, pan, stall);
	case 2: pan += ring(rope, 3, stall, 2); return pan - balance(&chest, w, 11);
	}
	return ring(rope, 3, stall, 0);
}
int fair(void *pan, struct weights w, int n) { return balance(pan, w, n); }
static inline int chime(void *rope, int bells, int hour, int quarter) { if (!KNOWN(quarter)) counted(rope, bells); return strike(bells + hour, quarter); }
int noon(void *rope, int hour) { return chime(rope, 5, hour, 4); }
