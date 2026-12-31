/* Our own writing (c-random-1231): a rope, each strand laid from the one before it, which it reads twice. What is asked of the last one (is it a constant, which one, an
 * immediate, how many bits) is worked out once a strand: by both readings anew it took twice as long with each, and 22 were not done in 170 s.
 * nobj-mutant: asm-known
 */
typedef unsigned long u64;
#ifdef __x86_64__
#define ADD "leaq %c2(%1), %0"
#else
#define ADD "add %0, %1, %2"
#endif
#define IN static inline __attribute__ ((always_inline))
#define LAY(of, to) const u64 to = of ^ (of >> 3);
#define ROPE(a) LAY (a, b0) LAY (b0, b1) LAY (b1, b2) LAY (b2, b3) LAY (b3, b4) LAY (b4, b5) LAY (b5, b6) LAY (b6, b7) LAY (b7, c0) LAY (c0, c1) LAY (c1, c2) \
  LAY (c2, c3) LAY (c3, c4) LAY (c4, c5) LAY (c5, c6) LAY (c6, c7) LAY (c7, d0) LAY (d0, d1) LAY (d1, d2) LAY (d2, d3) LAY (d3, d4) LAY (d4, d5) LAY (d5, d6) \
  LAY (d6, d7) LAY (d7, e0) LAY (e0, e1) LAY (e1, e2) LAY (e2, e3) LAY (e3, e4) LAY (e4, e5) LAY (e5, end)
/* begun with what only the run knows */
u64 loose (u64 a) { ROPE (a) if (end > 5) return end; return a; }
/* begun with a constant */
u64 fixed (u64 a) { const u64 first = 1000000007; ROPE (first) if (end == 0) return 0; return a + end; }
/* with a number that the call gives */
IN u64 told (u64 a, const int first) { const u64 at = first; ROPE (at) return a * 3 + (__builtin_constant_p (end) ? end : 0); }
u64 tells (u64 a) { return told (a, 300) + told (a + 1, 7); }
/* for an immediate */
IN u64 held (u64 a, const int first) { const u64 at = first; u64 r; ROPE (at) asm (ADD : "=r" (r) : "r" (a), "i" (end & 1023)); return r; }
u64 holds (u64 a) { return held (a, 90) ^ held (a, 91); }
