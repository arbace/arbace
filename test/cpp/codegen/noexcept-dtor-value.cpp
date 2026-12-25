// cpp-vector-order-1225: noexcept(E) of copies, moves, destructors and calls by the value of E, and what is thrown is caught. From selftest/silent.
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept; struct Cp { int k; Cp(int k) : k(k) {} Cp(const Cp &o) : k(o.k) { if (k == 3) throw k; } };
template <class T> struct A { T t; A(int k) : t(k) {} A(const A &o) noexcept(noexcept(T(o.t))) : t(o.t) {} A(A &&o) noexcept(noexcept(T((T &&)o.t))) : t((T &&)o.t) {} };
template <class T> struct B { T t; B(int k) : t(k) {} B(const B &o) : t(o.t) {} ~B() noexcept(noexcept(dv<T>().~T())) {} };
template <class T> struct C { T t; int st; C(int k) : t(k), st(0) {} C(const C &o) : t(o.t), st(1) {} ~C() {} };
struct Thd { bool on; ~Thd() noexcept(false) { if (on) throw 5; } }; template <class T> struct Hold { T t; ~Hold() noexcept(noexcept(t.~T())) {} };
template <class T> void g(const char *s) { try { T a(3); T b(a); } catch (int i) { printf("%s%d\n", s, i); } } template <class F> int run(F f) noexcept(noexcept(f())) { return f(); } void slow(int n) { if (n == 9) { printf("end\n"); } }
int main() { printf("%d%d\n", noexcept(A<Cp>(*(const A<Cp> *)0)), noexcept(A<Cp>(dv<A<Cp>>()))); g<C<Cp>>("C"); g<B<Cp>>("B"); try { A<Cp> c(3); A<Cp> x(c); } catch (int i) { printf("m%d\n", i); } g<A<Cp>>("A"); try { run([]() -> int { throw 8; }); } catch (int i) { printf("r%d\n", i); } try { Hold<Thd> h{{true}}; } catch (int i) { printf("d%d\n", i); } }
