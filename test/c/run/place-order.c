/* ci-run verdict: exit 0. An assignment's place against a call on its right (c-order-core-1222's review, MEDIUM 2; gcc 15.2's
   answers, -O0 and -O2 alike, in the review's data/rv-c-order-core/place-order.gcc152.txt): a plain assignment takes its
   place (an index, a pointer) before the right side's call, `arr[ix] = fi ()` storing to arr[0] where fi sets ix to 2; a
   compound one after it, `arr[ix] += fi ()` updating arr[2], and reads its variable after it (`g += fg ()` 103, pr58943).
   ci takes them so; Go and Rust evaluate an assignment's right side before its index and pointer variables, so cgo binds
   them first (its flat.store; fault place-late). Checks itself against gcc's lines. */
#include <stdio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int arr[3], ix, g; int *p; int brr[3];
static int fi(void) { ix = 2; return 9; }
static int fg(void) { g = 100; return 3; }
static int fp(void) { p = brr; return 5; }
struct s { int a[3]; } st, *q; static struct s other;
static int fq(void) { q = &other; return 4; }
int main(void) {
  ix = 0; arr[0] = arr[1] = arr[2] = 0; arr[ix] = fi(); want("arr[ix] = fi()", arr[0] * 100 + arr[1] * 10 + arr[2], 900);
  { int loc[3] = {0}; ix = 0; loc[ix] = fi(); want("loc[ix] = fi()", loc[0] * 100 + loc[1] * 10 + loc[2], 900); }
  { int loc[3] = {0}; ix = 0; int *l = loc; l[ix] = fi(); want("l[ix] = fi()", loc[0] * 100 + loc[1] * 10 + loc[2], 900); }
  p = arr; arr[0] = brr[0] = 0; *p = fp(); want("*p = fp()", arr[0] * 10 + brr[0], 50);
  p = arr; arr[0] = brr[0] = 0; p[0] = fp(); want("p[0] = fp()", arr[0] * 10 + brr[0], 50);
  q = &st; st.a[1] = other.a[1] = 0; q->a[1] = fq(); want("q->a[1] = fq()", st.a[1] * 10 + other.a[1], 40);
  ix = 0; arr[0] = arr[2] = 1; arr[ix] += fi(); want("arr[ix] += fi()", arr[0] * 100 + arr[2], 110);
  g = 1; g += fg(); want("g += fg()", g, 103);
  g = 1; g -= fg(); want("g -= fg()", g, 97);
  g = 1; g *= fg(); want("g *= fg()", g, 300);
  return bad;
}
