/* K2's c2r, GNU's nested functions (arbace.kernel.c2r's nested-frames; doc/core/SPEC.md §15.3; queue 753): a nested function
   is a function of the module; an object of its enclosing function it names is a static mut of the module, set where C
   initializes it, since its owner is never active twice (no path of the call graph back to it). Each shape: a local written by
   a nested function whose address is called through a pointer (torture-execute's 20000822-1), a local initialized again on
   each pass of a loop, a parameter, a struct and an array, two levels of nesting (the inner naming the outer's owner's
   object), a nested function as qsort's comparator counting its calls (a callback through musl), a nested function with no
   capture, a block-scope static of a nested function, and a nested function's computed goto through its owner's label
   pointer (pr71494's shape: the label its own state). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>

struct pt { int x, y; };

static int call(int (*fn)(int *), int *p) { return (*fn)(p); }

/* 20000822-1: i written by f2, read by its owner, its address the argument */
static int escape(void) {
  int i = 0;
  int f2(int *p) { i = 1; return *p + 1; }
  return call(f2, &i);
}

/* a local of a loop's body, initialized on every pass: the static set each time */
static int loop(int n) {
  int sum = 0;
  for (int k = 0; k < n; k++) {
    int base = k * 10;
    int add(int d) { return base + d; }
    sum += add(k);
  }
  return sum;
}

/* a parameter named by a nested function: the static set at the head from the Rust parameter */
static int param(int a, int b) {
  int mul(int x) { return x * a + b; }
  a += 1;
  return mul(3) + mul(4);
}

/* a struct and an array, written through members and indices by the nested function */
static int aggr(void) {
  struct pt p = {1, 2};
  int v[4] = {5, 6, 7, 8};
  void bump(int k) { p.x += k; p.y *= k; v[k & 3] += p.x; }
  bump(2);
  bump(3);
  return p.x * 1000 + p.y * 100 + v[2] + v[3];
}

/* two levels: inner names outer's local and its owner's */
static int deep(int n) {
  int total = 0;
  int outer(int m) {
    int scale = m + 1;
    int inner(int q) { total += q * scale; return total; }
    inner(m);
    return inner(1);
  }
  outer(n);
  return outer(n + 1) + total;
}

/* qsort's comparator: musl calls it back, counting in its owner's local */
static int sorted(void) {
  int calls = 0;
  int a[6] = {5, 3, 9, 1, 7, 2};
  int cmp(const void *x, const void *y) {
    calls++;
    return *(const int *) x - *(const int *) y;
  }
  qsort(a, 6, sizeof a[0], cmp);
  printf("sorted %d %d %d %d %d %d", a[0], a[1], a[2], a[3], a[4], a[5]);
  return calls > 0;
}

/* no capture, and a block-scope static of a nested function */
static int counter(void) {
  int twice(int x) { return 2 * x; }
  int tick(void) { static int t; return ++t; }
  tick();
  tick();
  return twice(tick());
}

/* pr71494's shape: a nested function's computed goto through its owner's label pointer, its own label */
static int labels(void) {
  void *label = &&out;
  int i = 0;
  void test(void) {
    label = &&out2;
    goto *label;
  out2:;
    i++;
  }
  goto *label;
out:
  i += 2;
  test();
  return i;
}

int main(void) {
  printf("escape %d\n", escape());
  printf("loop %d %d\n", loop(4), loop(0));
  printf("param %d\n", param(2, 5));
  printf("aggr %d\n", aggr());
  printf("deep %d\n", deep(2));
  printf(" %d\n", sorted());
  printf("counter %d\n", counter());
  printf("labels %d\n", labels());
  return 0;
}
