extern "C" int printf(const char *, ...);
template <class T> struct V { T k; V(T k = 0) : k(k) { printf("+%d ", k); } V(const V &o) : k(o.k) { printf("c%d ", k); } V &operator=(const V &o) { k = o.k; printf("a%d ", k); return *this; } ~V() { printf("-%d ", k); } };
struct B { virtual ~B() {} }; struct M { V<char> v{2}; }; struct H : B { M m; H(); }; H::H() { printf("H "); } struct K { virtual ~K() = default; virtual void f(); V<long> l{5}; }; void K::f() {} B *g; int main() { alignas(H) char b[sizeof(H)]; K *k = new K; delete k; printf("\n"); }
