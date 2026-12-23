/* An initializer list's values, each evaluated once (doc/core/SPEC.md §15.7), a fixture of cgo and c2r: a range's value stands in several
   elements, and is read once, before another element's effect (cgo and c2r read it again at each: 1 5 5 for 1 5 1); a variable that only
   a value written over names is no unused variable to Go. The values, and the calls' order, are gcc 15's. Fault: range-reread.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct p { int x, y; }; struct arr { int a[3]; int z; };
static int f(int n) { printf("<%d>", n); return n; }
static struct p *add(struct p *p, int d) { p->x += d; return p; }
static int bump(int *p) { *p += 1; printf("<b%d>", *p); return *p; }
static void three(const char *s, const int *a) { printf("%s: %d %d %d\n", s, a[0], a[1], a[2]); }

static void plain(void) { int x = 1, a[3] = {[0 ... 2] = x, [1] = (x = 5)}; three("plain", a); }
static void before(void) { int x = 1, a[3] = {[1 ... 2] = x, [0] = (x = 5)}; three("before", a); }
static void listed(void) { int x = 1; struct p a[3] = {[0 ... 2] = {x, 2}, [1].y = (x = 7)}; printf("listed: %d %d %d %d %d %d\n", a[0].x, a[0].y, a[1].x, a[1].y, a[2].x, a[2].y); }
static void whole(void) { struct p v = {1, 2}, a[3] = {[0 ... 2] = v, [1] = *add(&v, 5)}; printf("whole: %d %d %d\n", a[0].x, a[1].x, a[2].x); }
static void paths(void) { int x = 1, a[2][3] = {[0 ... 1][1 ... 2] = x, [1][0] = bump(&x)}; three("paths", a[0]); three("", a[1]); }
static void member(void) { int x = 1; struct arr a[2] = {[0 ... 1].a[0] = x, [0 ... 1].z = 5, [0].z = bump(&x)}; printf("%d %d %d %d\n", a[0].a[0], a[0].z, a[1].a[0], a[1].z); }
static void element(void) { int b[2] = {1, 2}, a[3] = {[0 ... 2] = b[0], [1] = bump(b)}; three("element", a); }
static void object(void) { static int s = 1; int a[3] = {[0 ... 2] = s, [1] = (s = 6)}; three("object", a); }
static void call(void) { int a[4] = {f(1), [2 ... 3] = f(3), [1] = f(2)}; three("call", a + 1); }
static void two(void) { int x = 1; struct p a[2] = {[0 ... 1] = {f(x), x++}}; printf("two: %d %d %d %d %d\n", a[0].x, a[0].y, a[1].x, a[1].y, x); }
static void apart(void) { int x = 2, a[3] = {[0 ... 1] = x * 3, f(4)}; three("apart", a); }

static void unread(void) {
  int k = 3, m = 4, n = 5;
  struct p a = {.x = ({ int z = k; f(z); z; }), .x = 2, .y = f(1) ? f(m) : 2, .y = 1};
  struct { struct p *q; int z; } b = {.q = &(struct p){f(n), 1}, .z = 2, .q = &(struct p){f(4), 5}};
  printf("unread: %d %d %d\n", a.x, a.y, b.q->x);
}

int main(void) {
  plain(); before(); listed(); whole(); paths(); member(); element(); object(); call(); two(); apart(); unread();
  return 0;
}
