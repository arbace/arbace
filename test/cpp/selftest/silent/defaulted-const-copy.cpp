// cpp-implicit-three-1225: a copy defaulted with `const X &` where the implicit one's parameter is `X &` is deleted ([dcl.fct.def.default]/2, C++20)
extern "C" int printf(const char *, ...);
#define P(T) printf(#T " %d%d%d%d %d%d%d\n", __is_constructible(T, const T &), __is_constructible(T, T &), __is_constructible(T, T), __is_trivially_constructible(T, const T &), __is_assignable(T &, const T &), __is_assignable(T &, T &), __is_assignable(T &, T))
struct Nc { Nc() {} Nc(Nc &) { printf("nc "); } Nc &operator=(Nc &) { printf("na "); return *this; } };
struct Both { Both() {} Both(Both &) {} Both(const Both &) {} };
struct Tr { Tr() = default; Tr(Tr &) = default; int k; };
struct D1 { Nc m; D1() = default; D1(const D1 &) = default; };
struct D2 { Nc m; D2() = default; D2(D2 &) = default; };
struct D3 : Nc { D3() = default; D3(const D3 &) = default; };
struct D4 { Nc m[2]; D4() = default; D4(const D4 &) = default; };
struct D5 { static Nc m; int k; D5() = default; D5(const D5 &) = default; };
struct D6 { Both m; D6() = default; D6(const D6 &) = default; };
struct D7 { Nc m; };
struct D8 { D7 m; D8() = default; D8(const D8 &) = default; };
struct D9 { Tr m; D9() = default; D9(const D9 &) = default; };
struct Da { Nc &m; Da(const Da &) = default; };
struct Db { Nc m; Db() = default; Db &operator=(const Db &) = default; };
struct Dc { Nc m; Dc() = default; Dc &operator=(Dc &) = default; };
struct Dd { Nc m; Dd() = default; Dd(const Dd &) = default; Dd(Dd &&) {} };
struct De { Nc m; De() = default; De(const De &); }; De::De(const De &) : m() {}
struct Df { static Nc m; int k; };
template <class T> struct Dt { T m; Dt() = default; Dt(const Dt &) = default; Dt &operator=(const Dt &) = default; };
template <class T> int asks() { return requires(const T &t) { T(t); }; }
int by(...) { return 1; }
int main() {
  P(D1); P(D2); P(D3); P(D4); P(D5); P(D6); P(D7); P(D8); P(D9); P(Da); P(Db); P(Dc); P(Dd); P(De); P(Df); P(Dt<Nc>); P(Dt<Both>); P(Dt<int>); P(Dt<Tr>);
  D2 a, b = a; D7 c, d = c; c = d; Dc e, f; e = f; printf("%d%d%d\n", asks<D1>(), asks<D2>(), asks<Dt<Both>>());
}
