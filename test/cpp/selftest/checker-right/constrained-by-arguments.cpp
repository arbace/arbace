template <class A, class... B> concept OneOf = (__is_same(A, B) || ...); template <class... X> struct P { template <OneOf<X...> T> int h(T) { return 1; } template <class T> int h(T) { return 2; } }; int g() { P<int, long> p; return p.h(1); }
int main() { }
