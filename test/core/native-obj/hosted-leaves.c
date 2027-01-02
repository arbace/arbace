/* Our own writing: what stands behind a second return is kept across asm statements too: a child of vfork that ends itself by a system call, a way back written in asm.
 * nobj-with: --hosted
 * nobj-mutant: twice-calls
 * nobj-no-steps-arm64: a child of vfork, which nobody steps, meets the marks set in the code
 * nobj-mutant-arm64: twice-calls
 */
extern int vfork(void);
extern int waits(int);
extern int setjmp(long *);
extern long jump[25];
extern int mark(long *) __attribute__((returns_twice));
#ifdef __aarch64__
#define LEAVE(code) do { register long x0 __asm__("x0") = (code), x8 __asm__("x8") = 93; __asm__ __volatile__("svc #0" : "+r"(x0) : "r"(x8) : "memory"); } while (0)
#define BACK(at) do { register long *x0 __asm__("x0") = (at); register long x1 __asm__("x1") = 1; __asm__ __volatile__("b back_to" : : "r"(x0), "r"(x1) : "memory"); } while (0)
#else
#define LEAVE(code) do { long ret; __asm__ __volatile__("syscall" : "=a"(ret) : "a"(60L), "D"(code) : "rcx", "r11", "memory"); } while (0)
#define BACK(at) __asm__ __volatile__("movl $1, %%eax\n\tjmp back_to" : : "D"(at), "S"(1L) : "memory")
#endif
int parted(int a, int b, int c) {
  int held = a * 3 + b, other = b * 5 + c, third = c * 7 + a;
  int pid = vfork();
  if (pid == 0) {
    long p = a + 11, q = b * p + 1, r = c * q + 2, s = p * r + 3, t = q * s + 4, u = r * t + 5, v = s * u + 6, w = t * v + 7;
    long code = ((p ^ q ^ r ^ s) + (t ^ u ^ v ^ w) + p * w + q * v + r * u + s * t) & 63;
    for (;;) LEAVE(code);
  }
  return waits(pid) * 1000000 + held * 10000 + other * 100 + third;
}
long back(long a, long b, long c) {
  long x = a * 3 + b, y = b * 5 + c, z = c * 7 + a;
  if (mark(jump)) return x * 10000 + y * 100 + z;
  long p = a + 11, q = b * p + 1, r = c * q + 2, s = p * r + 3, t = q * s + 4, u = r * t + 5, v = s * u + 6, w = t * v + 7;
  jump[8] = (p ^ q ^ r ^ s) + (t ^ u ^ v ^ w) + p * w + q * v + r * u + s * t;
  BACK(jump);
  __builtin_unreachable();
}
