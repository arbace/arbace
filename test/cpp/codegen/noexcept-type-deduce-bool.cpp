// noexcept(NX) deduced from a function type ([temp.deduct.type]/8, P0012R1): a partial specialization over `R (C::*)(A...)
// noexcept(NX)` and over `R (*)(A...) noexcept(NX)`, as <functional>'s guide helpers have it. By the standard: 1 0 | 1 0 | 2 1
#include <cstdio>
template <class> struct Mem;
template <class R, class C, class... A, bool NX> struct Mem<R (C::*)(A...) noexcept(NX)> { static constexpr bool nx = NX; static constexpr int n = sizeof...(A); };
template <class> struct Ptr;
template <class R, class... A, bool NX> struct Ptr<R (*)(A...) noexcept(NX)> { static constexpr bool nx = NX; static constexpr int n = sizeof...(A); };
struct S { int f(int, long) noexcept { return 0; } int g(char) { return 0; } };
void fx() noexcept {}
void gx(int) {}
int main() {
  std::printf("%d %d | %d %d | %d %d\n", (int)Mem<decltype(&S::f)>::nx, (int)Mem<decltype(&S::g)>::nx, (int)Ptr<decltype(&fx)>::nx,
              (int)Ptr<decltype(&gx)>::nx, Mem<decltype(&S::f)>::n, Ptr<decltype(&gx)>::n);
}
