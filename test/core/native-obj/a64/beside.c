/* Values that wait in the frame side by side, put there and fetched one behind the other: one stp or ldp for two (--peep's pairs), the registers a function gives back too. An odd
   one stays alone, and so do the words of a volatile array, whose every write C counts. Our own writing: a cloakroom's six coats. */
/* nobj-with: --regs body --peep all */
/* nobj-mutant: peep-pair-turned */
/* nobj-bytes-arm64: six 140 */
/* nobj-bytes-arm64: ten 240 */
extern long hang(long, long, long, long, long, long);
extern void call(void);
long six(long a, long b, long c, long d, long e, long f) { call(); return hang(f, e, d, c, b, a) - hang(a, b, c, d, e, f); }
long five(long a, long b, long c, long d, long e) { call(); long r = a * 10000 + b * 1000 + c * 100 + d * 10 + e; call(); return hang(e, d, c, b, a, r); }
long words(long a, long b) { volatile long w[4] = { a, b, a + b, a - b }; call(); w[0] = 1; w[1] = 2; call(); return hang(w[3], w[2], w[1], w[0], a, b); }
long round_six(long a, long b, long c, long d, long e, long f) { long s = 0; for (long i = 0; i < 9; i++) { call(); s += hang(a + i, b - i, c, d ^ s, e, f); a += b; d -= c; } return s + a + b + c + d + e + f; }
/* more than the registers hold: these wait in the frame */
long ten(long a, long b, long c, long d, long e, long f, long g, long h) { long i = a ^ g, j = b ^ h; call(); long r = hang(a, b, c, d, e, f) + hang(g, h, i, j, a, b); call(); return r + hang(h, g, f, e, d, c) + i * 3 + j; }
