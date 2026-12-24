/* A ?: of void type whose other branch is a value (c2r-silent-1224): the value is no use and its effect a statement. cgo had
   counted the branch's yield as a use, held the value for it and printed nothing (`x ? y++ : (void)0` left y alone); c2r had
   refused it. And __atomic_test_and_set and __atomic_clear of an int: one byte read and written, not the object's four.
   The runs must equal ci's and gcc 15.2's. The raiser's faults void-cond and tas-wide make each wrong again. */
#include <stdio.h>
static int n;
static int f(int x) { n += x; return n; }
static void g(int x) { n += 100 * x; }
static int post(int c) { int y = 5; c ? y++ : (void)0; return y; }
static int other(int c) { int y = 5; c ? (void)0 : (y = 9); return y; }
static int part(int c) { int y = 1; (c ? f(5) : (void)0), y--; for (int i = 0; i < 2; i++, i > 1 ? f(6) : (void)0) y += 2; return y; }
static int inner(int c) { c && (c ? f(8) : (void)0, 1); ({ c ? f(9) : (void)0; }); (void)(c ? f(3) : (void)0); return n; }
static int set(int *p) { return __atomic_test_and_set(p, __ATOMIC_SEQ_CST); }
static void clear(int *p) { __atomic_clear(p, __ATOMIC_SEQ_CST); }
static void release(int *p) { __sync_lock_release(p); }
int main(void) {
  int c = 1;
  printf("%d %d %d %d\n", post(1), post(0), other(1), other(0));
  c ? f(1) : (void)0;
  printf("%d\n", n);
  !c ? (void)0 : f(2);
  c ? g(1) : f(4);
  if (c) c ? f(7) : (void)0;
  printf("%d %d", n, part(1));
  printf(" %d", n);
  printf(" %d %d\n", inner(0), inner(1));
  int x = 0x100, r = set(&x);
  printf("%d %#x", r, x);
  r = set(&x);
  printf(" %d %#x", r, x);
  x = 0x1ff; clear(&x);
  printf(" %#x", x);
  x = 0x1ff; release(&x);
  printf(" %#x\n", x);
  return 0;
}
