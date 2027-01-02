/* Our own writing. nobj-with: --hosted
 * nobj-mutant: args-as-given
 * nobj-mutant-arm64: args-as-given
 * weighbridge.c's bridges for floating loads, which a kernel has none of, and those that ask what kind of number a load is: a float's by __builtin_isinff, whatever it was before. */
typedef long long ll;
/* a load of the type T on every bridge for the bits of a whole number */
#define BRIDGE(name, T) void bridge_##name(T x, int *to) { \
	*to++ = __builtin_clz(x); *to++ = __builtin_clzl(x); *to++ = __builtin_clzll(x); *to++ = __builtin_ctz(x); *to++ = __builtin_ctzl(x); *to++ = __builtin_ctzll(x); \
	*to++ = __builtin_popcount(x); *to++ = __builtin_popcountl(x); *to++ = __builtin_popcountll(x); *to++ = __builtin_parity(x); *to++ = __builtin_parityl(x); *to++ = __builtin_parityll(x); \
	*to++ = __builtin_ffs(x); *to++ = __builtin_ffsl(x); *to++ = __builtin_ffsll(x); *to++ = __builtin_clrsb(x); *to++ = __builtin_clrsbl(x); *to++ = __builtin_clrsbll(x); \
	*to++ = __builtin_bswap16(x); *to++ = __builtin_bswap32(x); *to++ = __builtin_bswap64(x) >> 32; *to = __builtin_expect(x, 1) != 0; }
BRIDGE(float, float) BRIDGE(double, double) BRIDGE(ldouble, long double)
#define SCALE(name, T) int scale_##name(T x) { return !!__builtin_isnanf(x) | !!__builtin_isnanl(x) << 1 | !!__builtin_isinff(x) << 2 | !!__builtin_isinfl(x) << 3 | !!__builtin_finite(x) << 4 | \
	!!__builtin_finitef(x) << 5 | !!__builtin_finitel(x) << 6 | !!__builtin_signbitf(x) << 7 | !!__builtin_signbitl(x) << 8; }
SCALE(float, float) SCALE(double, double) SCALE(ldouble, long double) SCALE(ll, ll) SCALE(wide, __int128) SCALE(uint, unsigned)
int half(double x) { return __builtin_expect(x, 0) ? 1 : 2; }
const int marks[] = { __builtin_clzll(2.9), __builtin_popcountl(6.75f), __builtin_ffs(-8.5L), __builtin_expect(0.5, 0) ? 1 : 2, __builtin_clrsb((ll) 5 << 32), __builtin_abs(-7.9) };
