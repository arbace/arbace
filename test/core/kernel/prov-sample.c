/* The provenance judge's own sample (doc/core/SPEC.md §38.5; bin/core-kernel prov sample). The first part: operations that the passes
   fold, forward and inline, each part of an expression on a line of its own, so that an operation placed by the wrong one of those it
   replaced is on the wrong line: prov-passed.edn has the passed operations' lines. The second: with an argument, a fault in
   a routine of the executable's own, or in the function the comment "fault X" names; the line is the comment's. */
struct big { long v[40]; };
typedef unsigned _BitInt(200) u200;
static int folded(void) {
  int k = 5;
  return ~
    k;
}
static int forwarded(int a) {
  int k = a;
  int m = -
    k;
  return m
    ^ 9;
}
static int leaf(int a) {
  int k = a * 3;
  return ~
    (k
     + 1);
}
static int inlined(int a) {
  return leaf(
      a + 2)
    - leaf(
      a);
}
static void copy(struct big *d, struct big *s) {
  *d = *s; /* fault c */
}
static int wide(u200 a, u200 b) {
  int k = 1;
  return k + (int)(a / b); /* fault w */
}
static int divide(int a, int b) {
  return a / b; /* fault d */
}
static int trap(int a) {
  if (a)
    __builtin_trap(); /* fault t */
  return 0;
}
int main(int argc, char **argv) {
  volatile int zero = 0;
  struct big b = { { 1, 2 } };
  switch (argc > 1 ? argv[1][0] : 0) {
  case 'c': copy(&b, (struct big *)(long)zero); return 2;
  case 'w': return wide(77, zero);
  case 'd': return divide(7, zero);
  case 't': return trap(1 + zero);
  }
  return folded() + forwarded(argc) + inlined(argc) + (int)b.v[1];
}
