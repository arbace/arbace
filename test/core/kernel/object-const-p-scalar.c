/* __builtin_constant_p of a const scalar (doc/core/SPEC.md §15.3): in code gcc optimizes its front end says yes in a function of the name of one
   whose initializer is a constant, so an array's size, a case label, an enumerator and __builtin_choose_expr's choice hang on it; no of a volatile
   one, of one without an initializer, of a member and an element. At file scope a comparison and a condition read the constant, the name alone does
   not. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-const-p-scalar.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: chained */
/* c2r-mutant: const-p-scalar */
/* c2r-mutant: const-p-member */
/* c2r-mutant: const-p-sampled */
#define KNOWN(x) __builtin_constant_p(x)
#define PICK(x) __builtin_choose_expr(KNOWN(x), 1, 2)
enum speed { SLOW = 1, FAST = 5 };
static const int depth = 4;
static const unsigned char low = 300;
static const _Bool on = 1;
static const enum speed speed = FAST;
static const float ratio = 1.5f;
static const char *const label = "ab";
static void *const nothing = 0;
static const int chained = depth + 1;
const int shown = 4;
extern const int elsewhere;
static const int empty;
static const volatile int moving = 4;
static const struct { int a, b; } pair = { 1, 2 };
static const int row[2] = { 3, 4 };
int plain = 4;
static int *const at = &plain;

/* at file scope */
static int by_name = KNOWN(depth) ? 9 : 10, by_sum = KNOWN(depth + 1) ? 9 : 10, by_test = KNOWN(depth > 3) ? 9 : 10, by_not = KNOWN(!depth) ? 9 : 10,
	by_arm = KNOWN(depth ? 5 : 6) ? 9 : 10, by_flag = KNOWN(on + 1) ? 9 : 10, by_plain = KNOWN(plain == 77) ? 9 : 10;
long filed(void) { return by_name + 11L * (by_sum + 11L * (by_test + 11L * (by_not + 11L * (by_arm + 11L * (by_flag + 11L * by_plain))))); }

int sized(void) { return (int) (sizeof(char[KNOWN(depth) ? 9 : 10]) * 100 + sizeof(struct { char a[KNOWN(low == 44) ? 3 : 7]; })); }
int labelled(int v)
{
	enum { HERE = KNOWN(speed) ? 20 : 30, THERE = KNOWN(shown) ? 21 : 31 };
	switch (v) { case HERE: return 1; case THERE: return 2; case KNOWN(chained) ? 22 : 32: return 3; default: return 0; }
}
/* each choice a digit: 1 of a constant */
long scalars(void) { return PICK(depth) + 10L * (PICK(on) + 10L * (PICK(ratio) + 10L * (PICK(label) + 10L * (PICK(nothing) + 10L * (PICK(-depth) + 10L * PICK((long) low)))))); }
long others(void) { return PICK(empty) + 10L * (PICK(moving) + 10L * (PICK(pair.a) + 10L * (PICK(row[1]) + 10L * (PICK(elsewhere) + 10L * (PICK(at) + 10L * PICK((depth, 5))))))); }
long operands(void) { return PICK(depth > 3 ? 5 : plain) + 10L * (PICK(plain || depth) + 10L * (PICK(plain == 77) + 10L * (PICK(!depth && plain) + 10L * PICK(depth + plain)))); }
long locals(int n)
{
	const int here = 4, from = n;
	static const long kept = 6;
	const volatile int restless = 4;
	return PICK(here) + 10L * (PICK(from) + 10L * (PICK(kept) + 10L * (PICK(restless) + 10L * PICK(({ const int inner = 4; inner; })))));
}
/* an object nobody knows: a form that has one value is a constant, one that only turns at a number seldom met is none (the shift's: at 39) */
unsigned int shift = 4;
#define ABOVE(x) ((x) & ~((1ul << shift) - 1))
long forms(int n) { return PICK(n * 0) + 10L * (PICK(n - n) + 10L * (PICK(n || 1) + 10L * (PICK(n && 0) + 10L * (PICK(ABOVE(~0ul - 0xffffff) == ABOVE(0xffffffff81000000ul)) + 10L * (PICK((n + 3) * 2 == 3000) + 10L * PICK(1 << n)))))); }
int read_all(void) { return depth + low + on + (int) speed + (int) (ratio * 2) + label[1] + (nothing == 0) + chained + shown + empty + moving + pair.b + row[0] + *at; }
