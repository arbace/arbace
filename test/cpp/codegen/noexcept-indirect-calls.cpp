// a call through a pointer or a reference to a function is non-throwing exactly when the function type it reaches is noexcept
// (review N2b): through a pointer, an alias, a typedef'd function type, a dereference, a reference, a parameter and a lambda's
// conversion; a pointer to a throwing one potentially-throwing; and in lambda-declarators. By the standard: 1 1 1 1 1 0 | 1 1 | 1 0
#include <cstdio>
void fx() noexcept {}
void gx() {}
void (*fp)() noexcept = fx;
using NP = void (*)() noexcept;
NP np = fx;
typedef void NF() noexcept;
NF *nfp = fx;
void (&fr)() noexcept = fx;
void (*gp)() = gx;
int run(void (*p)() noexcept) { return noexcept(p()); }
int main() {
  auto lp = +[]() noexcept {};
  auto l1 = []() noexcept(noexcept(np())) {};
  auto l2 = []() noexcept(noexcept(gp())) {};
  std::printf("%d %d %d %d %d %d | %d %d | %d %d\n", (int)noexcept(fp()), (int)noexcept(np()), (int)noexcept(nfp()), (int)noexcept((*fp)()),
              (int)noexcept(fr()), (int)noexcept(gp()), run(fx), (int)noexcept(lp()), (int)noexcept(l1()), (int)noexcept(l2()));
}
