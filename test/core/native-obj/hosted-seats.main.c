/* Our own writing: the caller of hosted-seats.c. */
#include <stdio.h>
typedef unsigned long long u64; typedef unsigned u32;
u64 rounds(const u64 *, u64); u32 small(u32, u32); u64 none(u64, u64), upper(u64), across(u64, u64, u64);
long of_table(const unsigned char *, const short *, const int *, const long *, long, long), twice(const long *, long, long), ways(long, long, int);
struct cell { u64 n; u32 k; }; u64 again(unsigned char *, long *, struct cell *, long, long); u64 lowest(const u64 *, int); u32 gathered(const unsigned char *, u32 *, int); void stored(u32 *, u64, u64); long double tenfold(const long *, long); u64 parts(u64, u64), apart(u64, u64), halves(u64, u64), masks(u64, const u32 *);
double both(const long *, long);
u64 seen(u64 x) { __asm__ __volatile__("" : : : "rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11");
  register long a __asm__("r8") = 1, b __asm__("r9") = 2, c __asm__("r10") = 3, d __asm__("r11") = 4, e __asm__("rcx") = 5, f __asm__("rsi") = 6, g __asm__("rdi") = 7, h __asm__("rdx") = 8;
  __asm__ __volatile__("" : "+r"(a), "+r"(b), "+r"(c), "+r"(d), "+r"(e), "+r"(f), "+r"(g), "+r"(h)); return x * 0x9e3779b97f4a7c15ull ^ x >> 31; }
int main(void) {
  static const u64 p[4] = {0x0123456789abcdefull, 0xfedcba9876543210ull, 0xdeadbeefcafef00dull, 77};
  static const unsigned char b[8] = {200, 1, 2, 3, 250, 5, 6, 7}; static const short h[8] = {-1, 2, -3, 4, -5, 6, -7, 8}; static const int w[8] = {1000000, -2, 3, -4, 5, -6, 7, -8}; static const long q[8] = {1l << 40, -5, 9, -13, 17, -21, 25, -29};
  for (int n = 0; n < 40; n += 13) printf("%llx\n", rounds(p, n));
  printf("%x %llx %llx %llx\n", small(0x89abcdef, 0x12345678), none(p[0], p[1]), upper(p[0]), upper(p[1]));
  for (long i = 0; i < 6; i++) printf("%ld ", of_table(b, h, w, q, i, 6 - i));
  printf("%ld %ld\n", twice(q, 12345, -678), twice(q + 1, -9, 1l << 33));
  printf("%llx %.17g %.17g\n", across(3, 5, 7), both(q, 8), both(q, 3));
  for (int k = 0; k < 8; k++) printf("%ld ", ways(k * 7 - 9, 12 - k, k));
  static const u32 two[2] = {0xfedcba98u, 0x7654321u}; printf("%llx %llx %llx %llx\n", halves(p[0], p[1]), halves(p[1], p[2]), masks(p[1], two), masks(p[2], two + 0));
  puts("");
  unsigned char bs[8] = {1, 2, 3, 4, 5, 6, 7, 8}; long qs[4] = {11, 22, 33, 44}; struct cell ce = {5, 6}; u64 ag = again(bs, qs, &ce, 1, 2);
  printf("%llx %llx %x", ag, ce.n, ce.k); for (int i = 0; i < 8; i++) printf(" %x", bs[i]); for (int i = 0; i < 4; i++) printf(" %lx", qs[i]); puts("");
  u64 eight[8]; for (int i = 0; i < 8; i++) eight[i] = (i * 0x1000000010000001ull + 1) * 0x9e3779b97f4a7c15ull; for (int n = 0; n < 9; n++) printf("%llx ", lowest(eight, n)); puts("");
  unsigned char text[64]; for (int i = 0; i < 64; i++) text[i] = (unsigned char) (i * 37 + 11); u32 st[8] = {1, 0x80000000u, 3, 0xffffffffu, 5, 6, 0x12345678u, 8}; printf("%x", gathered(text, st, 8)); for (int i = 0; i < 8; i++) printf(" %x", st[i]); puts("");
  u32 five[5]; stored(five, p[1], p[2]); printf("%x %x %x %x %x\n", five[0], five[1], five[2], five[3], five[4]);
  printf("%llx %llx %llx %.20Lg\n", parts(p[0], p[1]), parts(p[1], p[2]), apart(p[0], p[1]), tenfold(q, 8));
}
