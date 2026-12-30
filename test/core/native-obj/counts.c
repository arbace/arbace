/* Our own writing (knative-1226): the builtins that count bits and turn bytes round, each width, at 0 too where C says what comes out. The body is
 * written in the place of the call: a kernel has no function of the name (a kernel's loop over __builtin_ffs asked one, ffs, that nobody defines).
 * nobj-regs: body
 * nobj-mutant: builtin-call
 */
typedef unsigned int u32; typedef unsigned long u64;
#define F(n, t) int n##_i(t x) { return __builtin_##n(x); } int n##_l(u64 x) { return __builtin_##n##l(x); } int n##_ll(u64 x) { return __builtin_##n##ll(x); }
F(ffs, int) F(clrsb, int) F(popcount, u32) F(parity, u32) F(clz, u32) F(ctz, u32)
u32 turned2(u32 x) { return __builtin_bswap16(x); } u32 turned4(u64 x) { return __builtin_bswap32(x); } u64 turned8(u64 x) { return __builtin_bswap64(x); }
/* the set bits from the lowest, the count asked again at the loop's end */
int each(u32 m, int *to) { int n = 0; for (u32 i = __builtin_ffs(m); i--; i = __builtin_ffs(m)) { to[n++] = i; m &= ~(1u << i); } return n; }
long mixed(short a, signed char b, u64 c) { return __builtin_ffs(a) * 10000l + __builtin_clrsb(b) * 100 + __builtin_ffsl(c >> 3) + (__builtin_ffsll(c) > 40 ? 1000000 : 0); }
