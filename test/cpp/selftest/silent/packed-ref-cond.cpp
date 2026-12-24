// cpp-packed-ref-1224: a C-style cast of a packed field to a const reference to its base binds a temporary, as static_cast's does
// (a99929's g1.cpp: g++ 15.2 prints 5, clang++ 23 and aeddb546c3 6), and a ?: whose operand converts to its own class more
// qualified binds the packed field directly (its m4.cpp: both compilers print 8, aeddb546c3 copied it, 1). Each a function here
extern "C" int printf(const char *, ...); void p(int x) { printf("%d\n", x); } template <class T> T &&mv(T &x) { return static_cast<T &&>(x); }
struct Q { int i; int j = 2; void set(int v) { i = v; } int get() const { return i; } }; struct D : Q { int k = 3; }; struct N { int i; N(int v) : i(v) {} N(const N &o) : i(o.i + 100) {} }; struct S { char c; Q q __attribute__((packed, aligned(4))); D d __attribute__((packed, aligned(4))); Q a[2] __attribute__((packed, aligned(4))); }; struct T { char c; N n __attribute__((packed, aligned(4))); T(int v) : n(v) {} };
struct M { int i = 1; M() = default; M(M &&) = default; M(const M &) = delete; }; struct A { char c; M m __attribute__((packed, aligned(4))); }; struct B { M x; int k = 6; }; struct C { char c; B b __attribute__((packed, aligned(4))); };
void g1() { S s{}; s.q.i = 1; s.d.i = 5; s.a[1].i = 7; bool y = true; volatile bool vy = false; const Q &t = (const Q &)s.d; s.d.i = 6; p(t.i); }
void m4() { S s{}; s.q.i = 1; s.d.i = 5; s.a[1].i = 7; bool y = true; volatile bool vy = false; A a; const M &w = y ? static_cast<const M &>(a.m) : a.m; a.m.i = 8; p(w.i); }
int main() { g1(); m4(); return 0; }
