/* GNU's nested functions called through their addresses while several activations of their parent live (doc/core/SPEC.md §14.15,
   CR4b-Q35): each address calls the closure of the activation that took it, as gcc's trampoline. The judge is gcc 15.2 -O0's
   output, cgo-nested-live.gcc, not ci's run alone. The raiser's faults nested-stale and nested-keep break it. */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

typedef int (*thunk)(void);

/* the review's program: the inner activation calls the outer one's */
static int live(int d, thunk up) {
  int mine = d + 1;
  int get(void) { return mine; }
  if (d == 0) { thunk own = get; return up() * 10 + own(); }
  return live(d - 1, get);
}

/* Knuth's man or boy test */
static int man(int k, thunk x1, thunk x2, thunk x3, thunk x4, thunk x5) {
  int b(void) { k--; return man(k, b, x1, x2, x3, x4); }
  return k <= 0 ? x4() + x5() : b();
}
static int one(void) { return 1; }
static int minus(void) { return -1; }
static int zero(void) { return 0; }

/* two takings in one activation are one address, two functions' two, two activations' two */
static int same(int d, thunk up) {
  int n = d;
  int f(void) { return n; }
  int g(void) { return n + 1; }
  thunk a = f, b = &f, c = g;
  int (*again(void))(void) { return f; }
  int r = (a == b) * 8 + (a == c) * 4 + (a == up) * 2 + (again() == a);
  if (d) return r * 100 + same(d - 1, a);
  return r;
}

/* an address kept across a sibling's call, which takes and calls another activation's */
static int kept(int d, thunk *slot) {
  int mine = 100 * d;
  int get(void) { return mine++; }
  int sibling(int k) {
    thunk inner = zero;
    if (!k) return 0;
    int r = kept(k - 1, &inner);
    return r + inner() + get();
  }
  *slot = get;
  thunk mineget = get;
  if (d == 0) { *slot = zero; return 1; }
  int r = sibling(d);
  r = r * 3 + mineget();
  *slot = zero;
  return r;
}

/* a direct call whose argument runs another activation of the same function */
static int args(int d) {
  int mine = d + 1;
  int add(int x) { return x * 10 + mine; }
  return add(d ? args(d - 1) : 0);
}

/* a struct returned, a wide and a floating argument, through the address, two activations live */
struct trio { int a, b, c; };
static struct trio build(int d, struct trio (*up)(double, __int128, struct trio)) {
  int mine = d + 5;
  struct trio make(double x, __int128 w, struct trio t) {
    struct trio r = {mine + (int)x, (int)(w >> 64) + t.b, t.c * mine};
    return r;
  }
  struct trio t = {1, 2, 3};
  if (d == 0) { struct trio p = up(2.5, (__int128)7 << 64, t); return make(1.5, 0, p); }
  return build(d - 1, make);
}

/* longjmp out of an activation called back through an address: the outer one's still calls */
static jmp_buf out;
static int leave(int d, thunk up) {
  int mine = d * 7;
  int get(void) { return mine + (up ? up() : 0); }
  if (d == 0) longjmp(out, get());
  return leave(d - 1, get);
}
static int longjumps(void) {
  int sum = 0, base = 1000;
  int own(void) { return base + sum; }
  thunk f = own;
  for (volatile int i = 1; i < 5; i++) {
    int r = setjmp(out);
    if (r == 0) leave(i, f);
    else sum += r;
  }
  return f();
}

/* deeper: the address of an enclosing function's function, taken two levels in */
static int deep(int d, thunk up) {
  int mine = d + 2;
  int get(void) { return mine; }
  thunk pick(int k) {
    thunk inner(void) { return k ? get : up; }
    return inner();
  }
  if (d == 0) return pick(1)() * 10 + pick(0)();
  return deep(d - 1, pick(1));
}

/* qsort's comparison, sorting again within a comparison */
static int sorts;
static int order(int depth, int sign) {
  int v[4] = {3, 1, 4, 2}, seen = 0;
  int cmp(const void *a, const void *b) {
    if (depth && !seen) { seen = 1; int r = order(depth - 1, -sign); sorts = sorts * 10000 + r; }
    return sign * (*(const int *)a - *(const int *)b);
  }
  qsort(v, 4, sizeof *v, cmp);
  return v[0] * 1000 + v[1] * 100 + v[2] * 10 + v[3];
}

/* many activations, one after another and all live */
static int many(int n, thunk up) {
  int get(void) { return n; }
  if (n == 0) return up();
  int r = many(n - 1, n & 1 ? get : up);
  return r + (get() & 1);
}

/* an address given back when its activation ends, by a return, a goto out or a longjmp: the next activation's is the same (the
   review's control; the addresses compared, never called) */
static jmp_buf back;
static thunk ended(int how) {
  __label__ out;
  static thunk last;
  int m = how;
  int f(void) { m++; if (how == 1) goto out; if (how == 2) longjmp(back, 1); return m; }
  last = f;
  if (how) last();
out:
  return last;
}
static thunk jumped(int n) {
  static thunk last;
  int f(void) { return n; }
  last = f;
  if (setjmp(back) == 0) ended(2);
  return last;
}

int main(void) {
  printf("live %d %d\n", live(1, 0), live(4, 0));
  for (int k = 0; k <= 10; k++) printf(" %d", man(k, one, minus, minus, one, zero));
  thunk s;
  printf("\nsame %d\nkept %d\n", same(2, 0), kept(4, &s));
  printf("args %d\n", args(4));
  struct trio t = build(2, 0);
  printf("build %d %d %d\n", t.a, t.b, t.c);
  printf("longjumps %d\n", longjumps());
  printf("deep %d\n", deep(3, one));
  printf("order %d", order(2, 1));
  printf(" %d\n", sorts);
  printf("many %d\n", many(3000, zero));
  for (int i = 0, r = 0; i < 3; i++) { r += many(100, zero); if (i == 2) printf("again %d\n", r); }
  { thunk a = ended(0), b = ended(0), c = ended(1), d = ended(0); int n = 0;
    for (int i = 0; i < 100000; i++) n += ended(i & 1) == a;
    printf("ended %d %d %d %d %d\n", a == b, b == c, c == d, jumped(1) == jumped(2), n); }
  return 0;
}
