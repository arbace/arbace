extern "C" int printf(const char *, ...);
namespace n { struct D {}; int h(D, long) { return 1; } } using n::D;
template <class T> struct C { int m() { return h(D{}, 1); } }; template <> struct C<char> { int m() { return h(D{}, 1); } int q = h(D{}, 1); static int s() { return h(D{}, 1); } struct In { int i() { return h(D{}, 1); } }; template <class U> int mt(U u) { return h(D{}, u); } };
template <class T> int fs(T t) { return h(D{}, t); } template <> int fs<char>(char) { return h(D{}, 1); } template <class T> struct G { int g(); int k(T t) { return h(D{}, t); } }; template <class T> int G<T>::g() { return 0; } template <> int G<int>::g() { return h(D{}, 1); }
template <class T> struct X { template <class U> int f(U) { return 0; } }; template <> template <> int X<int>::f<int>(int) { return h(D{}, 1); } template <> template <class U> int X<char>::f(U u) { return h(D{}, u); }
namespace n { int h(D, int) { return 2; } }
int main() { C<char> c; printf("%d%d%d%d%d %d%d %d%d %d%d\n", c.m(), c.q, C<char>::s(), C<char>::In().i(), c.mt(1), fs(1), fs<char>('a'), G<int>().g(), G<int>().k(1), X<int>().f(1), X<char>().f(1)); }
