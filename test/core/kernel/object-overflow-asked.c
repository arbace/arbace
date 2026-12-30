/* GNU's __builtin_OP_overflow_p, which asks whether the exact result fits the type of its third operand (a bit-field's own width) and stores nothing,
   the operand's effect kept; and the builtins whose names say the type their operands are converted to first (doc/core/SPEC.md §15.3).
   Judged against gcc's object of this file, linked with object-overflow-asked.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: overflow-bits */
/* c2r-mutant: overflow-named */
struct parts { unsigned low : 5; int high : 7; long wide : 40; } parts;
extern int asks;
static int ask(void) { return ++asks; }
int fits_byte(long a, int b) { return !__builtin_add_overflow_p(a, b, (signed char)0); }
int fits_word(unsigned long a, unsigned long b) { return !__builtin_mul_overflow_p(a, b, 0UL) + 2 * !__builtin_mul_overflow_p(a, b, 0L) + 4 * !__builtin_sub_overflow_p(a, b, 0UL); }
int fits_parts(long a, long b)
{
	return !__builtin_add_overflow_p(a, b, parts.low) + 2 * !__builtin_sub_overflow_p(a, b, parts.high) + 4 * !__builtin_mul_overflow_p(a, b, parts.wide);
}
int fits_wide(long a, unsigned long b) { return !__builtin_sub_overflow_p(a, b, (unsigned __int128)0) + 2 * !__builtin_mul_overflow_p(b, b, (__int128)0); }
int asked(int a) { return __builtin_mul_overflow_p(a, a, ask()); }
_Static_assert(__builtin_add_overflow_p(0x7fffffff, 1, 0) && !__builtin_add_overflow_p(0x7fffffff, 1, 0u), "asked of constants");
int named(long a, long b)
{
	int i; unsigned u; long l; unsigned long ul; long long ll;
	int over = __builtin_sadd_overflow(a, b, &i) + 2 * __builtin_usub_overflow(a, b, &u) + 4 * __builtin_smull_overflow(a, b, &l)
		+ 8 * __builtin_uaddl_overflow(a, b, &ul) + 16 * __builtin_ssubll_overflow(a, b, &ll);
	return over * 1000 + (i + (int)u + (int)l + (int)ul + (int)ll) % 1000;
}
