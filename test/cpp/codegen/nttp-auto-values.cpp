// cpp-diff-3-1223: a template parameter `auto` ([temp.param]/9, [temp.arg.nontype]/1): integers, characters, bool and enumerators, the
// argument's type deduced, in classes, functions, variables, members defined outside, and arguments computed from another parameter.
extern "C" int printf(const char *, ...);
template <class T> struct tn { static constexpr int v = 50 + sizeof(T); };
template <> struct tn<int> { static constexpr int v = 1; }; template <> struct tn<char> { static constexpr int v = 2; };
template <> struct tn<short> { static constexpr int v = 3; };
template <> struct tn<unsigned long long> { static constexpr int v = 4; };
template <> struct tn<bool> { static constexpr int v = 5; }; template <> struct tn<unsigned> { static constexpr int v = 6; };
template <> struct tn<long> { static constexpr int v = 7; }; template <> struct tn<unsigned long> { static constexpr int v = 8; };
template <> struct tn<unsigned char> { static constexpr int v = 9; };
template <class T> struct tn<T *> { static constexpr int v = 100 + tn<T>::v; };
template <class T> struct tn<const T> { static constexpr int v = 200 + tn<T>::v; };
template <class T> struct tn<T &> { static constexpr int v = 400 + tn<T>::v; };
namespace one {
enum E { e0, e1 = 7 }; enum class F : short { f0, f1 = 9 }; constexpr long L = 40; const unsigned char uc = 200;
template <auto X> struct A { static int f() { return tn<decltype(X)>::v * 1000 + (int)X; } static constexpr auto val = X;
int m[(int)X + 1]; };
template <auto X> int g() { return tn<decltype(X)>::v * 1000 + (int)X; }
template <auto X> constexpr auto dbl = X + X;
template <const auto X> int h() { return tn<decltype(X)>::v * 1000 + (int)X; }
void run() {
  printf("%d %d %d %d %d %d\n", A<5>::f(), A<'c'>::f(), A<(short)3>::f(), A<7ull>::f(), A<true>::f(), A<7u>::f());
  printf("%d %d %d %d %d\n", A<5 + 1u>::f(), A<L>::f(), A<uc>::f(), A<e1>::f(), A<F::f1>::f());
  printf("%d %d %d %d %d %d\n", g<5>(), g<'c'>(), g<-3>(), g<e1>(), g<F::f1>(), g<sizeof(int)>());
  printf("%d %d %d\n", (int)sizeof(A<5>), (int)sizeof(A<'\3'>), (int)sizeof dbl<2l>);
  printf("%d %d %d\n", dbl<2>, dbl<'a'>, h<4>());
  printf("%d %d\n", tn<decltype(A<5>::val)>::v, tn<decltype(A<'c'>::val)>::v);
  A<5> a; A<(3 > 2)> b; printf("%d %d\n", a.f(), b.f());
  printf("%d %d\n", A<(char)65>::f() == A<'A'>::f(), __is_same(A<(char)65>, A<65>));
}
}
namespace two {
enum class E : char { a = 3, b }; enum U { u1 = 7 };
template <auto X> struct A { static constexpr auto v = X; int f();
template <auto Y> static int g() { return tn<decltype(Y)>::v * 100 + (int)X + (int)Y; } static int s; };
template <auto X> int A<X>::f() { return tn<decltype(X)>::v * 1000 + (int)X; } template <auto X> int A<X>::s = (int)X * 2;
template <auto X> struct R { using n = A<X + 1>; using h = A<(X > 3)>; using c = A<X ? 1 : 'c'>; using k = A<static_cast<char>(X)>;
using m = A<-X>; using z = A<sizeof(X)>; };
constexpr long cl = 12; constexpr auto sq(auto x) { return x * x; }
void run() { printf("%d %d %d\n", A<5>().f(), A<'c'>().f(), A<cl>().f()); printf("%d %d\n", A<5>::g<'a'>(), A<true>::g<9ul>());
printf("%d %d\n", A<5>::s, A<6u>::s);
  printf("%d %d %d %d %d %d\n", R<'a'>::n().f(), R<5>::h().f(), R<2>::c().f(), R<70>::k().f(), R<7u>::m::v == -7u,
      R<'a'>::z().f()); printf("%d %d %d\n", A<sq(3)>().f(), A<sq(3l)>().f(), A<sizeof(int)>().f()); printf("%d %d %d\n",
      (int)A<E::b>::v, A<u1>::v, A<E::a>::g<u1>()); }
}
int main() { one::run(); two::run(); }
