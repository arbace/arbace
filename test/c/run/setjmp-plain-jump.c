/* ci-run verdict: exit 0. A longjmp to a jmp_buf set by setjmp called through a pointer that is no file-scope object
   initialized with setjmp, beside a direct setjmp in the same function (ci-setjmp-plain-1223; a reader's SJ1 on
   llvm-direct-real-1223, its LLVM twin `b 6 1` under lli). ci's setjmp is a statement of its function (SjStmt, SjBody): the
   pointer's call is none, so its jmp_buf records no statement to resume; the function's SjBody, there for the direct setjmp,
   took the longjmp, ran the body again from its entry and returned into the direct setjmp (`a 6 2`, status 1: the wrong
   setjmp, the statements before it run twice), a silent wrong result. On ci the longjmp now ends the program by name
   ("longjmp to a setjmp called outside a setjmp statement in beside", status 139), a known difference
   (test/c/check-known.edn, divergences.edn's :setjmp-plain). Calling setjmp other than as the macro is undefined (C11
   7.13.1.1); gcc calls the function and it returns twice. Checks itself: the pointer's setjmp returns longjmp's 6, the
   statements before the direct setjmp run once; a difference returns 1. Its output:
     b 6 1 */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf direct, plain;
static int side;

static void down(int n, int v) { if (n > 0) down(n - 1, v); else longjmp(plain, v); }

static int beside(int (*sj)(jmp_buf)) {
  side++;
  int a = setjmp(direct);
  if (a != 0) { printf("a %d %d\n", a, side); return 1; }
  int b = sj(plain);
  if (b != 0) { printf("b %d %d\n", b, side); return b == 6 && side == 1 ? 0 : 1; }
  down(2, 6);
  return 1;
}

int main(void) {
  int (*sj)(jmp_buf) = setjmp;
  return beside(sj);
}
