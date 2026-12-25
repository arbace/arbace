// cpp-words-2-1224: a constexpr local's initializer manifestly constant-evaluated ([expr.const]/20), `if consteval` and
// __builtin_is_constant_evaluated() true in its constructor, of a class object and an array; ab0c's cevl, g++ 15.2's and
// clang++ 23's answers. The control kept: a const local of class type and a plain call, run-time (1, 8)
// Left out: cevl's `const auto &r = T(1);`, a temporary bound to a reference, where the compilers differ -- g++ 15.2 prints
// r.v 100 (its initializer taken as manifestly constant-evaluated), clang++ 23 prints 1 (run-time) -- and ours prints 1, as clang.
extern "C" int printf(const char *, ...);
struct T { int v; constexpr T(int a) : v(a) { if consteval { v = 100; } } };
struct S { int v; constexpr S(int a) : v(__builtin_is_constant_evaluated() ? 50 : a) {} };
struct D { int v; constexpr D(int a) : v(a) { if consteval { v = 60; } } constexpr ~D() {} };
constexpr int f() { if consteval { return 7; } else { return 8; } }
int main() {
  constexpr T t(1); constexpr S s(1); static constexpr T sc(1); constexpr T a[2] = {1, 2}; constexpr D d(1);
  const T ct(1); int i = f(); constexpr int k = f();
  printf("%d %d %d %d %d %d\n", t.v, s.v, sc.v, a[1].v, d.v, k);
  printf("%d %d\n", ct.v, i);
}
