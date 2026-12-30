/* Our own writing (knative-1226): integers past 64 bits inside a function, and the products and sums gcc's
 * builtins check by them; __builtin_isdigit, which is no call.
 * nobj-no-undef: isdigit
 * nobj-mutant: wide-at
 * nobj-mutant: branch:high:99:nowhere
 */
typedef unsigned long long u64; typedef unsigned __int128 u128;
u64 high(u64 a, u64 b) { return (u64)(((u128)a * b) >> 64); }
int product(u64 a, unsigned b, u64 *to) { u64 r; if (__builtin_mul_overflow(a, b, &r)) return -1; *to = r; return 0; }
int sum(long a, long b, long *to) { return __builtin_add_overflow(a, b, to); }
/* the product from its bit s on, put together from its halves; none of the lower one is left at 64 */
u64 scaled(u64 a, unsigned m, unsigned s) {
  unsigned char odds[40]; for (int i = 0; i < 40; i++) odds[i] = (unsigned char)(i * 11 + m);
  u128 p = (u128)a * m + s; u64 low = (u64)p, up = (u64)(p >> 64); /* made while odds is in use: the two may not share a place */
  return (s == 64 ? up : s ? up << (64 - s) | low >> s : low) + odds[(s * 3) % 40]; }
long mixed(long a, long b) { __int128 x = (__int128)a * b, y = x - a; return (long)(y >> 3) ^ (x < y) ^ (long)(x != y); }
int digits(const char *s) { int n = 0; while (__builtin_isdigit(*s)) n = n * 10 + *s++ - '0'; return n - __builtin_isdigit(n) - __builtin_isdigit(-80); }
