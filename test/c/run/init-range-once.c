/* ci-run verdict: exit 0. A range designator's value is evaluated once and copied to each element (gcc's manual): a scalar, a
   call, a structure, a braced list, a bit-field, a wide value, an outer and an inner range, a path through the range, what a
   later designator leaves of it. Before c-left-3-1223 ci evaluated it once an element. Checks itself. */
struct p { int x, y; };
struct n { int h; struct p q; int t; };
struct bf { unsigned a : 3, b : 5; int c; };

static int calls;
static int f(int n) { calls++; return n; }
static struct p g(int n) { calls++; return (struct p){n, n + 1}; }

static int same(const void *v, const int *want, int n) {
  const int *a = v;
  for (int i = 0; i < n; i++) if (a[i] != want[i]) return 0;
  return 1;
}
#define WANT(v, c, ...) (calls == (c) && (calls = 0, same(&(v), (const int[]){__VA_ARGS__}, sizeof(int[]){__VA_ARGS__} / sizeof(int))))

int main(void) {
  int k = 7;
  int r1[3] = {[0 ... 2] = k++};
  if (k != 8 || !WANT(r1, 0, 7, 7, 7)) return 1;
  int r2[3] = {[0 ... 2] = f(9), [1] = 4};
  if (!WANT(r2, 1, 9, 4, 9)) return 2;
  struct p r3[2] = {[0 ... 1] = {k++, 1}};
  if (k != 9 || !WANT(r3, 0, 8, 1, 8, 1)) return 3;
  struct p r4[2] = {[0 ... 1] = g(1)};
  if (!WANT(r4, 1, 1, 2, 1, 2)) return 4;
  struct p r5[2] = {[0 ... 1].y = f(1)};
  if (!WANT(r5, 1, 0, 1, 0, 1)) return 5;
  struct p r6[2] = {[0 ... 1] = f(1), f(2)};
  if (!WANT(r6, 2, 1, 0, 1, 2)) return 6;
  int r7[2][3] = {[0 ... 1][0 ... 1] = f(1)};
  if (!WANT(r7, 1, 1, 1, 0, 1, 1, 0)) return 7;
  struct n r8[2] = {[0 ... 1].q = {f(1), f(2)}, [1].h = 3};
  if (!WANT(r8, 2, 0, 1, 2, 0, 3, 1, 2, 0)) return 8;
  struct bf r9[2] = {[0 ... 1] = {f(3), f(9), 5}};
  if (calls != 2 || r9[0].a != 3 || r9[1].a != 3 || r9[0].b != 9 || r9[1].b != 9 || r9[1].c != 5) return 9;
  calls = 0;
  struct bf r10[2] = {[0 ... 1].b = f(35)};
  if (calls != 1 || r10[0].b != 3 || r10[1].b != 3 || r10[1].a) return 10;
  calls = 0;
  long double r11[2] = {[0 ... 1] = f(3)};
  double r12[2] = {[0 ... 1] = f(3) + .5};
  _Complex double r13[2] = {[0 ... 1] = f(3) + 1.0i};
  if (calls != 3 || r11[0] != 3 || r11[1] != 3 || r12[0] != 3.5 || r12[1] != 3.5 || r13[0] != 3 + 1.0i || r13[1] != r13[0]) return 11;
  calls = 0;
  int r14[3] = {5, [1 ... 2] = r14[0] + 1};
  if (!WANT(r14, 0, 5, 6, 6)) return 12;
  int *lit = (int[4]){[1 ... 3] = f(2)};
  if (!WANT(*lit, 1, 0, 2, 2, 2)) return 13;
  /* no element of it left: not evaluated */
  int r15[3] = {[0 ... 2] = f(1), [0 ... 2] = f(2)};
  if (!WANT(r15, 1, 2, 2, 2)) return 14;
  /* a constant list is copied: a later designator overrides its part alone */
  struct p r16[3] = {[0 ... 2] = {5, 2}, [1].y = 9};
  if (!WANT(r16, 0, 5, 2, 5, 9, 5, 2)) return 15;
  /* another is one value, which a part written later overrides whole (gcc's; the rest is zero) */
  struct p r17[3] = {[0 ... 2] = {f(1), 2}, [1].y = 9};
  if (!WANT(r17, 1, 1, 2, 0, 9, 1, 2)) return 16;
  return 0;
}
