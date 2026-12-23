/* ci-run verdict: exit 0. setjmp called through a block-scope static object initialized with it,
   `static int (*sj)(jmp_buf) = setjmp;` (ci-setjmp-plain-1223, the reader's CSP2 (b)): ci's builder took only a file-scope
   object for an alias of setjmp (mir's new/setjmp2.c), so the call was a plain one and its longjmp ended the program by name
   ("longjmp to a setjmp called outside a setjmp statement in main"). An object of static storage keeps its initializer's value
   until a store; a call through one that no longer holds setjmp is a setjmp statement still, which runs as the plain call it is.
   The case: setjmp through the static, then a longjmp from two frames down with 9, setjmp returning it. Checks itself; a
   difference returns 1. Its output:
     r 9 */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf b1;

static void down(int n) { if (n > 0) down(n - 1); else longjmp(b1, 9); }

int main(void) {
  static int (*sj)(jmp_buf) = setjmp;
  int r = sj(b1);
  if (r) { printf("r %d\n", r); return r == 9 ? 0 : 1; }
  down(2);
  return 1;
}
