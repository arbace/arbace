/* Our own writing (knative-1226): what the last look at the instructions may take for the same and what it may not (arbace.kernel.native.peep): a
 * variable's old value and its new one, a value past a call, one copied and read again, one cut and widened, an address read at several distances,
 * a byte asked for some of its bits, ends that differ in a constant.
 * nobj-with: --peep all
 * nobj-regs: body
 * nobj-mutant: peep-slot-old
 * nobj-mutant: peep-call-kept
 * nobj-mutant: peep-copy-live
 * nobj-mutant: peep-width
 * nobj-mutant: peep-distance
 * nobj-mutant: peep-jump-far
 * nobj-mutant: peep-ends
 */
extern long spoils(long);
struct s { int a; unsigned b; unsigned char c; signed char d; unsigned short e; short f; long g; struct s *next; unsigned char bits[4]; };

long turned(long a, long b) { long x = a; long y = x + b; x = y * 3; y = x - a; x = y + x; return x * 5 + y; }
long past(long a, long b) { long x = a + b; long y = spoils(x); return x * 2 + y + spoils(a) - b; }
long twice(long a) { long c = a; c += 7; long d = c; d *= a; return a + c * 10 + d; }
long cut(long a) { int i = a; unsigned u = a; short s = a; unsigned char c = a; signed char k = i; return i + u * 3L + s * 5L + c * 7L + k * 11L + (int)(u + 1) + (unsigned)i; }
long kept_wide(struct s *p) { int i = p->a; long l = i; unsigned u = p->b; long m = u; unsigned char c = p->c; int n = c; unsigned v = c; return l + m * 2 + n * 3L + v + (int)c + (long)(short)c + (signed char)c; }
long reads(struct s *p) { return p->a + (long)p->b * 2 + p->c * 3 + p->d * 5 + p->e * 7 + p->f * 11 + p->g * 13 + p->bits[2]; }
void writes(struct s *p, long v) { p->a = v; p->b = v + 1; p->c = v + 2; p->d = v + 3; p->e = v + 4; p->f = v + 5; p->g = v + 6; p->bits[3] = 0; p->next = 0; p->bits[1] = 9; }
int asks(struct s *p) { int r = 0; if (p->c & 4) r |= 1; if (!(p->bits[1] & 0x81)) r |= 2; if (p->a == -3) r |= 4; if (p->a < 5) r |= 8; if (p->b > 7) r |= 16; if (p->b & 0x40000000) r |= 32;
  if (p->g > 100) r |= 64; if (p->c == 200) r |= 128; if (p->c > 100) r |= 256; if (p->next) r |= 512; if (p->d < 0) r |= 1024; if (p->e >= 40000) r |= 2048; if (p->f == -1) r |= 4096; return r; }
int ends(int k) { if (k == 1) return 11; if (k == 2) { spoils(k); return 12; } if (k == 3) { spoils(k); return 13; } if (k == 4) { spoils(k); return 12; } if (k > 9) return 11; spoils(1); return k; }
long shared(struct s *p, long k) { long r = 1; if (k > 3) { r = p->g; p->g = 0; } else if (k > 1) { r = p->a; p->g = 0; } else { r = k; p->g = 0; } return r + p->g; }
long chain(struct s *p) { long n = 0; while (p) { n = n * 3 + p->a; if (p->c == 7) break; p = p->next; } return n; }
int fours(long a, long b, long c, long d) { int z = 0, o = 1; if (a > b) z = 1; if (c > d) o = 0; if (a - b == 0) z += 4; if ((a & b) == 0) o += 8; if ((a ^ d) != 0) o += 16; return z * 100 + o; }
long six(long a, long b, long c, long d, long e, long f) { return a - b * 2 + c * 3 - d * 4 + e * 5 - f * 6; }
long calls(long a, long b) { return six(b, a, 0, 0, a, 1) + six(a, a, a, b, b, b) * 100 + six(0, 1, 2, 3, 4, 5); }
long sums(long *p, int n) { long s = 0; for (int i = 0; i < n; i++) { long v = p[i]; if (v < 0) continue; s += v; if (s > 1000) return s - 1; } return s; }
long volatiles(volatile int *p) { long a = *p; long b = *p; if (*p & 1) a++; *p = 0; *p = 0; return a * 2 + b; }
/* one name written again while a register holds what it was; more names live than registers */
long again(long *p, long n) { long a = p[0], b = p[1], c = p[2], d = p[3], e = p[4], f = p[5], g = p[6], h = p[7], i = p[8], j = p[9], k = p[10], l = p[11], s = 0;
  while (n--) { long o = a; a = b + n; s += o * a; o = c; c = d + s; s ^= o + c; o = e; e = f + s; s += o * e; o = g; g = h - s; s ^= o - g; o = i; i = j + o; s += o * i; o = k; k = l + n; s += o ^ k; b += c; d += e; f += g; h += i; j += k; l += a; }
  return s + a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + i * 9 + j * 10 + k * 11 + l * 12; }
