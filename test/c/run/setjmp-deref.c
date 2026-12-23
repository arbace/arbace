/* ci-run verdict: exit 0. setjmp called through `*` or `&` of its name, or of a file-scope object initialized with it:
   `(*setjmp)(b)`, `(&setjmp)(b)`, `(*sj)(b)`, `(&*sj)(b)`, each the same call as `setjmp(b)` in C (C11 6.5.2.2, 6.5.3.2: a
   function designator and the address and the indirection of it denote the function) (ci-setjmp-plain-1223, the reader's
   CSP2 (a)): ci's builder took only a bare name for a setjmp statement, so each was a plain call and its longjmp ended the
   program by name ("longjmp to a setjmp called outside a setjmp statement in main"). Each case: setjmp, then a longjmp from
   two frames down with its own value, setjmp returning it, the statements before it run once. Checks itself; a difference
   returns 1. Its output:
     setjmp-deref: 8 9 10 11, once each */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf b1;
static int (*sj)(jmp_buf) = setjmp;

static void down(int n, int v) { if (n > 0) down(n - 1, v); else longjmp(b1, v); }

int main(void) {
  volatile int runs = 0, bad = 0;
  int r;
  runs++;
  r = (*setjmp)(b1);
  if (r == 0) down(2, 8);
  bad |= r != 8 || runs != 1;
  runs = 0; runs++;
  r = (&setjmp)(b1);
  if (r == 0) down(2, 9);
  bad |= r != 9 || runs != 1;
  runs = 0; runs++;
  r = (*sj)(b1);
  if (r == 0) down(2, 10);
  bad |= r != 10 || runs != 1;
  runs = 0; runs++;
  r = (&*sj)(b1);
  if (r == 0) down(2, 11);
  bad |= r != 11 || runs != 1;
  if (bad) { printf("setjmp-deref: wrong\n"); return 1; }
  printf("setjmp-deref: 8 9 10 11, once each\n");
  return 0;
}
