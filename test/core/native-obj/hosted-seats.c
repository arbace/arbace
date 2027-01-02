/* Our own writing: values that stay in registers in a program's code: rounds of a mix with rotates, a base with an index, loads that are an operand, values across calls.
 * nobj-with: --hosted --place-small
 * nobj-regs: body
 * nobj-mutant: peep-scale
 * nobj-mutant: peep-sum-live
 * nobj-mutant: peep-operand-live
 * nobj-mutant: peep-mask
 * nobj-mutant: peep-rotate-other
 * nobj-mutant: peep-rotate-upper
 * nobj-mutant: peep-seat-taken
 * nobj-mutant: peep-seat-call
 * nobj-mutant: peep-seat-width-4:found
 * nobj-mutant: peep-seat-width-8:found
 */
typedef unsigned long long u64; typedef unsigned u32;
extern u64 seen(u64);
static inline u64 turn(u64 x, int n) { return (x >> n) | (x << (64 - n)); }
/* more values at once than there are registers */
u64 rounds(const u64 *p, u64 n) {
  u64 a = p[0], b = p[1], c = p[2], d = p[3], e = 5, f = 6, g = 7, h = 8, i = 9, j = 10, k = 11, l = 12, m = 13, o = 14, q = 15, r = 16;
  while (n--) {
    a += b + p[n & 3]; d = turn(d ^ a, 29); c += d; b = turn(b ^ c, 23);
    e += f + p[(n + 1) & 3]; h = turn(h ^ e, 17); g += h; f = turn(f ^ g, 61);
    i += j ^ b; l = turn(l ^ i, 29); k += l; j = turn(j ^ k, 23);
    m += o ^ f; r = turn(r ^ m, 17); q += r; o = turn(o ^ q, 61);
  }
  return a ^ b * 3 ^ c * 5 ^ d * 7 ^ e * 9 ^ f * 11 ^ g * 13 ^ h * 15 ^ i * 17 ^ j * 19 ^ k * 21 ^ l * 23 ^ m * 25 ^ o * 27 ^ q * 29 ^ r * 31;
}
/* rotates of 32 bits, by `|`, `+` and `^`; two shifts that are none: of two values, of counts that don't add up, of a word with an upper half */
u32 small(u32 x, u32 y) { return ((x >> 7) | (x << 25)) + ((y << 13) + (y >> 19)) * 3 + ((x << 1) ^ (x >> 31)); }
u64 none(u64 x, u64 y) { return ((x >> 9) | (y << 55)) + ((x >> 9) | (x << 54)) * 3; }
u64 upper(u64 x) { return (u32) ((x >> 7) | (u32) (x << 25)); }
/* a base and an index, of each size */
long of_table(const unsigned char *b, const short *h, const int *w, const long *q, long i, long j) { return b[i] + h[j] * 3L + w[i + 1] * 5L + q[j - 1] * 7L + w[j] - q[i]; }
/* a word loaded for two uses, and for one */
long twice(const long *p, long a, long b) { long v = p[1]; long x = a + v, y = b ^ v, z = a - p[2], w = b & p[3], t = a | p[4]; return x * y + z * w + t * p[5]; }
/* values on both sides of calls */
u64 across(u64 a, u64 b, u64 c) { u64 x = a * 3 + b, y = b * 5 + c, z = c * 7 + a, s = 0; for (int i = 0; i < 9; i++) { s += seen(x + i) ^ y; x += z; y ^= s; } return s + x * y + z; }
/* a word that a float's instruction asks of the frame too */
double both(const long *p, long n) { double s = 0; for (long i = 0; i < n; i++) { long v = p[i] * 3 - i; s += (double) v; if (v & 1) s -= (double) (v >> 1); } return s; }
/* one value after another in a name, by two ways that meet */
long ways(long a, long b, int k) { long v; if (k & 1) v = a * b + 3; else v = a - b; long u = v + k; if (k & 2) v = u * 5; for (int i = 0; i < k; i++) { v = v * 3 + u; if (v & 4) u = v - a; } return u ^ v; }
/* 32 bits kept of 64, the whole read again too; masks that take something and that take nothing */
u64 halves(u64 a, u64 b) { u64 x = a * b, y = a + b, z = a - b * 3, w = ~a ^ b; return ((u32) x ^ x >> 3) + ((u32) y * 5ull) + (y >> 1) + ((u32) z ^ z) + (u32) w * 7ull + w + (u32) (a << 9) + (a << 9) + (u32) (a << 40); }
u64 masks(u64 a, const u32 *p) { u64 l = p[0], c = p[1] & 0xff; return (l & 0xffffffffull) * 3 + (a & 0xffffffffull) * 5 + (c & 0xfff) * 7 + (a & 0xfff) * 9 + (l & 0xffff) + ((a >> 40) & 0xffffff) * 11 + ((a >> 40) & 0xfffff); }
/* a sum whose lowest half is taken apart from it */
u64 parts(u64 a, u64 b) { u64 x = a + b; u32 l = (u32) x; return seen(l) ^ x; }
u64 apart(u64 a, u64 b) { u64 x = a * b; u64 l = (u32) x; return l * l + x; }
long double tenfold(const long *p, long n) { long double s = 0; for (long i = 0; i < n; i++) { long v = p[i] * 3 - i; s += (long double) v * 10; if (v & 1) s -= v >> 1; } return s; }
/* a sum of which memory gets 32 bits, and which is read no more */
void stored(u32 *r, u64 a, u64 b) { r[0] = (u32) (a + b); r[1] = (u32) (a * b); r[2] = (u32) ~a; r[3] = (u32) (a << 7); r[4] = (u32) (a - b) + r[0]; }
/* a sum that is an address twice, a word times 8 that is an index once and a value behind it, a widening of a widening */
struct cell { u64 n; u32 k; };
u64 again(unsigned char *b, long *q, struct cell *c, long i, long j) { b[i + j * 3] += 5; *(long *) ((char *) q + (i + j) * 8) += 7; c->n += j; ((u32 *) ((char *) c + i + 7))[0] ^= 9; long at = i << 3; long v = *(long *) ((char *) q + at) + at; return v * 3 + (unsigned char) (unsigned short) (v >> 3); }
/* more values than registers, each asked for its lowest byte, two, four and eight bytes: a register that holds one is named by the width of what asks (another width is no instruction) */
u64 lowest(const u64 *p, int n) {
  u64 a = p[0], b = p[1], c = p[2], d = p[3], e = p[4], f = p[5], g = p[6], h = p[7], s = 0;
  for (int i = 0; i < n; i++) {
    s += (unsigned char) a + (unsigned short) b * 3 + (u64) (u32) c * 5 + d + (signed char) e + (short) f * 7 + (long long) (int) g * 9 + h;
    a = b * 3 + i; b = c ^ s; c = d + (unsigned char) s; d = e * 5; e = f + (unsigned short) a; f = g ^ b; g = h + (u32) s; h = s * 7;
  }
  return s ^ a ^ b ^ c ^ d ^ e ^ f ^ g ^ h;
}
/* 32 bits put together from bytes, and sums and ands of 32, more of them than registers: a slot's register asked for its lower half */
u32 gathered(const unsigned char *c, u32 *s, int n) {
  u32 a = s[0], b = s[1], d = s[2], e = s[3], f = s[4], g = s[5], h = s[6], k = s[7];
  while (n--) {
    u32 l, m, t, u;
    l = ((u32) *c++) << 24; l |= ((u32) *c++) << 16; l |= ((u32) *c++) << 8; l |= (u32) *c++;
    m = ((u32) *c++) << 24; m |= ((u32) *c++) << 16; m |= ((u32) *c++) << 8; m |= (u32) *c++;
    t = k + ((f >> 6) | (f << 26)) + ((f & g) ^ (~f & h)) + l; u = ((a >> 2) | (a << 30)) + ((a & b) ^ (a & d) ^ (b & d)) - m;
    k = h; h = g; g = f; f = e + t; e = d; d = b; b = a; a = t + u;
  }
  s[0] = a; s[1] = b; s[2] = d; s[3] = e; s[4] = f; s[5] = g; s[6] = h; s[7] = k; return a ^ f;
}
