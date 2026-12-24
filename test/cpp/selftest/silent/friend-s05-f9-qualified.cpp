// A friend named by a qualified name, ::is, from a class in a namespace that holds an is of its own ([class.friend]/11,
// [namespace.memdef]/3); main's review w/w3 (k1, k2) with the class at namespace scope.
// expected: 1 0 1 0
extern "C" int printf(const char *, ...);
template <class T> constexpr int is(T t);
namespace n {
  template <class T> constexpr int is(T t) { return requires { t.p; }; }
  struct A { private: int p = 1; template <class T> friend constexpr int ::is(T); };
  struct B { private: int p = 1; template <class T> friend constexpr int is(T); };
}
template <class T> constexpr int is(T t) { return requires { t.p; }; }
constexpr int out[] = {::is(n::A{}), n::is(n::A{}), n::is(n::B{}), ::is(n::B{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
