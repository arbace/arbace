/* Our own writing (khost-1226): a unit whose stack stands on 8 alone (-mpreferred-stack-boundary=3): no frame has a word that nothing uses; an object that asks for
 * 16 stands on 16 all the same, whatever the callers' frames are. (x86-64's alone.) 24 bytes: three registers' or slots' words, that 16's rule makes 32.
 * nobj-opts: -mno-sse -mpreferred-stack-boundary=3 -ftrivial-auto-var-init=zero
 * nobj-with: --small-frames
 * nobj-mutant: loose-align
 */
struct wide { long a[4]; } __attribute__((aligned(16)));
long pass(long a, long b);
long keep(struct wide *p, long v);
long three(long a, long b, long c) { long x = pass(a, b); return x + pass(b, c) * a; }
long two(long a, long b) { return pass(a, b) + a; }
long stands(long v, int n) { struct wide w; long r = keep(&w, v); return n ? r * 3 + stands(v + 1, n - 1) + three(v, n, r) + w.a[1] : two(r, w.a[3]); }
long stands_odd(long a, long b, int n) { struct wide w; long r = keep(&w, a) + a * b; return n ? r + stands_odd(b, a, n - 1) + stands(b, n) : r; }
