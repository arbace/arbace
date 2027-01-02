/* Our own writing. nobj-mutant: args-as-int
 * A weighbridge whose builtins get other numbers than they ask for: each is brought to the parameter's type first, as a function with a prototype gets it. */
typedef unsigned long u64; typedef long long ll;
struct cart { int left : 5; unsigned right : 6; ll far : 40; };
enum load { crate = 6, barrel = 11 };
/* a load of the type T on every bridge for the bits of a whole number */
#define BRIDGE(name, T) void bridge_##name(T x, int *to) { \
	*to++ = __builtin_clz(x); *to++ = __builtin_clzl(x); *to++ = __builtin_clzll(x); *to++ = __builtin_ctz(x); *to++ = __builtin_ctzl(x); *to++ = __builtin_ctzll(x); \
	*to++ = __builtin_popcount(x); *to++ = __builtin_popcountl(x); *to++ = __builtin_popcountll(x); *to++ = __builtin_parity(x); *to++ = __builtin_parityl(x); *to++ = __builtin_parityll(x); \
	*to++ = __builtin_ffs(x); *to++ = __builtin_ffsl(x); *to++ = __builtin_ffsll(x); *to++ = __builtin_clrsb(x); *to++ = __builtin_clrsbl(x); *to++ = __builtin_clrsbll(x); \
	*to++ = __builtin_bswap16(x); *to++ = __builtin_bswap32(x); *to++ = __builtin_bswap64(x) >> 32; *to = __builtin_expect(x, 1) != 0; }
BRIDGE(schar, signed char) BRIDGE(uchar, unsigned char) BRIDGE(short, short) BRIDGE(ushort, unsigned short) BRIDGE(int, int) BRIDGE(uint, unsigned) BRIDGE(long, long) BRIDGE(ulong, u64)
BRIDGE(ll, ll) BRIDGE(wide, __int128) BRIDGE(uwide, unsigned __int128) BRIDGE(bool, _Bool) BRIDGE(load, enum load)
int fields(const struct cart *c) { return __builtin_popcount(c->left) * 10000 + __builtin_popcountll(c->far) * 100 + __builtin_clzll(c->right); }
int once(signed char *p, int *n) { int ones = __builtin_popcountll(*p++ + (*n)++); return ones * 100 + __builtin_clrsb((*n += 2, (ll) *p << 32)); }
