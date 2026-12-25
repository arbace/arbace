// cpp-concepts-back-1225: a default template argument of a class type for a scalar parameter is explained at the parameter (g++.dg cpp2a/spaceship-err2.C)
struct O { }; template <class T> struct G { }; O operator+(G<int>, int); template <class T, T x = (G<T>() + T())> void f(T); int main() { f(24); }
// error: could not convert
