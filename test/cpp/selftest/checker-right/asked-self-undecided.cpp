// cpp-concepts-back-1225 (review): a candidate out before its constraint is asked is no satisfaction that depends on itself: an exact non-template function
// beside it, an argument that does not convert to a parameter not dependent, a constructor template for its own class ([class.copy.ctor]/5, g++; clang++ refuses)
template <class T> concept F = requires(T t) { foo(t); }; template <class T> concept Q = requires(T t) { t == t; }; template <class T> concept N = requires(T t) { bar(t, 1); };
namespace n { struct S { friend bool operator==(S, S); }; template <F T> int foo(T); int foo(S); template <Q T> bool operator==(T, int); template <N T> int bar(T, int *); }
static_assert(F<n::S> && Q<n::S> && !N<n::S>);
#ifndef __clang__
template <class T> concept K = requires(T t) { T(t); }; struct S { template <K T> S(T); S(const S &); }; static_assert(K<S>);
#endif
int main() { }
