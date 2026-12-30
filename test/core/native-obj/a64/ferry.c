/* A function that calls nothing keeps no record of its frame and signs nothing, beside -fno-omit-frame-pointer too, as gcc's default has it (-momit-leaf-frame-pointer): the registers
   it has to give back and its own memory lie over the stack pointer. One that asks for its frame has the record, one that calls has it, one whose asm statement calls has it. Our own
   writing: a ferry's day.
   nobj-with: --regs body
   nobj-opts-arm64: -fno-omit-frame-pointer -mbranch-protection=pac-ret
   nobj-bytes-arm64: toll 12
   nobj-mutant: leaf-over
   nobj-mutant: leaf-frame */
long toll(long a) { return a + 7; }
/* more that lives at once than there are registers */
long load(const long *q, long n) {
  long a = q[0], b = q[1], c = q[2], d = q[3], e = q[4], f = q[5], g = q[6], h = q[7], i = q[8], j = q[9], k = q[10], l = q[11], m = q[12], o = q[13], p = q[14], r = q[15], s = q[16], t = q[17], u = q[18], v = q[19];
  for (long at = 0; at < n; at++) {
    a += b ^ at; b += c * 3; c ^= d + at; d += e; e ^= f << 1; f += g; g -= h; h ^= i; i += j * at; j -= k; k += l; l ^= m; m += o; o -= p; p ^= r; r += s; s -= t; t ^= u; u += v; v += a; }
  return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + i * 9 + j * 10 + k * 11 + l * 12 + m * 13 + o * 14 + p * 15 + r * 16 + s * 17 + t * 18 + u * 19 + v * 20; }
/* memory of its own */
long deck(long n) { long seat[12]; for (long i = 0; i < 12; i++) seat[i] = i * n + 1; long s = 0; for (long i = 0; i < 24; i++) s = s * 3 + (seat[(i * 5) % 12] ^= s); return s; }
/* the one before it in the chain of frames */
__attribute__((noinline)) void *before(void) { void **mine = __builtin_frame_address(0); return mine[0]; }
long landed(void) { return before() == __builtin_frame_address(0); }
/* an asm statement whose operands need registers that a callee gives back */
long tied(long a, long b) { long c = a * b, d = a ^ b, p = b, q = a, r = 3, s = 4, t = 5, u = 6, v = 7, w = 8, x = 9, y = 10;
  __asm__ volatile("add %0, %0, %1\n sub %1, %1, %9\n eor %2, %3, %4\n add %5, %6, %7\n sub %8, %9, %0" : "+r"(p), "+r"(q), "+r"(r), "+r"(s), "+r"(t), "+r"(u), "+r"(v), "+r"(w), "+r"(x), "+r"(y) : : "x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8");
  return a + b * 2 + c * 3 + d * 5 + p * 7 + q * 11 + r * 13 + s * 17 + t * 19 + u * 23 + v * 29 + w * 31 + x * 37 + y * 41; }
extern long pier(long);
long crossing(long a) { return pier(a + 1) + a; }
__asm__(".text\nquay: add x0, x0, #5\nret\n");
long moored(long a) { register long x0 __asm__("x0") = a; __asm__ volatile("bl quay" : "+r"(x0) : : "x30"); return x0 * 2; }
