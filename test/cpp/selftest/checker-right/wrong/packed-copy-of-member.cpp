struct NT { int x; NT(int i) : x(i) {} NT(const NT &o) : x(o.x) {} };
struct A { char c; [[gnu::packed, gnu::aligned(4)]] NT n; A(int i) : c(1), n(i) {} };
struct B { A a; }; struct C : B { C(); };
C f(C &c) { return c; }
int main() { }
// error: cannot bind packed field
