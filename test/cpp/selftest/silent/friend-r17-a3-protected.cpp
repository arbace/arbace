// [class.protected]: a protected non-static member named by a derived class's member or friend needs an object of that derived
// class (or one derived from it): D's friend through D yes, through B no, through D2 (derived from D) yes, through a sibling C
// no; a protected static member through B:: yes ([class.protected]/1 is for non-static members alone).
// expected: 1 0 1 0 1
extern "C" int printf(const char *, ...);
struct B { protected: int q = 2; static constexpr int s = 5; };
struct D : B { template <class T> friend constexpr bool fd(T &x);
               template <class T> static constexpr bool st(T &) { return requires { T::s; }; } };
template <class T> constexpr bool fd(T &x) { return requires { x.q; }; }
struct D2 : D {};
struct C : B {};
constexpr B b{}; constexpr D d{}; constexpr D2 d2{}; constexpr C c{};
constexpr int out[] = {fd(d), fd(b), fd(d2), fd(c), D::st(b)};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
