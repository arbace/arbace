/* A number an asm statement only reads is still the call's constant (doc/core/SPEC.md §15.55): an input that hands over a value, in a register, as a constant, or
   in an output's register, is not modified (GCC's manual, "Extended Asm", InputOperands), and gcc 15.2 answers __builtin_constant_p 1 after each, at -O1 and -O2.
   c2r took each name of the statement for a write and refused `known`. The mutant takes them so again. Arbace's own, EPL-1.0. */
/* c2r-mutant: asm-written */
/* c2r-mutant-refused: an assertion c2r cannot decide */
void unknown(void) __attribute__((__error__("a number the build knows")));
#define inline_ static inline __attribute__((__always_inline__))
inline_ long known(const long n) { if (!__builtin_constant_p(n)) unknown(); return n * 3; }
inline_ long reg(long n) { long r = 1; asm("add %1, %0" : "+r" (r) : "r" (n) : "cc"); return r + known(n); }
inline_ long tied(long n) { long r; asm("inc %0" : "=r" (r) : "0" (n) : "cc"); return r + known(n); }
inline_ long named(long n) { long r; asm("inc %0" : [to] "=r" (r) : "[to]" (n) : "cc"); return r + known(n); }
inline_ long either(long n) { long r = 1; asm("add %1, %0" : "+r" (r) : "ri" (n) : "cc"); return r + known(n); }
inline_ long fixed(long n) { long r = 1; asm("add %1, %0" : "+r" (r) : "D" (n) : "cc", "memory"); return r + known(n); }
inline_ long made(long n) { long r = 1; asm("add %1, %k0" : "+r" (r) : "r" ((int) (n * 2 + 1) << 1) : "cc"); return r + known(n); }
inline_ long constant(const long n) { long r = 1; if (!known(n)) return 0; asm("add %1, %0" : "+r" (r) : "i" (n) : "cc"); return r; }
inline_ long held(long n) { long m = n, r = 1; asm("add %1, %0" : "+r" (r) : "r" (m) : "cc"); return r + known(m); }
long all(int k) { return k + reg(1) + 10 * tied(2) + 100 * named(3) + 1000 * either(4) + 10000 * fixed(5) + 100000 * made(6) + 1000000 * constant(7) + 10000000 * held(8); }
