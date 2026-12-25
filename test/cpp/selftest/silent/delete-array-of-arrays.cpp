// cpp-adl-off-1225: at run time, delete[] of an array of arrays destroys every element, last first ([expr.delete]/6; a32a's reading): it ran no destructor; the cookie holds the count of the class objects (Itanium §2.7)
extern "C" int printf(const char *, ...); extern "C" void *malloc(unsigned long); extern "C" void free(void *);
int next, live; long log_; struct E { int i; E() : i(++next) { live++; } E(int i) : i(i) { live++; } ~E() { log_ = log_ * 10 + i; live--; } }; struct W { E a[2]; }; struct P { int x; };
struct alignas(16) A { int i = ++next; ~A() { log_ = log_ * 10 + i; } };
struct S { static inline unsigned long got, freed; int x; void *operator new[](unsigned long n) { got = n; return malloc(n); } void operator delete[](void *p, unsigned long n) { freed = n; free(p); } };
struct Z { static inline unsigned long got, freed; int x; ~Z() { log_++; } void *operator new[](unsigned long n) { got = n; return malloc(n); } void operator delete[](void *p, unsigned long n) { freed = n; free(p); } };
using T = E[3]; using U = E[2][2]; template <class T> long cookie(T *p) { return ((long *)p)[-1]; }
void show(const char *n, long c) { printf("%s %ld %ld %d\n", n, c, log_, live); log_ = 0; next = 0; }
template <class T> void gen(const char *n, int k) { auto p = new T[k]; long c = cookie(p); delete[] p; show(n, c); }
int main() {
  { auto p = new E[2][2]{{{1}, {2}}, {{3}, {4}}}; long c = cookie(p); delete[] p; show("lists", c); }
  { auto p = new E[2][3]; long c = cookie(p); delete[] p; show("default", c); }
  { auto p = new T; long c = cookie(p); delete[] p; show("typedef", c); }
  { int n = 2; auto p = new T[n]; long c = cookie(p); delete[] p; show("typedef[n]", c); }
  { auto p = new E[2][2][2]; long c = cookie(p); delete[] p; show("three", c); }
  { auto p = new U; long c = cookie(p); delete[] p; show("typedef of two", c); }
  { auto p = new W[2][2]; long c = cookie(p); delete[] p; show("member", c); }
  { auto p = new A[2][2]; long c = cookie(p); delete[] p; show("aligned", c); }
  { auto p = new E[1][4]{{1, 2}}; long c = cookie(p); delete[] p; show("fewer", c); }
  { int n = 0; auto p = new E[n][2]; long c = cookie(p); delete[] p; show("none", c); }
  { const E(*p)[2] = new const E[2][2]; long c = cookie(p); delete[] p; show("const", c); }
  gen<E>("template", 3); gen<E[2]>("template of an array", 2);
  { auto p = new S[2][3]; long c = cookie(p); delete[] p; printf("%lu %lu ", S::got, S::freed); show("sized", c); }
  { auto p = new Z[2][3]; long c = cookie(p); delete[] p; printf("%lu %lu ", Z::got, Z::freed); show("sized, destructor", c); }
  { auto p = new P[2][3]; p[1][2].x = 7; int x = p[1][2].x; delete[] p; show("trivial", x); }
}
