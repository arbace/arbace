/* Loops that go round once: a macro's `do { ... } while (0)`, empty, with a way out in its middle, one in another; and one whose end is a constant that isn't zero. The test of a
   constant made just before it is none (--peep's jumps), and nothing of an empty one is left. Our own writing: a turnstile. */
/* nobj-with: --regs body --peep all */
/* nobj-mutant: peep-told */
/* nobj-bytes: empty 32 */
/* nobj-bytes-arm64: empty 36 */
extern long tick(long);
#define NONE() do { } while (0)
#define PASS(x) do { tick(x); } while (0)
#define SOME(x) do { if ((x) & 1) break; tick((x) * 10); if ((x) & 2) break; tick((x) * 100); } while (0)
/* nothing but its result */
long empty(long a) { NONE(); NONE(); NONE(); NONE(); return a + 1; }
long passes(long a) { PASS(a); PASS(a + 1); NONE(); return a * 2; }
long some(long a) { long s = 0; for (long i = 0; i < a; i++) { SOME(i); s += i; } return s; }
/* one in another, the inner's way out not the outer's */
long nested(long a) { long s = 0; do { do { if (a > 3) break; s += tick(a); } while (0); if (a == 5) break; s += 7; NONE(); } while (0); return s; }
/* round and round until told: the constant is one, and the loop is left in its middle */
long rounds(long a) { long s = 0; do { s += a; if (tick(s) > 90) break; a++; } while (1); return s; }
/* the constant is read later too */
long kept(long a) { long none = 0; do { tick(a); } while (0); none += a & 0; return tick(none) + none; }
