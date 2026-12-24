// A noexcept-specifier's operand of class type is contextually converted to bool ([except.spec]/1), `noexcept(L(1))`: had been noexcept(false)
extern "C" int printf(const char *, ...);
struct L { int a; constexpr L(int x) : a(x) {} constexpr operator int() const { return a; } }; struct B { constexpr explicit operator bool() const { return true; } };
void f() noexcept(L(1)); void g() noexcept(L(0)); void h() noexcept(B{}); template <class T> void t(T) noexcept(T(1)); struct M { void m() noexcept(L(1)) {} };
int main() { printf("%d%d%d%d%d%d\n", noexcept(f()), noexcept(g()), noexcept(h()), noexcept(t(L(1))), noexcept(t(0)), noexcept(M().m())); }
