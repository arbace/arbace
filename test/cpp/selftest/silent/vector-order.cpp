// va-closures-1225: the left operand of a shift of one of GNU's vectors is evaluated before the right one, [expr.shift]/4 (it was read after: 800 for
// 4); a vector value-initialized, which was refused; a scalar that is a constant's minus beside lanes of a char. g++ 15.2's output, clang++ 23's too.
extern "C" int printf(const char *, ...);
typedef int v4si __attribute__((vector_size(16)));
typedef signed char v16qi __attribute__((vector_size(16)));
alignas(16) static char room[16] = {1, 2, 3, 4, 5};
void *operator new(__SIZE_TYPE__) { return room; }
static v4si v;
static int s;
static void p(const char *n, v4si a) { printf("%s %d %d %d %d\n", n, a[0], a[1], a[2], a[3]); }
static int g() { v = v4si{200, 200, 200, 200}; s = 1; return 2; }
static v4si gv() { g(); return v4si{1, 1, 1, 1}; }
static void reset() { v = v4si{16, 32, 48, 64}; s = 5; }
struct S { v4si m; int k; S() : m(), k(3) {} int g() { m += 100; return 1; } };
template <class T> T zero() { return T(); }
int main() {
  reset(); p("v>>g", v >> g()); reset(); p("v<<gv", v << gv()); reset(); p("s<<gv", s << gv());
  reset(); v4si &r = v; p("r>>gv", r >> gv()); reset(); v4si *q = &v; p("*q<<g", *q << g());
  reset(); v <<= g(); p("v<<=g", v); reset(); v = v >> g(); p("v=v>>g", v);
  S x; p("m()", x.m); x.m = v4si{4, 8, 12, 16}; p("x.m<<x.g", x.m << x.g());
  int i = 1; v4si l = {1, 2, 3, 4}; p("i++", l << i++); p("++i", v4si{1, 1, 1, 1} << (++i, i));
  v4si *n = new v4si(); p("()", v4si()); p("T()", zero<v4si>()); p("new", *n);
  v16qi b = {1, 2, -128}; b = b + -1; printf("%d %d %d %d\n", b[0], b[1], b[2], b[3]);
}
