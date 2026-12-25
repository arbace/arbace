// va-closures-1225: GNU's vectors: operators lane by lane, with a scalar, a comparison's 0 or -1, compound assignments, subscripts, a braced cast,
// and one thrown; each refused by name before. g++ 15.2's output, clang++ 23's too.
extern "C" int printf(const char *, ...);
typedef int v4si __attribute__((vector_size(16)));
typedef unsigned v4ui __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef double v4df __attribute__((vector_size(32)));
typedef long v2l __attribute__((vector_size(16)));
typedef signed char v16qi __attribute__((vector_size(16)));
typedef unsigned short v8hu __attribute__((vector_size(16)));
struct S { int k; v4si v; };
static int calls;
static v4si make(int n) { calls++; return v4si{n, n + 1, n + 2, n + 3}; }
static void p(const char *s, v4si v) { printf("%s %d %d %d %d\n", s, v[0], v[1], v[2], v[3]); }
template <class V> V dot(V a, V b) { return a * b + a; }
int main() {
  v4si a = {1, -2, 3, 40}, b = {5, 6, -7, 8}; const v4si c = {2, 2, 2, 2}; v4sf f = {1.5f, -2.5f, 3, 0.25f}, g = {1, 2, 3, 4};
  p("+", a + b); p("-", a - b); p("*", a * b); p("/", b / a); p("%", a % b); p("&", a & b); p("|", a | b); p("^", a ^ b); p("<<", b << c); p(">>", b >> 1);
  p("s", a + 10); p("s2", 100 - a); p("neg", -a); p("~", ~a); p("<", a < b); p("==", (a == v4si{1, 0, 3, 0})); p("f<", f < g); p("mk", make(1) + make(10)); p("calls", make(0) * calls);
  v4sf h = f * g + 0.5f; h /= 2; printf("%g %g %g %g\n", h[0], h[1], h[2], h[3]); h = -f; printf("%g %g\n", h[0], h[1]);
  v4df d = {1, 2, 3, 4}; d = d * 3 - d / 2; printf("%g %g %g %g\n", d[0], d[1], d[2], d[3]);
  v2l l = v2l{3, 4} + (v2l){10, 20}; l <<= 2; v2l dl = d[0] > 1 ? l : -l; printf("%ld %ld %ld\n", l[0], l[1], dl[1]);
  v16qi q = {100, 127, -128, 3}; q += q; q[3] = 77; printf("%d %d %d %d\n", q[0], q[1], q[2], q[3]);
  v8hu u = {65535, 1, 40000}; u = u * u; u >>= 1; printf("%d %d %d %d\n", u[0], u[1], u[2], u[3]);
  v4ui w = {1u << 31, 5}; w >>= 3; printf("%u %u\n", w[0], w[1]);
  int i = 0; v4si *vp = &a; vp[i++] += b; a[i++] = 9; a[i] -= 3; ++a[3]; a[0] *= 2; p("a", a); printf("%d %d\n", i, make(7)[2]);
  S s{1, a}; s.v ^= b; p("m", s.v); p("t", dot(a, b)); p("cc", c * c);
  long n = 0; for (int j = 0; j < 4; j++) n = n * 100 + (a < b)[j] + 1; printf("%ld %zu\n", n, sizeof(a < b));
}
