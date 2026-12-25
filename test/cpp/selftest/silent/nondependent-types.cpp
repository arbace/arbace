// cpp-lookup-late-2-1225 (acd00's reading): Arr<N> and Arr<sizeof(T)> are dependent types: a call on one does see the later functions
extern "C" int printf(const char *, ...);
namespace ns { template <int N> struct Arr {}; template <class T> struct Box {}; struct Z {}; int f(...) { return 1; } }
using ns::f; int h(...) { return 1; }
template <int N> int a() { return f(ns::Arr<N>{}); } template <class T> int b() { return f(ns::Arr<sizeof(T)>{}); } template <int N> int c() { ns::Arr<N> x; return h(x); } template <int N> int d(ns::Arr<N> x) { return h(x); }
template <int N> int e() { return h(ns::Z{}); } template <bool B> int g() { const ns::Arr<B ? 1 : 2> *p = 0; return h(*p); } template <int N> struct S { ns::Arr<N> m; int k() { return h(m); } ns::Arr<3> q; int j() { return h(q); } };
namespace ns { template <int N> int f(Arr<N>) { return 2; } template <int N> int h(Arr<N>) { return 2; } int h(Z) { return 2; } template <int N> int h(const Arr<N> *) { return 3; } }
int main() { printf("%d %d %d %d %d %d %d %d\n", a<3>(), b<int>(), c<3>(), d(ns::Arr<4>{}), e<1>(), g<true>(), S<5>().k(), S<5>().j()); }
