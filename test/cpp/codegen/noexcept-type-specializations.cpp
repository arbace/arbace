// noexcept is part of a function type (C++17, [except.spec]/1 with [dcl.fct]/1): a template's specializations for a pointer to
// noexcept function and for a plain one are two, whichever is made first; deduction through auto, decltype, a conditional of
// two noexcept pointers, an array, member pointers, a function and a lambda's conversion. By [except.spec]/6 and
// [expr.unary.noexcept]: 1 0 1 1 1 1 1 0 | 1 1 || 1 0 | 0 1
#include <cstdio>
void fx() noexcept {}
void gx() {}
void (*fp)() noexcept = fx;
void (*fp2)() noexcept = fx;
void (*gp)() = gx;
template <class F> int t(F f) { return (int)noexcept(f()); }
template <class F> int u(F f) { return (int)noexcept(f()); }
struct S { void f() noexcept {} void g() {} };
int main() {
  auto p = fp;
  decltype(fp) dp = fx;
  bool b = true;
  void (*arr[2])() noexcept = {fx, fx};
  S s;
  void (S::*pm)() noexcept = &S::f;
  void (S::*pg)() = &S::g;
  std::printf("%d %d %d %d %d %d %d %d | %d %d", t(fp), t(gp), (int)noexcept(p()), (int)noexcept(dp()), (int)noexcept((b ? fp : fp2)()), (int)noexcept(arr[0]()),
              (int)noexcept((s.*pm)()), (int)noexcept((s.*pg)()), t(fx), t(+[]() noexcept {}));
  int u1 = u(gp), u2 = u(fp);
  std::printf(" || %d %d | %d %d\n", t(fp), t(gp), u1, u2);
}
