/* ci-run verdict: exit 0. Enumerations without a fixed underlying type whose values need 65 to 128 bits (queue 826,
   after-tag 42): `enum { A = -1, B = 0x8000000000000000 }` was long in ci, where gcc gives __int128. Expected values from
   gcc 15.2's source (its run owed to the oracle tier: bin/ci record-ref --corpus ci-run --only enum-wide.c): c-decl.cc's
   finish_enum (10143) takes the precision the least and greatest values need, signed when the least is negative
   (10175-10176; tree.cc 6634 tree_int_cst_min_precision), and for one wider than int c-common.cc 2343's
   c_common_type_for_size (10205): long or unsigned long up to 64 bits, __int128 or unsigned __int128 up to 128; the
   enumeration's compatible type is that type (10233-10234). The program checks sizeof, _Alignof and the type _Generic finds,
   then values through the type; it checks itself (abort on a difference), its output flushed first. An implicit value past
   a 64-bit predecessor's type (the review's p5b): build_enumerator (10506-10530) adds one in the widest literal type of the
   predecessor's signedness, where ci refused "overflow in enumeration values". */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails;
#define KIND(x) _Generic((x), int: "int", unsigned int: "uint", long: "long", unsigned long: "ulong", \
    long long: "llong", unsigned long long: "ullong", __int128: "i128", unsigned __int128: "u128", default: "other")
#define IS(x, k) do { printf("%s is %s\n", #x, KIND(x)); if (strcmp(KIND(x), k)) { printf("FAIL %s: %s, want %s\n", #x, KIND(x), k); fails++; } } while (0)
#define EQ(x, v) do { if ((x) != (v)) { printf("FAIL %s\n", #x); fails++; } } while (0)
enum s64 { S64A = -1, S64B = 0x7fffffffffffffff };             /* signed precision 64: long */
enum u64 { U64A = 0, U64B = 0xffffffffffffffff };              /* unsigned precision 64: unsigned long */
enum s65 { S65A = -1, S65B = 0x8000000000000000 };             /* 2^63 signed: precision 65, __int128 (the report's) */
enum s65n { S65N = -(__int128)0x8000000000000000 - 1 };        /* ~(-2^63 - 1) = 2^63: precision 65, __int128 */
enum u65 { U65A = (unsigned __int128)1 << 64 };                /* unsigned precision 65: unsigned __int128 */
enum u100 { U100A = 0, U100B = (unsigned __int128)1 << 100 };  /* unsigned precision 101 */
enum s128 { S128A = -((__int128)1 << 126), S128B = 5 };        /* signed precision 127 */
enum u128 { U128A = ~(unsigned __int128)0 };                   /* unsigned precision 128 */
enum n1 { N1A = 0x7fffffffffffffff, N1B };                      /* N1B 2^63: unsigned precision 64, unsigned long */
enum n2 { N2A = 0xffffffffffffffff, N2B };                      /* N2B 2^64: unsigned precision 65 */
enum n3 { N3A = 0x7fffffffffffffff, N3B, N3C = -1 };            /* signed precision 65 */
int main(void) {
  printf("sizes %zu %zu %zu %zu %zu %zu %zu %zu\n", sizeof(enum s64), sizeof(enum u64), sizeof(enum s65), sizeof(enum s65n),
         sizeof(enum u65), sizeof(enum u100), sizeof(enum s128), sizeof(enum u128));
  EQ(sizeof(enum s64), 8); EQ(sizeof(enum u64), 8);
  EQ(sizeof(enum s65), 16); EQ(_Alignof(enum s65), 16); EQ(sizeof(enum s65n), 16);
  EQ(sizeof(enum u65), 16); EQ(sizeof(enum u100), 16); EQ(sizeof(enum s128), 16); EQ(sizeof(enum u128), 16);
  { enum s64 a = 0; IS(a, "long"); }
  { enum u64 a = 0; IS(a, "ulong"); }
  { enum s65 a = 0; IS(a, "i128"); }
  { enum s65n a = 0; IS(a, "i128"); }
  { enum u65 a = 0; IS(a, "u128"); }
  { enum u100 a = 0; IS(a, "u128"); }
  { enum s128 a = 0; IS(a, "i128"); }
  { enum u128 a = 0; IS(a, "u128"); }
  /* C23 6.7.3.3: once complete, a constant outside int's range has the enumerated type */
  IS(S65B, "i128"); IS(U100B, "u128");
  /* values through the type: not truncated to 64 bits */
  { enum s65 a = S65B; EQ(a > 0, 1); EQ((unsigned long)(a >> 63), 1); a = S65A; EQ(a < 0, 1); }
  { enum u100 b = U100B; EQ((int)(b >> 100), 1); EQ((unsigned long)b, 0); }
  { enum s128 c = S128A; EQ(c < 0, 1); EQ((long)(c >> 120), -64); }
  { enum u128 d = U128A; EQ((unsigned long)(d >> 64), 0xffffffffffffffff); EQ(d + 1 == 0, 1); }
  { enum n1 a = N1B; IS(a, "ulong"); EQ(N1B == 0x8000000000000000, 1); }
  { enum n2 a = N2B; IS(a, "u128"); EQ((unsigned long)(N2B >> 64), 1); EQ((unsigned long)N2B, 0); }
  { enum n3 a = N3B; IS(a, "i128"); EQ(N3B > 0, 1); EQ(N3C < 0, 1); EQ(sizeof(enum n3), 16); }
  printf("enum-wide: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
