// cpp-override-ref-1225: a function without a ref-qualifier overrides none with one, nor the reverse ([class.virtual]/2): g++ 15.2's output; clang++ 23 refuses M as if its members overloaded N's
extern "C" int printf(const char *, ...);
struct N { virtual int n() { return 1; } virtual int l() & { return 2; } virtual int k() const { return 3; } virtual int v() volatile { return 4; } virtual int cv() const volatile & { return 5; } virtual int p(int) && { return 6; } };
struct M : N { int n() & { return 10; } int l() { return 20; } int k() const & { return 30; } int v() volatile && { return 40; } int cv() const volatile { return 50; } int p(int) { return 60; } };
struct O : M { int n() override { return 100; } int l() & override { return 200; } int k() const override { return 300; } int v() volatile override { return 400; } int cv() const volatile & override { return 500; } int p(int) && override { return 600; } };
struct T; struct Q { virtual Q &operator=(const T &) & { printf("Q's "); return *this; } }; struct T : Q { int i = 11; };
int u(N &r) { return r.n() + r.l() + r.k() + r.v() + r.cv() + static_cast<N &&>(r).p(0); }
int main() { N n; M m; O o; printf("%d %d %d\n", u(n), u(m), u(o)); T x, y; Q &q = x; q = y; printf("%d\n", x.i); }
