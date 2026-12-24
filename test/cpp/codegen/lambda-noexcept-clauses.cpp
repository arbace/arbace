// noexcept(e) of a lambda's call, with requires-clauses and nested noexcept operators (reviews N1-N3): the noexcept-specifier
// read before a trailing requires-clause (r5, r7, r8), a requires-clause before the parameter clause skipped (r1-r3), a parameter's
// noexcept no function's own (r3), and noexcept(noexcept(f())) by the rule (n1, n2, n5); g++ prints 1 0 0 1 0 0 0 0 | 1 0 0
#include <cstdio>
void tn() noexcept {}
void tn2() noexcept {}
template <bool B> concept Yes = true;
void tt() {}
int sq(int v) { return v * v; }
int main() {
  void (*fp)() noexcept = nullptr;
  auto r1 = []<class T> requires (sizeof(T) > 0) (T x) noexcept { return x; };
  auto r2 = []<class T> requires (sizeof(T) > 0) (T x) { return x; };
  auto r3 = []<class T> requires true (void (*p)() noexcept, T) { p(); };
  auto r4 = [](auto x) noexcept requires (sizeof(x) > 0) { return x; };
  auto r5 = [](auto x) requires (noexcept(tn2())) { return x; };
  auto r8 = [](auto x) requires Yes<noexcept(true)> { return x; };
  auto r7 = [](auto x) requires (noexcept(true)) { return x; };
  auto k7 = []<class T> requires (noexcept(true)) (T x) { return x; };
  auto n1 = []() noexcept(noexcept(tn())) { tn(); };
  auto n2 = []() noexcept(noexcept(tt())) { tt(); };
  auto n5 = []<class T>(T x) noexcept(noexcept(sq(x))) { return sq(x); };
  std::printf("%d %d %d %d %d %d %d %d | %d %d %d\n", (int)noexcept(r1(1)), (int)noexcept(r2(1)), (int)noexcept(r3(fp, 1)), (int)noexcept(r4(1)),
              (int)noexcept(r5(1)), (int)noexcept(r7(1)), (int)noexcept(k7(1)), (int)noexcept(r8(1)), (int)noexcept(n1()), (int)noexcept(n2()), (int)noexcept(n5(1)));
}
