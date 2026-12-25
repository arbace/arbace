// cpp-static-init-1225: a class's own members declared before, named in its static member's initializer: found, as g++ 15.2 (clang++ 23 refuses dv<A &>().c)
extern "C" int printf(const char *, ...); template <class T> T &&dv();
struct A { int m; char c[3]; static constexpr int x = sizeof(A::m), y = sizeof(c), z = sizeof(((A *)0)->c), w = sizeof(dv<A &>().c); static constexpr int A::*q = &A::m; static inline A *self = nullptr; static inline int v = self ? self->m : 5; };
int main() { A a{3, {}}; printf("%d %d %d %d %d %d\n", A::x, A::y, A::z, A::w, a.*A::q, A::v); }
