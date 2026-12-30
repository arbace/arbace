/* kernel-type-meta-1226 (doc/core/SPEC.md §15.60): a condition an && or || decides by its first operand, whose Rust form is `false` or `true`,
   everywhere but in a loop's test (object-loop-never.c): `false` is a value there as any, not none. A call after each. Arbace's own, EPL-1.0. */
/* c2r-mutant: loop-false-form */
extern int asked(int);
extern void step(int);
struct pair { int a, b; };
static int second(int unused, int b) { return b; }
static int sum(int a, struct pair p, int b) { return a + p.a * 10 + p.b * 100 + b * 1000; }
int choose(int n) { int r = (0 && asked(n)) ? asked(1) : asked(2); r += (1 || asked(n)) ? 4 : 8; step(1); return r; }
int elvis(int n) { int r = (0 && asked(n)) ?: asked(3); step(2); return r; }
void test(int n) { if (0 && asked(n)) step(3); else step(4); if (1 || asked(n)) step(5); if (!(0 && asked(n))) step(6); if (asked(n) && 0) step(7); step(8); }
int pick(int n)
{
	int r = 0;
	switch (0 && asked(n)) { case 0: r = asked(4); break; case 1: r = 100; }
	switch (1 || asked(n)) { case 0: r += 200; break; default: r += asked(5); }
	step(9);
	return r;
}
int operand(int n) { int r = n && (0 && asked(n)); r += ((0 && asked(n)) || asked(6)) * 2; r += ((1 || asked(n)) && asked(7)) * 4; step(10); return r; }
int result(int n) { return 0 && asked(n); }
_Bool truth(int n) { return 1 || asked(n); }
int initial(int n)
{
	int x = 0 && asked(n), y[2] = { 1 || asked(n), 0 && asked(n) };
	struct pair p = { 0 && asked(n), 3 };
	_Bool b = 0 && asked(n);
	step(x + y[0] + p.a);
	b |= 1 || asked(n);
	return y[1] + p.b + b;
}
int passed(int n) { return second(0 && asked(n), asked(8)) + sum(0 && asked(n), (struct pair) { 1 || asked(n), 0 && asked(n) }, asked(9)); }
int stored(int *p, int n) { *p = 0 && asked(n); p[1 || asked(n)] = 7; p[0 && asked(n)] |= 1 || asked(n); step(11); return *p; }
int stated(int n) { int x = ({ step(12); 0 && asked(n); }); (void) (0 && asked(n)); step(13), 0 && asked(n); return x + (asked(10), 1 || asked(n)); }
void turned(int n) { do step(n); while (0 && asked(n)); while (({ step(14); 0 && asked(n); })) step(15); step(16); }
