/* ci-run verdict: exit 0. A longjmp to a jmp_buf set by setjmp called through a pointer in a function that has returned
   (ci-setjmp-plain-1223, the reader's CSP2 (c)): undefined (C11 7.13.2.1p2, "the function containing the invocation of the
   setjmp macro has terminated execution"). The verdict is the run in which the jump lands back in g's old frame and g returns
   4 (`g 0`, then `g 4`), a run C does not promise. On ci the longjmp ends the program as one to a returned frame of a direct
   setjmp does ("longjmp to a frame that returned", Run's), not as one to a live frame's setjmp outside a setjmp statement
   ("... called outside a setjmp statement in g", which it said first: the check for code 0 ran before the one for a live
   frame): a known difference, divergences.edn's :longjmp-returned. Its output under such a run:
     g 0
     g 4 */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf plain;
static int g(int (*sj)(jmp_buf)) { return sj(plain); }

int main(void) {
  int (*sj)(jmp_buf) = setjmp;
  int r = g(sj);
  printf("g %d\n", r);
  if (r == 0) longjmp(plain, 4);
  return r == 4 ? 0 : 1;
}
