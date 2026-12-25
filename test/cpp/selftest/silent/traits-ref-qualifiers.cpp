// A reference is not constructed from the same class, or one derived from it, with a qualifier it lacks; an array's pointer is a temporary.
extern "C" int printf(const char *, ...);
struct A { int v; }; struct D : A {}; struct V { V(const A &); }; template <class T, class U> constexpr int k = __is_constructible(T, U) * 10 + __reference_constructs_from_temporary(T, U);
int main() { printf("%d %d %d %d %d\n", k<A &&, const A &&>, k<A &&, const D &&>, k<A &, const A &>, k<const A &, volatile A &>, k<const int &, const volatile int &>);
  printf("%d %d %d %d %d %d %d\n", k<A &&, A &&>, k<const A &&, D &&>, k<A &&, A>, k<int &&, const int>, k<const A &, const D>, k<const V &, const A &&>, k<int *&&, int[2]>); }
