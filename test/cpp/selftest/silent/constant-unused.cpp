// cpp-static-assert-1224: constexpr inline variables and static data members nothing uses, right
extern "C" int printf(const char *, ...);
inline constexpr int a = 3; inline constexpr auto l = [](int x) { return x + 1; }; struct S { static constexpr int k = 4, m = k + 1; static constexpr const char *s = "x"; int v; constexpr S(int i) : v(i) { } };
struct T { static constexpr int n = sizeof(S); static constexpr int f() { return 3; } int b[n]; }; inline constexpr S st(5); inline constexpr const S &rs = st; inline constexpr int T::*pm = nullptr; inline constexpr int (*pf)() = &T::f;
template <class X> struct U { static constexpr int bad = X::none; static constexpr int ok = 2; }; inline constexpr int big = U<int>::ok; inline constexpr double d = 1.5 / 2; inline constexpr long double ld = 2.5L; inline constexpr float g[] = {1, 2.5f};
struct D { static constexpr D *self = nullptr; static constexpr int z = T::f() * 2; struct I { static constexpr int w = z; }; }; namespace { inline constexpr int un = 9; } enum E { e1 = D::z }; inline constexpr E ee = e1;
int main() { auto q = [] { return 1; }; printf("%d %d\n", q(), D::I::w); }
