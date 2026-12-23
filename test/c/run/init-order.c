/* ci-run verdict: exit 0. An initializer list's values are evaluated in the order of their subobjects' places, however its designators
   name them, as gcc 15.2 does at every -O (C23 6.7.11p23 leaves the order open): members, elements, a path's rest, elided braces,
   bit-fields, unions, nameless members, a range's value once at its first element, a read before or after a store. Checks itself. */
struct p { int x, y; };
struct n { int h; struct p q; int t; };
struct b { unsigned a : 3, b : 4, c : 25; int d; };
struct a { int k; struct { int u, v; }; int z; };
union u { int i; struct p p; };

static int trace, z;
static int f(int n) { trace = trace * 10 + n; return n; }
static struct p g(int n) { trace = trace * 10 + n; return (struct p){n, n + 1}; }
static struct n ret(void) { return (struct n){.t = f(1), .q = g(2), .h = f(3)}; }
static int same(const void *v, const int *want, int n) {
  const int *a = v;
  for (int i = 0; i < n; i++) if (a[i] != want[i]) return 0;
  return 1;
}
#define E(...) {__VA_ARGS__}
#define T(type, init, order, ...) do { \
    static const int want[] = {__VA_ARGS__}; \
    trace = 0; type a = init; if (trace != (order) || !same(&a, want, sizeof want / sizeof(int))) return __LINE__; \
    trace = 0; type *b = &(type)init; if (trace != (order) || !same(b, want, sizeof want / sizeof(int))) return __LINE__; \
  } while (0)
typedef int i3[3], i4[4], i5[5], i6[6];
typedef union u u2[2];
typedef struct p p3[3];

static int run(void) {
  T(struct n, E(.t = f(1), .q = g(2), .h = f(3)), 321, 3, 2, 3, 1);
  T(struct n, E(.t = f(1), .h = f(2), .q.y = f(3), .q.x = f(4)), 2431, 2, 4, 3, 1);
  T(struct n, E(.q = {.y = f(1), .x = f(2)}, f(3), .h = f(4)), 4213, 4, 2, 1, 3);
  T(struct n, E(.q = f(1), f(2), .h = f(3)), 312, 3, 1, 2, 0);
  T(i5, E([3] = f(1), f(2), [0] = f(3), f(4)), 3412, 3, 4, 0, 1, 2);
  T(struct b, E(.d = f(1), .c = f(2), .a = f(3), .b = f(4)), 3421, 3 | 4 << 3 | 2 << 7, 1);
  T(u2, E([1].p = {f(1), f(2)}, [0].p = {f(3)}), 312, 3, 0, 1, 2);
  T(struct a, E(.z = f(1), .v = f(2), .u = f(3), .k = f(4)), 4321, 4, 3, 2, 1);
  T(i4, E([2 ... 3] = f(1), [0 ... 1] = f(2)), 21, 2, 2, 1, 1);
  T(i6, E([1 ... 4] = f(1), [2] = f(2), [0] = f(3), [5] = f(4)), 3124, 3, 1, 2, 1, 1, 4);
  T(p3, E([2] = g(1), [0 ... 1] = {.y = f(2), .x = f(3)}), 321, 3, 2, 3, 2, 1, 2);
  T(i4, E([3] = f(1) ? f(2) : f(3), [1] = f(4) && f(5), [0] = (f(6), f(7))), 674512, 7, 1, 0, 2);
  struct n r = ret(), s;
  if (r.h != 3 || r.q.x != 2 || r.t != 1) return __LINE__;
  static struct { int n; char s[]; } x = {.s = "abc", .n = 3};   /* a flexible array's string stands, a member before it given after */
  if (x.n != 3 || x.s[0] != 'a' || x.s[2] != 'c' || x.s[3]) return __LINE__;
  trace = 0; s = (struct n){.t = f(1), .q = g(3), .h = f(2)};
  if (trace != 231 || s.q.y != 4) return __LINE__;
  z = 1; int a[3] = {[2] = z, [1] = (z = 4), [0] = z};
  if (a[0] != 1 || a[1] != 4 || a[2] != 4) return __LINE__;
  int y = 1, c[3] = {[2] = y++, [0] = y++, [1] = y++};
  if (c[0] != 1 || c[1] != 2 || c[2] != 3) return __LINE__;
  struct p v = {8, 9}; struct n w = {.t = f(1), .q = v, .h = (v.x = f(2))};
  if (w.h != 2 || w.q.x != 2 || w.q.y != 9) return __LINE__;
  return 0;
}
int main(void) { return run(); }
