// cpp-checker-share-1224: a member of a volatile object is volatile, [expr.ref]/7.2: f(s.k) had chosen f(int &)
extern "C" int printf(const char *, ...);
int f(int &) { return 1; }
int f(volatile int &) { return 2; }
int f(const volatile int &) { return 3; }
struct S { int k; mutable int m; int a[2]; int g() volatile { return f(k); } int h() volatile { return f(this->k); } int c() const volatile { return f(k) * 10 + f(m); } };
int main() {
  volatile S s{}; volatile S *p = &s; const volatile S c{}; S n{};
  printf("%d %d %d %d %d\n", f(s.k), f(p->k), s.g(), s.h(), f(n.k));
  printf("%d %d %d %d\n", c.c(), f(c.m), f(s.a[1]), n.c());
}
