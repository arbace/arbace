/* Which function clears the registers it used (-fzero-call-used-regs=used-gpr) when some are always_inline: gcc makes no function of one, so the one it is in clears for it, and for
   what that one calls the same way. One that is reached by its address too is a function, and clears its own. Our own writing: a lodge's keys.
   nobj-opts: -fzero-call-used-regs=used-gpr
   nobj-opts-arm64: -fzero-call-used-regs=used-gpr
   nobj-with: --regs body
   nobj-mutant: clear-callee
   nobj-mutant: clear-held */
#define IN static inline __attribute__((always_inline))
/* many words at once, all read again */
IN long hooks(long a, long b) { long c = a * 3 + b, d = b * 5 - a, e = c ^ d, f = c + 11, g = d - 13, h = e * 17, i = f ^ g; for (long n = 0; n < (b & 7); n++) { c += d; d ^= e; e += f; f -= g; g += h; h ^= i; i += c; } return c + d * 2 + e * 3 + f * 4 + g * 5 + h * 6 + i * 7; }
IN long board(long a, long b) { return hooks(b, a) - a; }
long porter(long a, long b) { return board(a, b) + 1; }
long night(long a, long b) { return a > b ? a - b : board(a + 1, b); }
void sweep(long *at, long a) { at[0] = hooks(a, 5); at[1] = a; }
/* reached by a call and by its address */
IN long guest(long a, long b) { long c = a * 7 + b, d = b * 3 - a, e = c ^ d, f = c + 19, g = d - 23, h = e * 29; for (long n = 0; n < (a & 7); n++) { c += d; d ^= e; e += f; f -= g; g += h; h ^= c; } return c + d * 2 + e * 3 + f * 4 + g * 5 + h * 6; }
long (*const by_name)(long, long) = guest;
long day(long a, long b) { return guest(b, a); }
