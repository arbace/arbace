/* kflags-1226 (doc/core/SPEC.md §15.36, §15.43): object-retaddr-stack.c on the kernel's stack, which is aligned to 8 alone (-mpreferred-stack-boundary=3; rustc's
   override-stack-alignment): the wrapper of the return address calls the body at 8, not less, whatever its caller's stack, and an object of 16 in the body aligns
   its own frame. The kernel's users of _RET_IP_ and __builtin_return_address(0) whose arguments take all six registers.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr-stack8.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -mpreferred-stack-boundary=3 */
/* c2r-mutant: ra-skew */
/* c2r-mutant: ra-reg */
extern int level(void);
extern int sixteen(void *at);
struct wide { long a[4]; } __attribute__((aligned(16)));
/* none, one and two words of arguments on the stack; the wrapper pads for some, and the caller may stand at 8 or at 16 */
void *none(int a, int b, int c, int d, int e, int f) { return level() == 0 && a == 1 && f == 6 ? __builtin_return_address(0) : 0; }
void *one(int a, int b, int c, int d, int e, int f, long g) { return level() == 0 && a == 1 && f == 6 && g == 7 ? __builtin_return_address(0) : 0; }
void *two(int a, int b, int c, int d, int e, int f, long g, long h) {
  struct wide w = { { a, f, g, h } };
  return level() == 0 && sixteen(&w) && w.a[2] == 7 && w.a[3] == 8 ? __builtin_return_address(0) : 0;
}
