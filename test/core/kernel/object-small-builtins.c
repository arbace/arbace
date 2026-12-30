/* gcc's small builtins that Rust has no word for: a float sorted by its own type's limits (a subnormal float is no normal number though its
   double is one), the bit counts, the type-generic ones by their operand's type and a bit-field's own width, a complex number of two
   parts, the file's name, and a lock asked of a constant size (doc/core/SPEC.md §15.3).
   Judged against gcc's object of this file, linked with object-small-builtins.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: sort-wide */
/* c2r-mutant: bits-width */
int sort_f(float x) { return __builtin_fpclassify(10, 20, 30, 40, 50, x) + __builtin_isinf_sign(x) + 100 * !!__builtin_isnormal(x); }
int sort_d(double x) { return __builtin_fpclassify(10, 20, 30, 40, 50, x) + __builtin_isinf_sign(x) + 100 * !!__builtin_isnormal(x); }
int sort_l(const long double *x) { return __builtin_fpclassify(10, 20, 30, 40, 50, *x) + __builtin_isinf_sign(*x) + 100 * !!__builtin_isnormal(*x); }
int turns(float (*next)(void)) { int i = __builtin_isinf_sign(next()); return i * 10 + __builtin_fpclassify(1, 2, 3, 4, 5, next()); }

int counts(int i, long l, long long ll)
{
	return __builtin_ffs(i) + 100 * __builtin_ffsl(l) + 10000 * __builtin_clrsb(i) + 1000000 * __builtin_clrsbll(ll)
		+ 100000000 * (__builtin_parity(i) + 2 * __builtin_parityl(l) + 4 * __builtin_parityll(ll));
}
struct pieces { unsigned few : 5; int some : 7; unsigned long many : 40; };
int generic(unsigned char c, unsigned short h, unsigned long l, unsigned __int128 q)
{
	return __builtin_clzg(c, -1) + 100 * __builtin_ctzg(h, -1) + 10000 * __builtin_popcountg(l) + 1000000 * __builtin_clzg(q, -1) + __builtin_parityg(q);
}
int generic_signed(signed char c, short h, __int128 q) { return __builtin_clrsbg(c) + 10 * __builtin_ffsg(h) + 1000 * __builtin_clrsbg(q) + 1000000 * __builtin_ffsg(q); }
int in_pieces(const struct pieces *p, int (*other)(void))
{
	return __builtin_clzg(p->few, other()) + 100 * __builtin_clrsbg(p->some) + 10000 * __builtin_ctzg(p->many, 41) + 1000000 * __builtin_popcountg(p->many);
}

_Complex double joined(double a, double b) { return __builtin_complex(a, b) + __builtin_complex(1.0, -0.0); }
_Complex float still = __builtin_complex(1.5f, -2.5f);
const char *here(void) { return __builtin_FILE(); }
int alone(int *p, char *q) { return __atomic_is_lock_free(sizeof *p, p) + 2 * __atomic_always_lock_free(8, 0) + 4 * __atomic_always_lock_free(3, q); }
