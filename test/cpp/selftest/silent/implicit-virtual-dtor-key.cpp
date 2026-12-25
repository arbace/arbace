extern "C" int printf(const char *, ...);
template <class T> struct V { T k; V(T k = 0) : k(k) {} ~V() { printf("-%d ", k); } };
struct B { virtual ~B() {} virtual void f(); }; void B::f() {} struct K : B { void f() override; V<long> l{5}; }; void K::f() {} int main() { printf("key\n"); }
