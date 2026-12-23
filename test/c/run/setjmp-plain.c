/* ci-run verdict: exit 0. A setjmp ci's builder makes no setjmp statement of (ci-setjmp-plain-1223): called through a
   pointer that is no object of static storage initialized with setjmp (a local's, a parameter's), beside a direct setjmp in the
   same function. Such a setjmp still runs and returns 0, and a longjmp to the direct one's jmp_buf resumes it, as C11
   7.13.2.1 says; only a longjmp to the pointer's own jmp_buf is refused by name (setjmp-plain-jump.c). Calling setjmp other
   than as the macro is undefined (7.13.1.1, a function named setjmp suppressed); gcc calls the function and it returns
   twice. Checks itself; a difference returns 1. Its output:
     setjmp-plain: a 5 1, p 0 */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf direct, plain;
static int side;

static void down(int n, int v) { if (n > 0) down(n - 1, v); else longjmp(direct, v); }

static int beside(int (*sj)(jmp_buf)) {
  volatile int p = -1;
  side++;
  int a = setjmp(direct);
  if (a != 0) {
    printf("setjmp-plain: a %d %d, p %d\n", a, side, p);
    return a == 5 && side == 1 && p == 0 ? 0 : 1;
  }
  p = sj(plain);   /* a plain call: returns 0, and nothing jumps back to it */
  down(2, 5);
  return 1;
}

int main(void) {
  int (*sj)(jmp_buf) = setjmp;
  return beside(sj);
}
