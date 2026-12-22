/* ci-run verdict: exit 0. setjmp inside a statement expression (queue 814, review 814's M2; doc/c/SPEC.md §7.8): a declaration
   `int q = setjmp(b)` and an expression statement `q = setjmp(b)` in a statement expression that initializes an automatic
   object. The enclosing declaration is the setjmp statement: a longjmp runs it again, setjmp returning the longjmp's value,
   and the block's earlier declarations keep their values (C11 7.13.2.1), so each function returns 32 (k counted three times,
   r 2). Checks itself: a difference prints BAD and returns 1. */
#include <setjmp.h>
#include <stdio.h>
static jmp_buf b1;
static volatile int guard;
static int decl_in_sx(void) {
  volatile int k = 0;
  int r = ({ int q = setjmp(b1); q + 0; });
  if (++guard > 50) return -1;
  k++; if (r < 2) longjmp(b1, r + 1);
  return k * 10 + r;
}
static int stmt_in_sx(void) {
  volatile int k = 0;
  int r = ({ int q; q = setjmp(b1); q; });
  if (++guard > 50) return -1;
  k++; if (r < 2) longjmp(b1, r + 1);
  return k * 10 + r;
}
static int assign_sx(void) {
  volatile int k = 0;
  int r;
  r = ({ int q = setjmp(b1); q * 1; });
  if (++guard > 50) return -1;
  k++; if (r < 2) longjmp(b1, r + 1);
  return k * 10 + r;
}
int main(void) {
  int bad = 0, x;
  guard = 0; x = decl_in_sx(); printf("decl_in_sx %d%s\n", x, x == 32 ? "" : " BAD"); bad += x != 32;
  guard = 0; x = stmt_in_sx(); printf("stmt_in_sx %d%s\n", x, x == 32 ? "" : " BAD"); bad += x != 32;
  guard = 0; x = assign_sx(); printf("assign_sx %d%s\n", x, x == 32 ? "" : " BAD"); bad += x != 32;
  return bad ? 1 : 0;
}
