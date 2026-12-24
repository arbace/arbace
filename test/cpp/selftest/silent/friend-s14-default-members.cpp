// (s14 anew) A requirement in a default argument is asked for the function it belongs to ([class.access]/8): a non-template
// class's member, a class template's member (main's review a2, K<int>::m()), a member template's, a hidden friend's, and the
// friend template da's, whose default argument is on its first declaration, before the class (main's review x/e4); a
// stranger's no.
// expected: 1 1 1 1 1 0
extern "C" int printf(const char *, ...);
template <class T> constexpr int da(T t, int k = requires(T t) { t.p; });
struct A { private: int p = 1; public:
  static constexpr bool m(bool b = requires(A a) { a.p; }) { return b; }
  template <class T> static constexpr bool mt(T t, bool b = requires { t.p; }) { return b; }
  template <class T> friend constexpr bool hf(T t, bool b = requires { t.p; }) { return b; }
  template <class T> friend constexpr int da(T, int);
};
template <class T> class K { int p = 1; public: static constexpr bool m(bool b = requires(K k) { k.p; }) { return b; } };
template <class T> constexpr int da(T t, int k) { return k; }
template <class T> constexpr bool st(T t, bool b = requires { t.p; }) { return b; }
constexpr int out[] = {A::m(), K<int>::m(), A::mt(A{}), hf(A{}), da(A{}), st(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
