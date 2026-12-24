// noexcept in a function type's ABI (C++17; the Itanium C++ ABI's `Do`): two overloads that differ by it, a parameter's and a
// template argument's mangled name, a noexcept lambda's conversion, and a thrown pointer to noexcept function caught as a plain
// one ([except.handle]/3.3, the function pointer conversion). As g++ 15.2: nx, plain, then 1 0 1 0 1, then caught plain
#include <cstdio>
void fx() noexcept {}
void gx() {}
void (*fp)() noexcept = fx;
void (*gp)() = gx;
int run(void (*p)() noexcept) { return noexcept(p()); }
int run2(void (*p)()) { return noexcept(p()); }
template <class F> int t(F f) { return (int)noexcept(f()); }
void ov(void (*)()) { std::printf("plain\n"); }
void ov(void (*)() noexcept) { std::printf("nx\n"); }
int main() {
  ov(fx); ov(gx);
  auto lp = +[]() noexcept {};
  std::printf("%d %d %d %d %d\n", run(fx), run2(fx), t(fp), t(gp), (int)noexcept(lp()));
  try { throw fp; } catch (void (*q)()) { std::printf("caught plain\n"); } catch (...) { std::printf("other\n"); }
}
