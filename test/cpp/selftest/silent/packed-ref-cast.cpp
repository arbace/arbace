// cpp-packed-ref-1224: a static_cast of a packed field of class type: to a reference to its own class, or to an rvalue reference
// to its base, the field itself; to a const lvalue reference to its base a temporary; a C-style cast the field itself; a const
// reference to a member with a destructor of its own a temporary, destroyed with the block (a99929's second reading, e1.cpp to
// e7.cpp but e4, each a function here; g++ 15.2 at its pin prints this .out; clang++ 23 binds the field in e3 too, `50`)
extern "C" int printf(const char *, ...); void p(int x) { printf("%d\n", x); } template <class T> T &&mv(T &x) { return static_cast<T &&>(x); }
#define PK __attribute__((packed))
struct Q { int a, b; }; struct D : Q { int d; }; struct N { int v; N(int v) : v(v) {} ~N() { printf("~%d ", v); } }; struct S { char c; int i __attribute__((packed, aligned(4))); Q q __attribute__((packed, aligned(4))); D d __attribute__((packed, aligned(4))); int a[2] __attribute__((packed, aligned(4))); N n __attribute__((packed, aligned(4))); }; void t(const Q &q, S &s) { s.q.a = 70; p(q.a); }
void e1() { S s{1, 2, {3, 4}, {{5, 6}, 7}, {8, 9}, {10}}; const Q &r = static_cast<const Q &>(s.q); s.q.a = 30; p(r.a); }
void e2() { S s{1, 2, {3, 4}, {{5, 6}, 7}, {8, 9}, {10}}; Q &r2 = static_cast<Q &>(s.q); r2.a = 31; p(s.q.a); D &r7 = static_cast<D &>(s.d); r7.d = 71; p(s.d.d); static_cast<Q &>(s.q).b = 41; p(s.q.b); }
void e3() { S s{1, 2, {3, 4}, {{5, 6}, 7}, {8, 9}, {10}}; const Q &r3 = static_cast<const Q &>(s.d); s.d.a = 50; p(r3.a); }
void e5() { S s{1, 2, {3, 4}, {{5, 6}, 7}, {8, 9}, {10}}; t(static_cast<const Q &>(s.q), s); const Q &r6 = (const Q &)s.q; s.q.a = 33; p(r6.a); }
void e6() { S s{1, 2, {3, 4}, {{5, 6}, 7}, {8, 9}, {10}}; { const N &r8 = s.n; s.n.v = 11; p(r8.v); } p(0); }
void e7() { S s{1, 2, {3, 4}, {{5, 6}, 7}, {8, 9}, {10}}; const int &r4 = static_cast<const int &>(s.i); s.i = 20; p(r4); const Q &f = static_cast<Q &&>(s.q); s.q.a = 35; p(f.a); Q &&g = static_cast<Q &&>(s.d); g.a = 36; p(s.d.a); }
int main() { e1(); e2(); e3(); e5(); e6(); e7(); return 0; }
