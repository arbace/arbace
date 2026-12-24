// cpp-requires-1224: a defaulted operator<=> evaluates each subobject's x <=> y once, [class.spaceship]/3; a user's had been called twice where it
// decides. The categories, bases, templates and constants of such an operator beside it.
#include <compare>
extern "C" int printf(const char *, ...);
namespace once {
int n; enum class F{a,b}; std::strong_ordering operator<=>(F p,F q){n++;return (int)q<=>(int)p;}
struct M{int v;std::strong_ordering operator<=>(const M&o)const{n+=10;return v<=>o.v;}bool operator==(const M&)const=default;};
struct S{F f;auto operator<=>(const S&)const=default;}; struct T{M m;std::strong_ordering operator<=>(const T&)const=default;}; struct U{M m;int k;auto operator<=>(const U&)const=default;}; struct D:M{auto operator<=>(const D&)const=default;};
inline void run(){bool r=S{F::a}<S{F::b};printf("%d %d enum\n",r,n);n=0;r=T{1}<T{2};printf("%d %d class\n",r,n);n=0;r=U{1,2}<U{1,3};printf("%d %d equal first\n",r,n);n=0;r=U{1,2}<U{2,3};printf("%d %d first decides\n",r,n);n=0;r=D{1}<D{2};printf("%d %d base\n",r,n);}
}
namespace cats {
struct W { int v; constexpr std::weak_ordering operator<=>(const W &o) const { return v <=> o.v; } constexpr bool operator==(const W &) const = default; };
struct P { double d; constexpr std::partial_ordering operator<=>(const P &o) const { return d <=> o.d; } constexpr bool operator==(const P &) const = default; };
struct A { int i; W w; P p; constexpr auto operator<=>(const A &) const = default; }; struct B : A { W x; constexpr std::partial_ordering operator<=>(const B &) const = default; };
template <class T> struct Tm { T t; W w; constexpr auto operator<=>(const Tm &) const = default; }; struct E { constexpr auto operator<=>(const E &) const = default; };
template <class T> constexpr int s(T c) { return c < 0 ? 1 : c > 0 ? 2 : c == 0 ? 3 : 4; }
static_assert(s(A{1, {2}, {3}} <=> A{1, {2}, {4}}) == 1); static_assert(__is_same(decltype(A() <=> A()), std::partial_ordering) && __is_same(decltype(Tm<int>() <=> Tm<int>()), std::weak_ordering));
inline void run() { double nan = __builtin_nan(""); A a{1, {2}, {3}}, b{1, {3}, {3}}, c{1, {2}, {nan}}; printf("%d%d%d%d ", s(a <=> b), s(b <=> a), s(a <=> a), s(a <=> c)); B d{a, {2}}, e{a, {1}}; printf("%d%d%d ", s(d <=> e), s(e <=> d), s(e <=> e));
  printf("%d%d%d %d%d\n", s(Tm<int>{1, {2}} <=> Tm<int>{1, {1}}), s(Tm<W>{{1}, {2}} <=> Tm<W>{{2}, {1}}), s(Tm<A>{a, {1}} <=> Tm<A>{c, {1}}), a < b, d >= e); }
}
int main() { once::run(); cats::run(); }
