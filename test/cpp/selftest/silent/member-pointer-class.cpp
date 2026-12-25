// [temp.deduct.type]/8: T X<T, N>::* deduces from the member's class; a partial specialization of it had never matched, the primary's answer
// given, and a function template dropped out, f(...) called (cpp-tuple-point-1225).
extern "C" int printf(const char *, ...);
template <class T, int N = 2> struct X { T t; T arr[N]; int g(T a) { return a + N; } int k() const { return 70; } };
struct D : X<int> { int d; }; struct P { template <class T> struct in { T q; }; };
template <class T> int f(T X<T>::*) { return 1; } template <class T> int f(T) { return 2; }
template <class R, class T, int N> int g(R X<T, N>::*, X<T, N> *p) { return sizeof(R) * 100 + N; }
template <class R, class T, class... A> auto call(R (X<T>::*m)(A...), X<T> &x, A... a) { return (x.*m)(a...); }
template <class R, class T> auto call(R (X<T>::*m)() const, X<T> &x) { return (x.*m)() + 1; }
template <class T, T X<T>::*M> struct ac { static T get(X<T> &x) { return x.*M; } };
template <class T> struct st { int T::*p; T X<T>::*q; };
template <class T> int conv(X<T> &x, T X<T>::*q) { T X<T>::*r = q; return x.*r; }
template <class T> int nest(int P::in<T>::*) { return 5; } int nest(...) { return 6; }
template <template <class, int> class TT, class T, int N> int tt(T TT<T, N>::*) { return N * 11; }
template <class T> struct is { static constexpr int v = 0; }; template <class R, class T, int N> struct is<R X<T, N>::*> { static constexpr int v = N; }; template <class R, class T, int N, class... A> struct is<R (X<T, N>::*)(A...)> { static constexpr int v = -N; };
int main() { X<int> x{4, {5, 6}}; X<long, 3> y{}; printf("%d %d %d %d\n", f(&X<int>::t), f(&X<long, 3>::t), f(&D::d), f(&D::t)); printf("%d %d\n", g(&X<int>::arr, &x), g(&X<long, 3>::t, &y));
  printf("%d %d %d\n", call(&X<int>::g, x, 7), call(&X<int>::k, x), ac<int, &X<int>::t>::get(x)); st<X<int>> s{&X<int>::t, nullptr}; printf("%d %d %d %d\n", x.*s.p, s.q == nullptr, conv(x, &X<int>::t), conv<int>(x, &D::t));
  printf("%d %d %d\n", nest(&P::in<int>::q), nest(&P::in<char>::q), tt(&X<long, 3>::t)); printf("%d %d %d\n", is<decltype(&X<int>::arr)>::v, is<decltype(&X<long, 3>::g)>::v, is<int D::*>::v); }
