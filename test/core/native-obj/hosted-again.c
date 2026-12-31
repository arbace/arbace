/* Our own writing: functions that return twice known by no name: one of another file whose declaration has the attribute, one a block declares, setjmp by a pointer.
 * nobj-with: --hosted
 * nobj-mutant: twice-untold
 * nobj-mutant: twice-named
 * nobj-mutant-arm64: twice-untold
 * nobj-mutant-arm64: twice-named
 */
typedef long jump[25];
extern int setjmp(long *);
extern int mark(long *) __attribute__((returns_twice));
extern void back_to(long *, int) __attribute__((noreturn));
extern void longjmp(long *, int) __attribute__((noreturn));
extern long note(long, long);
jump there;
static int (*const by)(long *) = setjmp;

#define BUSY(leave) \
  long p = note(1, a), q = note(2, b), r = note(3, c), s = note(4, p + q); \
  note(p + q + r + s, p * q - r * s); \
  long t = note(5, q), u = note(6, r + t), v = note(7, u); \
  note(p + q + t + u, v + r * s); \
  leave(there, 1)

long told(long a, long b, long c) {
  long x = a * 3 + b, y = b * 5 + c, z = c * 7 + a;
  if (mark(there)) return x * 10000 + y * 100 + z;
  BUSY(back_to);
}
long inside(long a, long b, long c) {
  extern int mark2(long *) __attribute__((__returns_twice__));
  long x = a * 5 + b, y = b * 3 + c, z = c * 9 + a;
  if (mark2(there)) return x * 10000 + y * 100 + z;
  BUSY(back_to);
}
long pointed(long a, long b, long c) {
  long x = a * 7 + b, y = b * 2 + c, z = c * 3 + a;
  if (by(there)) return x * 10000 + y * 100 + z;
  BUSY(longjmp);
}
