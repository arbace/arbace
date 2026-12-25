extern "C" int printf(const char *, ...);
template <class T> struct V { T k; V(T k = 0) : k(k) {} ~V() { printf("-%d ", k); } };
struct B { virtual ~B() {} }; struct M { V<char> v{2}; }; struct H : B { M m; H(); };
