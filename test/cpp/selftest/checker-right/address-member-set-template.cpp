// &K::m of a set of member functions and a member function template, chosen by the target type
struct K { int m(int) { return 1; } template <class T> int m(T *) { return 2; } template <class T> static int s(T x) { return x; } };
int main() { int (K::*p)(int) = &K::m; int (K::*q)(char *) = &K::m; int (*r)(int) = &K::s; K k; return (k.*p)(0) + (k.*q)(0) + r(1); }
