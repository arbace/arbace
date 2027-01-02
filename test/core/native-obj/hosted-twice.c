/* Our own writing: functions that call one that returns twice. What stands in a place of the frame when it returns the first time is there when it returns again, whatever the
 * code between put anywhere.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: twice-once
 * nobj-mutant: keep-rooms
 * nobj-no-steps-arm64: a child of vfork, which nobody steps, meets the marks set in the code
 * nobj-mutant-arm64: twice-once
 * nobj-mutant: twice-held
 * nobj-mutant-arm64: twice-held
 * nobj-mutant: held-names
 * nobj-mutant-arm64: held-names
 * nobj-no-line: rep
 */
typedef long jump[25];
extern int setjmp(long *);
extern int _setjmp(long *);
extern int vfork(void);
extern void longjmp(long *, int) __attribute__((noreturn));
extern void _exit(int) __attribute__((noreturn));
extern long note(long, long);
extern int waits(int);
extern double half(double);
jump back;

/* a, b and c are asked again behind the second return alone; the way of the first has as many values of its own at once */
long again(long a, long b, long c) {
  long x = a * 3 + b, y = b * 5 + c, z = c * 7 + a;
  if (setjmp(back)) return x * 10000 + y * 100 + z;
  long p = note(1, a), q = note(2, b), r = note(3, c), s = note(4, p + q);
  note(p + q + r + s, p * q - r * s);
  long t = note(5, q), u = note(6, r + t), v = note(7, u);
  note(p + q + t + u, v + r * s);
  longjmp(back, 1);
}
/* (it calls none of them, and may keep what it likes in registers) */
long turns(long n) { long s = n, i; for (i = 0; i < n; i++) s += note(i, s) * (n - i); return s; }
int count(int n) {
  volatile int i = 0; int got = setjmp(back);
  i++;
  if (got < n) { note(i, got); longjmp(back, got + 1); }
  return i * 100 + got;
}
double floats(double a, double b) {
  double x = a * b, y = a / b;
  if (_setjmp(back) == 0) { double p = half(a), q = half(b), r = half(p + q); note((long) (p * 8), (long) (q * r)); half(p + q + r); longjmp(back, 7); }
  return x + y;
}
static void thrown(long k) { long j = note(k, k + 1); if (j > 0) longjmp(back, (int) j); }
/* (an array nothing gave a value costs nothing at the entry) */
long nested(long k) {
  jump keep; long sum = k + 1, i;
  for (i = 0; i < 25; i++) keep[i] = back[i];
  int r = setjmp(back);
  if (!r) { long a = note(k, 9), b = note(a, 8); thrown(a + b); note(a, b); return -1; }
  for (i = 0; i < 25; i++) back[i] = keep[i];
  return sum * 1000 + r;
}
int child(int code) {
  int held = code * 2 + 1, other = code ^ 0x55;
  int pid = vfork();
  if (pid == 0) { long a = note(8, code), b = note(9, a), c = note(a, b), d = note(b, c); note(a + b, c + d); _exit((int) (code + (a & 0) + (b & 0) + (c & d & 0))); }
  return waits(pid) * 10000 + held * 100 + other;
}
/* vfork by a pointer that is const, a name of its own for it */
static int (*const forks)(void) = vfork, (*const forks_too)(void) = &vfork;
/* (more values on both ways than there are registers a call leaves alone: what a register holds is the parent's own again, what the frame holds is not) */
int held(int code) {
  long kept = code * 3 + 1, other = code ^ 0x33, third = code * 7 - 2, d = note(code, 1), e = note(code, 2), f = note(code, 3), g = note(code, 4), h = note(code, 5), i = note(code, 6);
  int pid = code & 1 ? forks() : (*forks_too)();
  if (pid) return waits(pid) * 10000 + kept * 100 + other + third + d * 3 + e * 5 + f * 7 + g * 11 + h * 13 + i * 17;
  long p = note(1, code), q = note(2, p), r = note(3, q), s = note(4, p + q), w = note(5, r), x = note(6, w), y = note(7, x), z = note(8, y);
  note(p + q + r + s, p * q - r * s); note(w + x, y + z); note(w * z, x * y); note(p * z, q * y); note(r * x, s * w);
  long t = note(5, q), u = note(6, r + t), v = note(7, u);
  note(p + q + t + u, v + r * s); _exit(code);
}
/* (another object of that name, a block's own, holds another function) */
extern int seven(void);
int hidden(int code) { static int (*const forks)(void) = seven; int r = forks(); { int (*const forks_too)(void) = seven; r = r * 10 + forks_too(); } return r * 100 + code; }
