extern "C" int printf(const char *, ...);
// defined in the class under other names than the namespace's declaration; another function by its return type's head, its constraint, its list
namespace n { template <class U> int e1(U u, int); template <template <class> class W, class U> int e2(W<U>, U); template <class U> int e4(U, long);
template <class T> struct V {}; struct A { private: int p = 5; public: template <class T> friend int e1(T t, int) { return t.p; } template <template <class> class Z, class Y> friend int e2(Z<Y>, Y y) { return y.p + 1; }
  template <class T> friend int e4(T t, int) { return t.p + 3; } };
template <class S> struct G { S v; template <class Q> friend int e5(Q q, G<S>) { return q.v + sizeof(S); } }; }
template <class U> int f1(U u); struct F { private: int p = 9; template <class T> friend int f1(T t) { return t.p; } };
int main() { n::A a; n::V<n::A> v; n::G<int> i{1}; n::G<char> c{2}; printf("%d %d %d %d %d %d\n", e1(a, 1), e2(v, a), e4(a, 1), e5(i, i), e5(c, c), f1(F())); printf("%d %d\n", n::e1(a, 2), ::f1(F())); }
