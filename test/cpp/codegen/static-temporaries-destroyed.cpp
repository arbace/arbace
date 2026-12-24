// cpp-loud-1224: a constant that makes a temporary whose destructor prints is none; objects of dynamic classes from constexpr constructors are constants
extern "C" int printf(const char *, ...);
struct D { int k; constexpr D(int v) : k(v) {} ~D() { printf("~D%d ", k); } }; int e = D(5).k; constexpr int cf(D d) { return d.k; } int e2 = cf(D(6)); struct A { int a; }; A sa = {D(7).k};
const D &sub = D(520).k ? D(521) : D(522); struct K { int k; constexpr K(int v) : k(v) {} constexpr ~K() {} }; constinit int kc = K(5).k; const K &kr = K(5).k ? K(6) : K(7);
struct B { int b; virtual int f() const { return b; } }; struct M { int z = 4; virtual int g() const { return z; } }; struct C : M, B { int c; M mm; M ar[2]; constexpr C(int x) : c(x) { b = x + 1; mm.z = 6; ar[1].z = 7; } int f() const override { return c; } };
extern const C c1; extern const B &br, &bt; int x1 = c1.c * 100 + c1.b + c1.f() + c1.mm.g() + c1.ar[1].g(); int x2 = br.f(), x3 = bt.f() * 100 + bt.b; const C c1(10); const B &br = c1, &bt = C(20);
int main() { static int l = D(10).k; printf("%d %d %d %d %d %d\n", e, e2, sa.a, l, kc, kr.k); C o(4); static C so(5); printf("%d %d %d %d %d %d\n", x1, x2, x3, sub.k, o.f() + o.ar[1].g(), so.f() + so.M::g()); }
