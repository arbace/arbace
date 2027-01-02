/* Our own writing: volatile objects of the frame, by a pointer and of the unit: each read and write that C says stands in the code, in its number, its width and its order. No output shows one that is gone.
 * (crossed: the frame begins as zero where nobody sees that it is written first, a volatile object's place too: one write more than C says, before the object's own; KERNEL-NATIVE-SURVEY.md §23)
 * (every other value of these functions has a register, in gcc's object and in ours, so an access to memory is a volatile one's)
 * nobj-with: --hosted --regs body
 * nobj-opts: -O2
 * nobj-volatile: plain w8 w8 r8 r8
 * nobj-volatile: unread w8 w8 r8
 * nobj-volatile: widths w1 w2 w4 w8 r1 r2 r4 r8
 * nobj-volatile: crossed w8 w4 w8 r4 r8 r4
 * nobj-volatile-ours: crossed w8 w8 w4 w8 r4 r8 r4
 * nobj-volatile: again w8 r8 w8 r8 r8 r8
 * nobj-volatile: looped w8 r8 w8 r8
 * nobj-volatile: through r4 w8 w4 r8 r8
 * nobj-volatile: shared w8 r8 w2 r8
 * nobj-mutant: frame-volatile
 */
long plain(long a) { volatile long v = a; v = a + 1; long x = v * 3; return x + v; }
long unread(long a) { volatile long v = a; v = a * 2; (void) v; return a ^ 5; }
long widths(long a) { volatile signed char c = a; volatile short s = a >> 3; volatile int i = a >> 5; volatile long l = a ^ 7; long x = c; x = x * 3 + s; x = x * 3 + i; return x * 3 + l; }
long crossed(long a) { volatile long v = a; volatile int w = a + 1; v = a * 3; long x = w; x = x * 7 + v; return x * 7 + w; }
long again(long a) { volatile long v = a; v = v + 3; (void) v; long x = v; return x * 5 + v; }
long looped(long n) { volatile long s = 7; for (long i = 0; i < n; i++) s = s * 3 + i; return s; }
long through(volatile long *p, volatile int *q) { *p = *q; *q = 5; long x = *p; return x * 3 + *p; }
volatile long word; volatile short half;
long shared(long a) { word = a; long x = word; half = a; return x * 3 + word; }
#ifdef SMALL
static long held(long a) { volatile long v = a; v = v + 1; return v; }
long placed(long a) { long x = held(a); return x * 7 + held(a * 3); }
#endif
