/* GNU vectors taken plain (doc/core/SPEC.md §14.13, CR4b-Q26; queue task 863), a program of bin/core-kernel cgo-sample: each
   run must equal ci's. A vector is a Go array of its lanes, its operators loops over them, a scalar operand every lane's; a
   comparison's lanes are 0 or -1; a cast keeps the bits; a lane is read and written by its index. Left to cf2g before 863 ("a
   GNU vector value", "an aggregate read whole" through a pointer, "the size of :vector"). The raiser's fault vec-lane (an
   operator's loop leaves the last lane out) breaks it (cgo-controls). */
#include <stdio.h>

typedef int v4si __attribute__((vector_size(16)));
typedef unsigned v4su __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef unsigned char v8qu __attribute__((vector_size(8)));
typedef float v4sf __attribute__((vector_size(16)));
typedef double v2df __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef int v2si __attribute__((vector_size(8)));

struct V { int k; v4si v; };
union L { v4si v; int i[4]; };

v4si ga = {1, -2, 3, -4}, gb = {10, 20, 30, 40};
v4si gr;

static int fold(v4si v) { int s = 0, i; for (i = 0; i < 4; i++) s = s * 31 + v[i]; return s; }

static v4si arith(v4si a, v4si b) { return (a + b) * 3 - (a & b) + (a ^ -b) + ~a; }
static v4si divide(v4si a, v4si b) { return b / a + b % 7; }
static v4si shifts(v4si a, v4si n) { return (a << n) + (a >> 1) + (v4si)((v4su)a >> 28); }
static v4si compare(v4si a, v4si b) { return (a < b) + (a == 3) * 2 + (a > -b); }

/* through pointers, narrow lanes that wrap */
static void halves(v8hi *x, v8hi *y) { *x = *y * 1000 + 7; }
static int bytes(v8qu a) { a += 250; a[7] = 9; return a[0] + a[3] * 3 + a[7] * 5; }

static int floats(v4sf f, v2df d) {
  v4sf g = f * 2.0f - f / 4;
  v4si m = f > 1.5f;
  d = -d + 1.5;
  return (int)(g[0] * 8) + (int)(g[3] * 8) + fold(m) + (int)(d[1] * 100);
}

/* casts keep the bits: to other lanes, to a scalar and back */
static int casts(v4si a) {
  v8hi h = (v8hi)a;
  v2di w = (v2di)a;
  v4si back = (v4si)w;
  v2si half = (v2si)0x700000005LL;
  long long one = (long long)half;
  return h[1] * 3 + h[2] + (int)(w[1] >> 32) + fold(back) + half[1] * 11 + (int)(one >> 33);
}

/* lanes by index, a global written, compound assignments, a vector in a struct and a union */
static int lanes(int i) {
  v4si t = ga;
  struct V s = {i, {5, 6, 7}};
  union L u;
  t[i] = 50;
  t[i + 1] += t[i] * 2;
  gr = t;
  gr[0]--;
  t -= gb;
  s.v[3] = i;
  s.v *= 2;
  u.v = s.v + gr;
  return fold(t) + fold(s.v) + u.i[0] + u.i[3] * 3 + fold(gr);
}

static int shuffled(v4si a, v4si b) {
  v4si m = {3, 0, 5, 2};
  return fold(__builtin_shuffle(a, m)) + fold(__builtin_shuffle(a, b, m)) + fold(__builtin_shufflevector(a, b, 7, 1, 4, 2));
}

static int picked(int k) { return fold(k ? ga : gb) + fold((v4si){k, 1}); }

int main(void) {
  v8hi x, y = {1, 2, 3, 40, 50, 60, 70, -80};
  v4sf f = {1.0f, 2.5f, -3.0f, 4.25f};
  halves(&x, &y);
  printf("%d %d %d %d\n", fold(arith(ga, gb)), fold(divide(ga, gb)), fold(shifts(gb, (v4si){1, 2, 3, 4})), fold(compare(ga, gb)));
  printf("%d %d %d %d\n", x[3], x[7], bytes((v8qu){1, 2, 3, 10, 5}), floats(f, (v2df){1, -2.25}));
  printf("%d %d %d %d\n", casts(ga), lanes(1), shuffled(ga, gb), picked(0) + picked(1));
  return 0;
}
