extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
template <class T> concept Bg = sizeof(T) > 2;
template <class T> concept Tr = __is_trivially_copyable(T);
struct N { int v; N() : v(0) {} N(const N &o) : v(o.v + 1) {} ~N() {} };
// the library's way: a trivial special member beside a constrained one
template <class T> struct Ex {
  T t; int k = 0;
  Ex() {}
  Ex(const Ex &) = default;
  Ex(const Ex &o) requires (!Tr<T>) : t(o.t), k(o.k + 100) {}
  Ex &operator=(const Ex &) = default;
  Ex &operator=(const Ex &o) requires (!Tr<T>) { k = o.k + 1000; return *this; }
  ~Ex() = default;
  ~Ex() requires (!Tr<T>) { printf("~ "); }
};
template <class A, class B> struct Two {
  int f() requires Bg<A>; int f() requires Bg<B>; int f(); int g() const requires Bg<A>; int g() const; Two(); Two() requires Bg<B>; int v;
};
template <class U, class V> int Two<U, V>::f() { return 1; }
template <class U, class V> int Two<U, V>::f() requires Bg<U> { return 2; }
template <class U, class V> int Two<U, V>::f() requires Bg<V> { return 3; }
template <class U, class V> int Two<U, V>::g() const requires Bg<U> { return 4; }
template <class U, class V> int Two<U, V>::g() const { return 5; }
template <class U, class V> Two<U, V>::Two() : v(6) {}
template <class U, class V> Two<U, V>::Two() requires Bg<V> : v(7) {}
template <class T> struct Cr { int f() requires (sizeof(typename T::x) > 2) { return 1; } int f() { return 2; } };
struct D1 : Cr<D1> { using x = int; }; struct D2 : Cr<D2> { using x = char; };
template <class T> struct R { int f() & requires Bg<T> { return 1; } int f() & { return 2; } int f() && { return 3; } int f() && requires Bg<T> { return 4; } };
template struct Ex<int>; template struct Two<char, int>;
template <class T> void ex() { Ex<T> a; a.k = 1; Ex<T> b(a); Ex<T> c; c = b; P(b.k); P(c.k); P(Tr<Ex<T>>); P(sizeof(Ex<T>)); }
int main() {
  ex<int>(); ex<N>(); printf("\n");
  P(Two<int, char>().f()); P(Two<char, int>().f()); P(Two<char, char>().f()); P(Two<int, char>().g()); P(Two<char, int>().g()); P(Two<int, char>().v); P(Two<char, int>().v);
  R<int> r; R<char> s; P(r.f()); P(s.f()); P(R<int>().f()); P(R<char>().f()); P((r.*static_cast<int (R<int>::*)() &>(&R<int>::f))());
  printf("\n");
  Cr<D1> *q = new D1; P(q->f()); P(D2().f());
  printf("\n");
}
