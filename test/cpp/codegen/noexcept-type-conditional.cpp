// a noexcept function pointer converted to a plain one ([conv.fctptr]) and a conditional's composite pointer type, noexcept only
// when both operands' is ([expr.cond]/7 with [expr.type]/4); a plain type declared first. By [except.spec]/6:
// 0 0 0 0 0 0 0 | 0 1 | 1
#include <cstdio>
void (*pl0)() = nullptr;
void fx() noexcept {}
void gx() {}
void (*fp)() noexcept = fx;
void (*fp2)() noexcept = fx;
using P = void (*)();
P q = fp;
void (*r)() = fx;
void (*gp)() = gx;
template <class F> int t(F f) { return (int)noexcept(f()); }
int main() {
  bool b = true;
  auto z = b ? fp : gp;
  decltype(gp) dg = fx;
  auto w = b ? fp : fp2;
  std::printf("%d %d %d %d %d %d %d | %d %d | %d\n", (int)noexcept(q()), (int)noexcept(r()), t<void (*)()>(fp), (int)noexcept((b ? fp : gp)()), (int)noexcept(z()),
              (int)noexcept(dg()), t(gp), (int)noexcept(pl0()), (int)noexcept(fp()), (int)noexcept(w()));
}
