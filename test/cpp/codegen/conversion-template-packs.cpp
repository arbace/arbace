// cpp-owed-2-1225: a conversion function template with a pack in an alias
extern "C" int printf(const char *, ...);
template <class T> struct tag { static const int n = sizeof(T); };
struct R { template <class R_, class... A> using F = R_ (*)(A...); template <class R_, class... A> operator F<R_, A...>() const { return [](A... a) -> R_ { return R_(sizeof...(A)); }; } };
template <class R_, class... A> using Fg = R_ (*)(A...); template <class R_, class A> using F1 = R_ (*)(A); template <class T> using P = T *;
struct R2 { template <class R_, class... A> operator Fg<R_, A...>() const { return [](A...) -> R_ { return R_(20 + sizeof...(A)); }; } }; struct R3 { template <class R_, class A> operator F1<R_, A>() const { return [](A) -> R_ { return R_(30); }; } }; struct R4 { int x; template <class T> operator P<T>() const { return (T *)&x; } }; template <class X> struct R5 { template <class T, class... A> using G = T (*)(X, A...); template <class T, class... A> operator G<T, A...>() const { return [](X, A...) -> T { return T(50 + sizeof...(A)); }; } };
int main() { R r; int (*f)(int, char) = r; int (*g)() = r; long (*h)(long) = R2(); int (*k)(char) = R3(); int *p = R4{5}; short (*m)(int, long, long) = R5<int>(); printf("%d %d %ld %d %d %d\n", f(1, 'c'), g(), h(2), k('a'), *p, m(1, 2, 3)); }
