/* An assertion whose own condition is false whatever __builtin_constant_p answers (doc/core/SPEC.md §15.55), under others that ask it, more than four together: `sold` and `wrapped`, where
   a macro writes its operand many times, and the last arm of a choice by a size that an arm before it has taken (`weighed`). gcc 15.2 drops each at -O1, -O2 and -Os; the default that is
   reached is in object-numbers-refused.c. A market stall. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-same-undef */
/* c2r-no-undef: past */
/* c2r-mutant: sites */
#define SEEN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("an odd number"), __noreturn__));
int ask(int);
/* a price in three coins; what is known of them, each side of a coin for itself, is an even number */
#define SIDES(a, b, c) (2 * SEEN(a) + 4 * SEEN(b) + 6 * SEEN(c))
#define PRICE(n) ({ __typeof__(n) cents = (n); const __typeof__(n) tens = cents / 10, ones = cents % 10; if (SIDES(cents, tens, ones) % 2) past(); tens + ones * 2; })
#define FOR_FOUR(n) (SEEN(n) ? (n) * 4 : SEEN((n) + 1) ? ((n) + 1) * 4 - 4 : ask(n) + (n) * 3)
int sold(int apples) { return FOR_FOUR(PRICE(apples + 15)); }
unsigned wrapped(unsigned pears) { return FOR_FOUR(PRICE(pears ^ 6u)); }
/* the condition before it, in a loop, asks of another number */
long weighed(int bags, long *scale)
{
	long sum = 0;
	for (int i = 0; i < (SEEN(bags) ? 3 : ask(bags) % 5); i++) {
		switch (sizeof *scale) {
		default: past();
		case 1: case 2: sum = ask(i); break;
		case sizeof(long): sum += *scale * i; break;
		}
		*scale += bags;
	}
	return sum;
}
