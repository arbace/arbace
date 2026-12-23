/* ci-run verdict: exit 0. An initializer a later one overrides is not evaluated, as gcc does it (C23 6.7.11p20 leaves it open):
   the same element, a part of a braced list, a union's other member, a bit-field, a braced list over its parts; a value given
   whole (a call's, an object's) that a later designator overrides in part goes whole, the rest zero. Locals and compound
   literals. Before c-left-3-1223 ci evaluated all but a whole value over a whole one of the same level. Checks itself. */
struct p { int x, y; };
struct n { int h; struct p q; int t; };
struct an { int h; struct { int b, c; }; int t; };
struct bf { unsigned a : 3, b : 5; int c; };
union u { int i; struct p s; long l; };
union anon { struct { int b, c; }; long l; };
struct hu { int h; union { int i; struct p s; }; int t; };
typedef union anon anon2[2];
typedef struct { int h; union { struct { int b, c; }; struct p s; long l; }; int t, pad; } hu2[2];
struct deep { struct n a[2]; int z; };
struct cs { char s[6]; int n; };

/* the calls made: a bit each */
static int calls;
static int f(int n) { calls |= 1 << n; return n; }
static struct p g(int n) { calls |= 1 << n; return (struct p){n, n + 1}; }
static struct n gn(int n) { calls |= 1 << n; return (struct n){n, {n + 1, n + 2}, n + 3}; }

static int same(const void *v, const int *want, int n) {
  const int *a = v;
  for (int i = 0; i < n; i++) if (a[i] != want[i]) return 0;
  return 1;
}
#define E(...) {__VA_ARGS__}
/* the object of type `type` made by `init`, a local and a compound literal: the calls `c` made and the ints wanted */
#define T(type, init, c, ...) do { \
    line = __LINE__; \
    static const int want[] = {__VA_ARGS__}; \
    calls = 0; \
    { type a = init; if (calls != (c) || !same(&a, want, sizeof want / sizeof(int))) return line; } \
    calls = 0; \
    { type *a = &(type)init; if (calls != (c) || !same(a, want, sizeof want / sizeof(int))) return line; } \
  } while (0)
#define B(n) (1 << (n))
typedef int i1[1], i3[3], m23[2][3];

static int run(void) {
  int line;
  struct p s = {1, 2};
  T(i1, E([0] = f(1), [0] = 2), 0, 2);
  T(i3, E(f(1), f(2), [0] = f(3)), B(2) | B(3), 3, 2, 0);
  T(struct n, E(.q = {f(1), f(2)}, .q.x = f(3)), B(2) | B(3), 0, 3, 2, 0);
  T(struct n, E(.q = {f(1), f(2)}, .q = g(3)), B(3), 0, 3, 4, 0);
  T(struct n, E(.q.x = f(3), .q = {4, 5}), 0, 0, 4, 5, 0);
  T(struct n, E(.q.x = f(3), .q = {.y = 5}), 0, 0, 0, 5, 0);
  T(struct n, E(.q.x = f(3), .q = s), 0, 0, 1, 2, 0);
  T(struct n, E(.q.x = f(3), .q.y = f(4), .q.x = 6), B(4), 0, 6, 4, 0);
  T(m23, E([0] = {f(1), f(2)}, [0][1] = f(3), f(4), f(5)), B(1) | B(3) | B(4) | B(5), 1, 3, 4, 5, 0, 0);
  T(struct an, E(1, {f(2), 3}, .b = f(7)), B(7), 1, 7, 3, 0);
  T(struct bf, E(.a = f(1), .b = f(2), .a = 3), B(2), 3 | 2 << 3, 0);
  T(struct bf, E(f(1), f(2), f(3), .b = f(4), f(5)), B(1) | B(4) | B(5), 1 | 4 << 3, 5);
  T(struct bf, E(.b = f(1), .a = 3, .c = 4), B(1), 3 | 1 << 3, 4);
  /* a union's other member, and the same one's part */
  T(union anon, E(.l = f(1), .b = 2), 0, 2, 0);
  T(union u, E(.l = f(1), .s.x = 2), 0, 2, 0);
  T(union u, E(.s = {f(1), f(2)}, .s.x = 3), B(2), 3, 2);
  T(union u, E(.i = f(3), .s = {1}), 0, 1, 0);
  T(struct hu, E(1, {f(3)}, .s.y = 2, 5), 0, 1, 0, 2, 5);
  T(struct hu, E(.s.x = f(3), .s.y = f(4), .i = 5), 0, 0, 5);
  /* a value given whole, a part of it overridden */
  T(struct n, E(.q = g(1), .q.x = 5), 0, 0, 5, 0, 0);
  T(struct n, E(.q = s, .q.x = 5), 0, 0, 5, 0, 0);
  T(struct n, E(.q = (struct p)E(f(8), 9), .q.x = 5), 0, 0, 5, 0, 0);
  T(union u, E(.s = g(1), .s.x = 2), 0, 2, 0);
  T(struct deep, E(.a = {gn(1), gn(5)}, .a[1].q = {f(9)}), B(1) | B(9), 1, 2, 3, 4, 0, 9, 0, 0, 0);
  /* a union reached through a range's path: each element's zeroed when its member changes */
  T(anon2, E([0 ... 1].l = -1, [0 ... 1].b = 1), 0, 1, 0, 1, 0);
  T(hu2, E([0 ... 1].l = -1, [0 ... 1].s.y = 1), 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0);
  /* a static object: a compound literal's members stay, a constexpr object's value goes whole */
  {
    static struct n st = {.q = (struct p){1, 2}, .q.x = 5}, sr[2] = {[0 ... 1] = {1, (struct p){1, 2}, 3}, [1].t = 5};
    static constexpr struct p cq = {1, 2};
    static struct n sc = {.q = cq, .q.x = 5};
    line = __LINE__;
    if (!same(&st, (int[]){0, 5, 2, 0}, 4) || !same(sr, (int[]){1, 1, 2, 3, 1, 1, 2, 5}, 8) || !same(&sc, (int[]){0, 5, 0, 0}, 4)) return line;
  }
  /* a flexible array member's string stays when the member before it is written after it */
  {
    static struct { int n; char s[]; } fl = {.s = "abc", .n = 3};
    line = __LINE__;
    if (fl.n != 3 || fl.s[0] != 'a' || fl.s[2] != 'c' || fl.s[3]) return line;
  }
  /* a string's characters, and a member after them */
  line = __LINE__;
  struct cs a = {.s = "hello", .s[1] = 'u', .n = 3}, b = {.s = {f(1), f(2)}, .s = "yo"};
  calls &= ~(B(1) | B(9));
  if (a.s[0] != 'h' || a.s[1] != 'u' || a.s[4] != 'o' || a.n != 3 || calls || b.s[0] != 'y' || b.s[2]) return line;
  return 0;
}

int main(void) { return run() != 0; }
