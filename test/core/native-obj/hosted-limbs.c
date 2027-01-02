/* Our own writing: integers of 128 bits as two words: products, sums with their carries, shifts by constants and by a count, over arrays and through a pointer.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: regs-short-cross
 * nobj-mutant: regs-short-count
 * nobj-mutant: peep-reckoned
 * nobj-mutant: frame-loose
 * nobj-mutant: frame-part
 */
typedef unsigned long long u64; typedef long long s64; typedef unsigned __int128 u128; typedef __int128 s128;
void times(u64 *r, const u64 *a, const u64 *b) { u64 t[8] = {0}; for (int i = 0; i < 4; i++) { u64 c = 0; for (int j = 0; j < 4; j++) { u128 x = (u128) a[i] * b[j] + t[i + j] + c; t[i + j] = (u64) x; c = (u64) (x >> 64); } t[i + 4] = c; } for (int i = 0; i < 8; i++) r[i] = t[i]; }
void columns(u128 *r, const u64 *a, const u64 *b) { r[0] = (u128) a[0] * b[0]; r[1] = (u128) a[0] * b[1] + (u128) a[1] * b[0]; r[2] = (u128) a[0] * b[2] + 2 * ((u128) a[1] * b[1]) + (u128) a[2] * b[0]; r[3] = r[2] - r[1] - r[0]; }
u128 whole(u128 a, u128 b) { return a * b; }
s128 whole_signed(s128 a, s128 b) { return a * b - (a ^ b); }
u128 lefts(u128 a) { return (a << 1) ^ (a << 63) ^ (a << 64) ^ (a << 65) ^ (a << 127) ^ (a << 0); }
u128 rights(u128 a) { return (a >> 1) ^ (a >> 63) ^ (a >> 64) ^ (a >> 65) ^ (a >> 127) ^ (a >> 0); }
s128 rights_signed(s128 a) { return (a >> 1) ^ (a >> 63) ^ (a >> 64) ^ (a >> 65) ^ (a >> 127); }
u128 by_count(u128 a, int n) { return (a << n) ^ (a >> (127 - n)); }
s128 by_count_signed(s128 a, int n) { return a >> n; }
u64 carried(u64 *r, const u64 *a, u64 k) { u128 c = 0; for (int i = 0; i < 6; i++) { c += (u128) a[i] * 38 + k; r[i] = (u64) c & 0xffffffffffffull; c >>= 48; } return (u64) c; }
int order(u128 a, u128 b, s128 c, s128 d) { return (a < b) | (a <= b) << 1 | (c < d) << 2 | (c >= d) << 3 | (a == b) << 4 | (a > 5) << 5; }
s128 mixed(s64 a, u64 b, int c) { s128 x = a; x = x * c + b; return -x / 7 + (x >> 3) + ~x % 1000003; }
/* sums of 128 bits in an array of the function's own, each place known; asked in part; by an address handed on; by an index from one past its end; of a volatile */
void gathered(u64 *r, const u128 *in) { u128 t[5]; t[0] = in[0] + 7; t[1] = in[1] + (in[4] << 23); t[2] = in[2] + (in[4] >> 41); t[3] = in[3] - in[4]; t[4] = 0;
  t[2] += t[3] >> 56; t[3] &= 0xffffffffffffffull; t[0] += t[2] >> 56; t[2] &= 0xffffffffffffffull; t[1] += t[0] >> 56; t[0] &= 0xffffffffffffffull; t[4] += t[1] >> 56; t[1] &= 0xffffffffffffffull; for (int i = 0; i < 5; i++) r[i] = (u64) t[i]; }
u64 in_part(u128 a, u128 b) { u128 x = a * 3 + b; unsigned lo; unsigned short mid; __builtin_memcpy(&lo, (char *) &x + 4, 4); __builtin_memcpy(&mid, (char *) &x + 7, 2); x += lo; return (u64) x ^ (u64) (x >> 64) * 5 + mid; }
extern void bump(u128 *);
u64 handed(u128 a, u128 b) { u128 x = a ^ b, y = a + b; bump(&x); return (u64) (x + y) ^ (u64) (y >> 64); }
u64 from_end(u64 a, int n) { u64 t[4] = {a, a + 1, a * 3, a * 5}, *e = t + 4, s = 0; t[2] += 9; for (int i = 1; i <= (n & 3) + 1; i++) s = s * 7 + e[-i]; return s; }
u64 kept_apart(u64 a) { volatile u64 v = a; v = a + 1; return v * 3 + v; }
u64 reckoned(u128 a) { s128 k = -5; u128 x = a * (u128) k + (k >> 3); return (u64) x ^ (u64) (x >> 64); }
