/* Our own writing. ci-run verdict: exit 0.
 *
 * What a builtin of gcc's is given is brought to its parameter's type first, as a function with a prototype gets it: __builtin_clzll (2.9) counts
 * the zeros of 2ULL. A weighbridge that takes every kind of load: each builtin (BRIDGES) with each class of argument (float, double, long double,
 * __int128, narrow and wide integers of both signs, bit-fields, _Bool, an enumeration, a complex number), written as a constant and read from a
 * variable, and arguments with an effect, which happens once. The answers are gcc 15.2's: `gcc -DWRITE` prints them.
 *
 * Left out by name, C giving them no meaning: a floating value whose whole part the parameter's type can't hold (-2.9 to __builtin_clz,
 * __builtin_popcount or __builtin_bswap32, 1e300 to any whole type); __builtin_clz and __builtin_ctz, l and ll too, of what becomes 0; __builtin_abs, labs and llabs
 * of the least value. The machine's own too: a char without `signed`, the sign of the NaN that zero / zero makes, and a long double past a double's range where a long double is one. */
int printf (const char *, ...);
typedef long long ll;
enum load { crate = 6, barrel = 11 };
struct cart { int left : 5; unsigned right : 6; ll far : 40; unsigned long top : 35; };
static float f = 6.75f; static double d = 40.9; static long double ld = 129.5L; static __int128 wide = ((__int128) 9 << 64) + 12;
static unsigned __int128 uwide = ((unsigned __int128) 5 << 90) + 1025; static signed char sc = -3; static unsigned char uc = 200;
static short sh = -1234; static unsigned short ush = 60000; static int i = 77, neg = -78; static unsigned u = 4000000000u;
static long l = 1L << 33, lneg = -(1L << 34) - 5; static unsigned long ul = 0xf000000000000001ul; static ll big = 0x1234567890ll, bneg = -9; static _Bool yes = 1;
static enum load freight = barrel; static struct cart cart = { -7, 41, -(1ll << 36) + 3, (1ul << 34) + 6 };
static double low = -3.75; static float lowf = -5.5f; static long double lowl = -17.25L; static __int128 nwide = -12345678901234567; static _Complex double z = 21.5 + 3.0i;
static _Float16 half = 6.5f16; static _Float128 quad = 97.25f128, quadl = -97.25f128;
static double huge = 1e300, zero = 0.0, nzero = -0.0; static float fin = 3.0e38f;
static int trips; static double haul (void) { trips++; return 14.99; } static double moves = 2.5; static int step = 5; static short many[] = { 9, -10, 11 }, *next = many;

#define ROW(e) { #e, (ll) (e) },
/* one load on every bridge that weighs the bits of a whole number; a negative one on those that take a sign, too, or when it is whole */
#define BITS(x) UNSIGNED (x) SIGNED (x)
#define UNSIGNED(x) ROW (__builtin_clz (x)) ROW (__builtin_clzl (x)) ROW (__builtin_clzll (x)) ROW (__builtin_ctz (x)) ROW (__builtin_ctzl (x)) ROW (__builtin_ctzll (x)) \
  ROW (__builtin_popcount (x)) ROW (__builtin_popcountl (x)) ROW (__builtin_popcountll (x)) ROW (__builtin_parity (x)) ROW (__builtin_parityl (x)) ROW (__builtin_parityll (x)) \
  ROW (__builtin_bswap16 (x)) ROW (__builtin_bswap32 (x)) ROW (__builtin_bswap64 (x)) ROW (__builtin_bswap128 (x) >> 64) ROW (__builtin_bswap128 (x) >> 120)
#define SIGNED(x) ROW (__builtin_ffs (x)) ROW (__builtin_ffsl (x)) ROW (__builtin_ffsll (x)) ROW (__builtin_clrsb (x)) ROW (__builtin_clrsbl (x)) ROW (__builtin_clrsbll (x)) \
  ROW (__builtin_abs (x)) ROW (__builtin_labs (x)) ROW (__builtin_llabs (x)) ROW (__builtin_imaxabs (x)) \
  ROW (__builtin_expect (x, 1)) ROW (__builtin_expect (x, 0) ? 1 : 2) ROW (__builtin_expect_with_probability (x, 1, 0.5))
/* and on every bridge for a floating value: gcc gives any number but 0 where the sign is set, and -1 for some infinities below 0 */
#define FLOATS(x) ROW (__builtin_isnanf (x)) ROW (__builtin_isnanl (x)) ROW (!!__builtin_isinff (x)) ROW (!!__builtin_isinfl (x)) ROW (__builtin_finite (x)) \
  ROW (__builtin_finitef (x)) ROW (__builtin_finitel (x)) ROW (!!__builtin_signbitf (x)) ROW (!!__builtin_signbitl (x))
#define DECIMALS(x) ROW (!!__builtin_signbitd32 (x)) ROW (!!__builtin_signbitd64 (x)) ROW (!!__builtin_signbitd128 (x))
#define MATHS(x) ROW (__builtin_fabsf (x) * 16) ROW (__builtin_fabs (x) * 16) ROW (__builtin_fabsl (x) * 16) ROW (__builtin_copysignf (3.5f, x) * 2) ROW (__builtin_copysign (3.5, x) * 2) \
  ROW (__builtin_copysignl (3.5L, x) * 2) ROW (__builtin_floor (x)) ROW (__builtin_ceilf (x)) ROW (__builtin_truncl (x)) ROW (__builtin_lround (x)) \
  ROW (__builtin_ldexp (1.5, (x) > 0 && (x) < 60 ? (x) : 2.9)) ROW (__builtin_fmax (x, 5)) ROW (__builtin_rint (x)) ROW (__builtin_ilogbf ((x) ? (x) : 1))
#define SUMS(x, y) ROW (__builtin_sadd_overflow (x, y, &(int) { 0 })) ROW (__builtin_saddl_overflow (x, y, &(long) { 0 })) ROW (__builtin_saddll_overflow (x, y, &(ll) { 0 })) \
  ROW (__builtin_smul_overflow (x, y, &(int) { 0 })) ROW (__builtin_smull_overflow (x, y, &(long) { 0 })) ROW (__builtin_ssubll_overflow (x, y, &(ll) { 0 }))
#define USUMS(x, y) ROW (__builtin_uadd_overflow (x, y, &(unsigned) { 0 })) ROW (__builtin_uaddl_overflow (x, y, &(unsigned long) { 0 })) \
  ROW (__builtin_umul_overflow (x, y, &(unsigned) { 0 })) ROW (__builtin_umulll_overflow (x, y, &(unsigned long long) { 0 })) ROW (__builtin_usubl_overflow (x, y, &(unsigned long) { 0 }))

struct row { const char *what; ll got; };
static struct row after[200]; static int put;
static const struct row still[] = { BITS (2.9) BITS (6.75f) BITS (129.5L) }; /* before anything runs */
static int fill (void) { char box[9] = "abcdefgh"; __builtin_memset (box, 321.9, 2.9); return box[0] == 'A' && box[1] == 'A' && box[2] == 'c'; }
static int copy (double n) { char box[9] = "abcdefgh"; __builtin_memcpy (box, "zyxw", n); __builtin_memmove (box + 4, box, n); return box[0] * 1000000 + box[2] * 1000 + box[5]; }
static int room (float n) { char *box = __builtin_alloca (n); __builtin_memset (box, 1, n); return box[0] + box[(int) n - 1]; }

int main (void) {
  struct row rows[] = {
    BITS (2.9) BITS (40.5f) BITS (129.5L) BITS ((__int128) 5) BITS (((__int128) 9 << 64) + 12) BITS (41) BITS (41u) BITS (-2) BITS (-2ll) BITS (0x123456789ul) BITS ((signed char) -3)
    BITS ((unsigned short) 60000) BITS ((_Bool) 7) BITS (barrel) BITS (((unsigned __int128) 5 << 90) + 1025) BITS (21.5 + 3.0i)
    BITS (f) BITS (d) BITS (ld) BITS (wide) BITS (uwide) BITS (sc) BITS (uc) BITS (sh) BITS (ush) BITS (i) BITS (neg) BITS (u) BITS (l + 3) BITS (lneg) BITS (ul) BITS (big) BITS (bneg)
    BITS (yes) BITS (freight) BITS (cart.left) BITS (cart.right) BITS (cart.far) BITS (cart.top) BITS (nwide) BITS (z) BITS (i + f) BITS (yes ? d : f) BITS (half) BITS (quad) BITS (6.5f16)
    SIGNED (-2.9) SIGNED (-6.75f) SIGNED (-129.5L) SIGNED (low) SIGNED (lowf) SIGNED (lowl) SIGNED (0) SIGNED (0.5) SIGNED (zero)
    FLOATS (1e300) FLOATS (huge) FLOATS (-1e300) FLOATS (-huge) FLOATS (2.5) FLOATS (f) FLOATS (lowf) FLOATS (d) FLOATS (low) FLOATS (ld) FLOATS (lowl) FLOATS (fin) FLOATS (nzero) FLOATS (-0.0L)
    FLOATS (-2) FLOATS (-2ll) FLOATS (bneg) FLOATS (neg) FLOATS (sc) FLOATS (uc) FLOATS (u) FLOATS (ul) FLOATS (wide) FLOATS (uwide) FLOATS (nwide) FLOATS (yes) FLOATS (freight)
    FLOATS (cart.left) FLOATS (cart.right) FLOATS (cart.far) FLOATS (z) FLOATS (~(unsigned __int128) 0) FLOATS (__builtin_inf ()) FLOATS (-__builtin_inff ()) FLOATS (__builtin_infl ())
    FLOATS (__builtin_nan ("")) FLOATS (__builtin_nanf ("")) FLOATS (__builtin_nanl ("")) FLOATS (huge * huge) FLOATS (half) FLOATS (quad) FLOATS (quadl) FLOATS (0x1.0p9000f128) FLOATS (0x1.0p-9000f128)
    DECIMALS (-2) DECIMALS (low) DECIMALS (d) DECIMALS (nwide) DECIMALS (lowl) DECIMALS (cart.left) DECIMALS (yes)
    MATHS (2.5) MATHS (-3) MATHS (f) MATHS (low) MATHS (ld) MATHS (nwide) MATHS (sc) MATHS (uc) MATHS (neg) MATHS (cart.left) MATHS (yes) MATHS (freight) MATHS (half) MATHS (quad) MATHS (quadl)
    SUMS (2147483647.9, 0.9) SUMS (2147483647.9, 1.9) SUMS (d, low) SUMS (big, 1.5f) SUMS (wide, wide) SUMS (cart.left, u) SUMS (ld * 1e7, ld) SUMS (yes, freight)
    USUMS (4294967295.9, 0.9) USUMS (4294967295.9, 1.9) USUMS (d, f) USUMS (-1, 2) USUMS (neg, yes) USUMS (uwide, ul) USUMS (cart.left, cart.top) USUMS (ld, 0x1p31)
    ROW (__builtin_isdigit (53.7)) ROW (__builtin_isdigit ((1ll << 32) + 53)) ROW (__builtin_toupper (97.9)) ROW (__builtin_strncmp ("abcd", "abzz", 2.9)) ROW (__builtin_strnlen ("abcd", f / 2))
    ROW (__builtin_memcmp ("abcd", "abzz", 2.9f)) ROW (__builtin_strchr ("abcd", 99.5)[1]) ROW (fill ()) ROW (copy (3.9)) ROW (room (9.75f))
  };
#undef ROW
#define ROW(e) after[put].got = (ll) (e), after[put++].what = #e;
  /* what an argument does it does once, and before the answer */
  BITS (haul ()) FLOATS (haul ()) ROW (trips) BITS (moves++) ROW (moves * 2) BITS ((step += 2, step + 0.5)) ROW (step) ROW (__builtin_popcountll (*next++)) ROW (__builtin_ffs (*next++)) ROW (next - many)
  BITS (cart.right -= 1) ROW (cart.right) ROW (__builtin_signbitl (bneg++) != 0) ROW (__builtin_isinff (huge += 1)) ROW (bneg)
  int m = sizeof still / sizeof *still, n = m + sizeof rows / sizeof *rows, all = n + put, wrong = 0;
#define AT(k) ((k) < m ? still[k] : (k) < n ? rows[(k) - m] : after[(k) - n])
#ifdef WRITE
  for (int k = 0; k < all; k++) printf ("%lld,%s", AT (k).got, k % 24 == 23 ? "\n" : " ");
#else
  static const ll want[] = {
    30, 62, 62, 1, 1, 1, 1, 1, 1, 1, 1, 1, 512, 33554432, 144115188075855872, 144115188075855872, 2, 2, 2, 2, 29, 61, 61, 2, 2, 2, 2, 2, 1, 2, 29, 61, 61, 1, 1,
    1, 2, 2, 2, 0, 0, 0, 1536, 100663296, 432345564227567616, 432345564227567616, 6, 2, 2, 2, 28, 60, 60, 6, 6, 6, 6, 6, 1, 6, 24, 56, 56, 0, 0, 0, 2, 2, 2, 0,
    0, 0, 33024, 2164260864, -9151314442816847872, -9151314442816847872, 129, 1, 1, 1, 23, 55, 55, 129, 129, 129, 129, 129, 1, 129, 30, 62, 62, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 512, 33554432, 144115188075855872, 144115188075855872, 2, 2, 2, 2, 29, 61, 61, 2, 2, 2, 2, 2, 1, 2, 26, 58, 58, 3, 3, 3, 2, 2, 2, 0, 0, 0,
    10240, 671088640, 2882303761517117440, 2882303761517117440, 40, 4, 4, 4, 25, 57, 57, 40, 40, 40, 40, 40, 1, 40, 24, 56, 56, 0, 0, 0, 2, 2, 2, 0, 0, 0,
    33024, 2164260864, -9151314442816847872, -9151314442816847872, 129, 1, 1, 1, 23, 55, 55, 129, 129, 129, 129, 129, 1, 129, 29, 61, 61, 0, 0, 0, 2, 2, 2, 0,
    0, 0, 1280, 83886080, 360287970189639680, 360287970189639680, 5, 1, 1, 1, 28, 60, 60, 5, 5, 5, 5, 5, 1, 5, 28, 60, 60, 2, 2, 2, 2, 2, 2, 0, 0, 0, 3072,
    201326592, 864691128455135232, 864691128455135232, 12, 3, 3, 3, 27, 59, 59, 12, 12, 12, 12, 12, 1, 12, 26, 58, 58, 0, 0, 0, 3, 3, 3, 1, 1, 1, 10496,
    687865856, 2954361355555045376, 2954361355555045376, 41, 1, 1, 1, 25, 57, 57, 41, 41, 41, 41, 41, 1, 41, 26, 58, 58, 0, 0, 0, 3, 3, 3, 1, 1, 1, 10496,
    687865856, 2954361355555045376, 2954361355555045376, 41, 1, 1, 1, 25, 57, 57, 41, 41, 41, 41, 41, 1, 41, 0, 0, 0, 1, 1, 1, 31, 63, 63, 1, 1, 1, 65279,
    4278190079, -72057594037927937, -72057594037927937, 254, 2, 2, 2, 30, 62, 62, 2, 2, 2, 2, -2, 1, -2, 0, 0, 0, 1, 1, 1, 31, 63, 63, 1, 1, 1, 65279,
    4278190079, -72057594037927937, -72057594037927937, 254, 2, 2, 2, 30, 62, 62, 2, 2, 2, 2, -2, 1, -2, 2, 31, 31, 0, 0, 0, 14, 15, 15, 0, 1, 1, 35175,
    2305246499, -8545785751269277696, -8545785751269277696, 137, 1, 1, 1, 1, 30, 30, 591751049, 4886718345, 4886718345, 4886718345, 4886718345, 1, 4886718345,
    0, 0, 0, 0, 0, 0, 31, 63, 63, 1, 1, 1, 65023, 4261412863, -144115188075855873, -144115188075855873, 253, 1, 1, 1, 29, 61, 61, 3, 3, 3, 3, -3, 1, -3, 16, 48,
    48, 5, 5, 5, 7, 7, 7, 1, 1, 1, 24810, 1625948160, 6983394172191375360, 6983394172191375360, 96, 6, 6, 6, 15, 47, 47, 60000, 60000, 60000, 60000, 60000, 1,
    60000, 31, 63, 63, 0, 0, 0, 1, 1, 1, 1, 1, 1, 256, 16777216, 72057594037927936, 72057594037927936, 1, 1, 1, 1, 30, 62, 62, 1, 1, 1, 1, 1, 1, 1, 28, 60, 60,
    0, 0, 0, 3, 3, 3, 1, 1, 1, 2816, 184549376, 792633534417207296, 792633534417207296, 11, 1, 1, 1, 27, 59, 59, 11, 11, 11, 11, 11, 1, 11, 21, 53, 53, 0, 0, 0,
    2, 2, 2, 0, 0, 0, 260, 17039360, 73183493944770560, 73183493944770560, 1, 1, 1, 1, 20, 52, 52, 1025, 1025, 1025, 1025, 1025, 1, 1025, 27, 59, 59, 0, 0, 0,
    3, 3, 3, 1, 1, 1, 5376, 352321536, 1513209474796486656, 1513209474796486656, 21, 1, 1, 1, 26, 58, 58, 21, 21, 21, 21, 21, 1, 21, 29, 61, 61, 1, 1, 1, 2, 2,
    2, 0, 0, 0, 1536, 100663296, 432345564227567616, 432345564227567616, 6, 2, 2, 2, 28, 60, 60, 6, 6, 6, 6, 6, 1, 6, 26, 58, 58, 3, 3, 3, 2, 2, 2, 0, 0, 0,
    10240, 671088640, 2882303761517117440, 2882303761517117440, 40, 4, 4, 4, 25, 57, 57, 40, 40, 40, 40, 40, 1, 40, 24, 56, 56, 0, 0, 0, 2, 2, 2, 0, 0, 0,
    33024, 2164260864, -9151314442816847872, -9151314442816847872, 129, 1, 1, 1, 23, 55, 55, 129, 129, 129, 129, 129, 1, 129, 28, 60, 60, 2, 2, 2, 2, 2, 2, 0,
    0, 0, 3072, 201326592, 864691128455135232, 864691128455135232, 12, 3, 3, 3, 27, 59, 59, 12, 12, 12, 12, 12, 1, 12, 21, 53, 53, 0, 0, 0, 2, 2, 2, 0, 0, 0,
    260, 17039360, 73183493944770560, 73183493944770560, 1, 1, 1, 1, 20, 52, 52, 1025, 1025, 1025, 1025, 1025, 1, 1025, 0, 0, 0, 0, 0, 0, 31, 63, 63, 1, 1, 1,
    65023, 4261412863, -144115188075855873, -144115188075855873, 253, 1, 1, 1, 29, 61, 61, 3, 3, 3, 3, -3, 1, -3, 24, 56, 56, 3, 3, 3, 3, 3, 3, 1, 1, 1, 51200,
    3355443200, -4035225266123964416, -4035225266123964416, 200, 4, 4, 4, 23, 55, 55, 200, 200, 200, 200, 200, 1, 200, 0, 0, 0, 1, 1, 1, 27, 59, 59, 1, 1, 1,
    12027, 788267007, 3385581019875770367, 3385581019875770367, 46, 2, 2, 2, 20, 52, 52, 1234, 1234, 1234, 1234, -1234, 1, -1234, 16, 48, 48, 5, 5, 5, 7, 7, 7,
    1, 1, 1, 24810, 1625948160, 6983394172191375360, 6983394172191375360, 96, 6, 6, 6, 15, 47, 47, 60000, 60000, 60000, 60000, 60000, 1, 60000, 25, 57, 57, 0,
    0, 0, 4, 4, 4, 0, 0, 0, 19712, 1291845632, 5548434740920451072, 5548434740920451072, 77, 1, 1, 1, 24, 56, 56, 77, 77, 77, 77, 77, 1, 77, 0, 0, 0, 1, 1, 1,
    28, 60, 60, 0, 0, 0, 45823, 3003121663, -5548434740920451073, -5548434740920451073, 178, 2, 2, 2, 24, 56, 56, 78, 78, 78, 78, -78, 1, -78, 0, 32, 32, 11,
    11, 11, 13, 13, 13, 1, 1, 1, 40, 2649070, 11377669014814720, 11377669014814720, 0, 12, 12, 12, 2, 31, 31, 294967296, 4000000000, 4000000000, 4000000000,
    4000000000, 1, 4000000000, 30, 30, 30, 0, 0, 0, 2, 3, 3, 0, 1, 1, 768, 50331648, 216172782147338240, 216172782147338240, 3, 1, 1, 1, 29, 29, 29, 3,
    8589934595, 8589934595, 8589934595, 8589934595, 1, 8589934595, 0, 0, 0, 0, 0, 0, 31, 62, 62, 1, 0, 0, 64511, 4227858431, -288230376218820609,
    -288230376218820609, 251, 1, 1, 1, 28, 28, 28, 5, 17179869189, 17179869189, 17179869189, -17179869189, 1, -17179869189, 31, 0, 0, 0, 0, 0, 1, 5, 5, 1, 1, 1,
    256, 16777216, 72057594037928176, 72057594037928176, 1, 1, 1, 1, 30, 3, 3, 1, 1152921504606846975, 1152921504606846975, 1152921504606846975,
    -1152921504606846975, 1, -1152921504606846975, 2, 27, 27, 4, 4, 4, 13, 15, 15, 1, 1, 1, 36984, 2423805492, -8036578753402372096, -8036578753402372096, 144,
    5, 5, 5, 1, 26, 26, 878082192, 78187493520, 78187493520, 78187493520, 78187493520, 1, 78187493520, 0, 0, 0, 0, 0, 0, 31, 63, 63, 1, 1, 1, 63487, 4160749567,
    -576460752303423489, -576460752303423489, 247, 1, 1, 1, 27, 59, 59, 9, 9, 9, 9, -9, 1, -9, 31, 63, 63, 0, 0, 0, 1, 1, 1, 1, 1, 1, 256, 16777216,
    72057594037927936, 72057594037927936, 1, 1, 1, 1, 30, 62, 62, 1, 1, 1, 1, 1, 1, 1, 28, 60, 60, 0, 0, 0, 3, 3, 3, 1, 1, 1, 2816, 184549376,
    792633534417207296, 792633534417207296, 11, 1, 1, 1, 27, 59, 59, 11, 11, 11, 11, 11, 1, 11, 0, 0, 0, 0, 0, 0, 30, 62, 62, 0, 0, 0, 63999, 4194303999,
    -432345564227567617, -432345564227567617, 249, 1, 1, 1, 28, 60, 60, 7, 7, 7, 7, -7, 1, -7, 26, 58, 58, 0, 0, 0, 3, 3, 3, 1, 1, 1, 10496, 687865856,
    2954361355555045376, 2954361355555045376, 41, 1, 1, 1, 25, 57, 57, 41, 41, 41, 41, 41, 1, 41, 30, 0, 0, 0, 0, 0, 2, 30, 30, 0, 0, 0, 768, 50331648,
    216172786157092863, 216172786157092863, 3, 1, 1, 1, 29, 27, 27, 3, 68719476733, 68719476733, 68719476733, -68719476733, 1, -68719476733, 29, 29, 29, 1, 1,
    1, 2, 3, 3, 0, 1, 1, 1536, 100663296, 432345564294676480, 432345564294676480, 6, 2, 2, 2, 28, 28, 28, 6, 17179869190, 17179869190, 17179869190, 17179869190,
    1, 17179869190, 0, 0, 0, 0, 0, 0, 15, 35, 35, 1, 1, 1, 31156, 2041877666, 8769797800774063359, 8769797800774063359, 121, 1, 1, 1, 0, 9, 9, 1567312775,
    12345678901234567, 12345678901234567, 12345678901234567, -12345678901234567, 1, -12345678901234567, 27, 59, 59, 0, 0, 0, 3, 3, 3, 1, 1, 1, 5376, 352321536,
    1513209474796486656, 1513209474796486656, 21, 1, 1, 1, 26, 58, 58, 21, 21, 21, 21, 21, 1, 21, 25, 57, 57, 0, 0, 0, 4, 4, 4, 0, 0, 0, 21248, 1392508928,
    5980780305148018688, 5980780305148018688, 83, 1, 1, 1, 24, 56, 56, 83, 83, 83, 83, 83, 1, 83, 26, 58, 58, 3, 3, 3, 2, 2, 2, 0, 0, 0, 10240, 671088640,
    2882303761517117440, 2882303761517117440, 40, 4, 4, 4, 25, 57, 57, 40, 40, 40, 40, 40, 1, 40, 29, 61, 61, 1, 1, 1, 2, 2, 2, 0, 0, 0, 1536, 100663296,
    432345564227567616, 432345564227567616, 6, 2, 2, 2, 28, 60, 60, 6, 6, 6, 6, 6, 1, 6, 25, 57, 57, 0, 0, 0, 3, 3, 3, 1, 1, 1, 24832, 1627389952,
    6989586621679009792, 6989586621679009792, 97, 1, 1, 1, 24, 56, 56, 97, 97, 97, 97, 97, 1, 97, 29, 61, 61, 1, 1, 1, 2, 2, 2, 0, 0, 0, 1536, 100663296,
    432345564227567616, 432345564227567616, 6, 2, 2, 2, 28, 60, 60, 6, 6, 6, 6, 6, 1, 6, 2, 2, 2, 30, 62, 62, 2, 2, 2, 2, -2, 1, -2, 2, 2, 2, 28, 60, 60, 6, 6,
    6, 6, -6, 1, -6, 1, 1, 1, 23, 55, 55, 129, 129, 129, 129, -129, 1, -129, 1, 1, 1, 29, 61, 61, 3, 3, 3, 3, -3, 1, -3, 1, 1, 1, 28, 60, 60, 5, 5, 5, 5, -5, 1,
    -5, 1, 1, 1, 26, 58, 58, 17, 17, 17, 17, -17, 1, -17, 0, 0, 0, 31, 63, 63, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 31, 63, 63, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 31, 63,
    63, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0,
    0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1,
    1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0,
    0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1,
    0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0,
    1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 0, 0, 0, 40, 40, 40, 7, 7, 7, 2, 3, 2, 3, 6, 5, 2, 1, 48, 48, 48, -7, -7, -7, -3, -3, -3, -3, 6, 5, -3, 1, 108, 108, 108, 7, 7, 7, 6, 7,
    6, 7, 96, 6, 7, 2, 60, 60, 60, -7, -7, -7, -4, -3, -3, -4, 6, 5, -4, 1, 2072, 2072, 2072, 7, 7, 7, 129, 130, 129, 130, 6, 129, 130, 7, 197530854522617856,
    197530862419753088, 197530862419753072, -7, -7, -7, -12345678901234568, -12345678407663616, -12345678901234567, -12345678901234568, 6, 5,
    -12345678901234568, 53, 48, 48, 48, -7, -7, -7, -3, -3, -3, -3, 6, 5, -3, 1, 3200, 3200, 3200, 7, 7, 7, 200, 200, 200, 200, 6, 200, 200, 7, 1248, 1248,
    1248, -7, -7, -7, -78, -78, -78, -78, 6, 5, -78, 6, 112, 112, 112, -7, -7, -7, -7, -7, -7, -7, 6, 5, -7, 2, 16, 16, 16, 7, 7, 7, 1, 1, 1, 1, 3, 5, 1, 0,
    176, 176, 176, 7, 7, 7, 11, 11, 11, 11, 3072, 11, 11, 3, 104, 104, 104, 7, 7, 7, 6, 7, 6, 7, 96, 6, 6, 2, 1556, 1556, 1556, 7, 7, 7, 97, 98, 97, 97, 6, 97,
    97, 6, 1556, 1556, 1556, -7, -7, -7, -98, -97, -97, -97, 6, 5, -97, 6, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1,
    1, 1, 0, 0, 0, 1, 0, 1, 1, 1, 65, 0, 3, 0, 100, 1, 122120121, 2, 28, 60, 60, 1, 1, 1, 3, 3, 3, 1, 1, 1, 3584, 234881024, 1008806316530991104,
    1008806316530991104, 14, 2, 2, 2, 27, 59, 59, 14, 14, 14, 14, 14, 1, 14, 0, 0, 0, 0, 1, 1, 1, 0, 0, 39, 30, 62, 61, 0, 1, 0, 1, 2, 2, 1, 0, 1, 3584,
    251658240, 1152921504606846976, 1224979098644774912, 18, 1, 3, 1, 26, 58, 58, 25, 26, 27, 28, 29, 1, 31, 65, 29, 60, 60, 0, 0, 0, 3, 3, 4, 1, 0, 0, 7936,
    553648128, 2522015791327477760, 2666130979403333632, 39, 1, 1, 1, 25, 57, 57, 53, 55, 57, 59, 61, 1, 65, 65, 2, 2, 2, 26, 58, 58, 0, 2, 0, 2, 2, 1, 1, 0, 0,
    7168, 452984832, 1873497444986126336, 1801439850948198400, 24, 1, 2, 1, 26, 58, 58, 17, 16, 15, 14, 13, 1, 11, 11, 1, 1, -8
  };
  if (sizeof want / sizeof *want != all) { printf ("%d answers, %d questions\n", (int) (sizeof want / sizeof *want), all); return 2; }
  for (int k = 0; k < all; k++) {
    struct row r = AT (k);
    if (r.got != want[k]) { if (wrong++ < 40) printf ("%s %s: %lld, gcc's %lld\n", k < m ? "static" : k < n ? "main" : "after", r.what, r.got, want[k]); }
  }
  printf ("%d of %d wrong\n", wrong, all);
#endif
  return wrong != 0;
}
