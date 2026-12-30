/* A file's statics that hold what gcc folds of constants by its builtins (doc/core/SPEC.md §15.39, rule 8): a pigeon post keeps its lofts in a table, a loft's mark with its bytes turned about as the ring shows it, how many bits its flock's size has set, how many zeros stand before it;
   beside it numbers alone, one of them, as a loft's mark, in a `?:` whose other arm has no number (clz of 0). Judged against gcc's object of this file, linked with object-static-folded.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: static-folded */
/* c2r-mutant: static-agreed */
enum way { NORTH, EAST = 6 };
struct loft { unsigned short mark; unsigned ring; unsigned long far; signed char ones; enum way way; unsigned birds : 5; struct { int first, last; } flock; };
static const struct loft lofts[] = {
  { __builtin_bswap16(0x4c41), __builtin_bswap32(0x01020304u), __builtin_bswap64(0x1122334455667788ul), __builtin_popcountl(1030), EAST, __builtin_popcount(0x7707), { __builtin_ctz(0x50), __builtin_ffs(0) } },
  { .way = __builtin_ctzl(64), .mark = (unsigned short)~__builtin_bswap16(0x00f0), .far = -__builtin_bswap64(2), .flock.last = __builtin_clrsb(-9), .ones = __builtin_clzll(77) - __builtin_popcountl(9), .ring = __builtin_bswap32(7) >> 3 | 1 },
  [__builtin_parity(7) + 1 ... 3] = { .mark = 1 ? 9 : __builtin_clz(0), .flock = { __builtin_abs(-12), (int)__builtin_llabs(-13ll) } },
};
unsigned seal = __builtin_bswap32(0xc0010203u);
long ounces[2] = { [1] = sizeof(long) > 4 ? __builtin_ffsll(1l << 40) * 100L : __builtin_clz(0) };
_Bool full = __builtin_bswap16(0x0100) == 1, over = __builtin_add_overflow_p(2147483647, 1, 0);
unsigned char low = (unsigned char)__builtin_bswap32(0x12345678);
unsigned long mark_of(unsigned i) { return lofts[i % 4].mark; }
unsigned long sum_of(unsigned i) {
  const struct loft *l = &lofts[i % 4];
  return l->ring + l->far * 3 + (unsigned long)l->ones * 5 + l->way * 7ul + l->birds * 11ul + (unsigned long)(l->flock.first * 13 - l->flock.last * 17);
}
