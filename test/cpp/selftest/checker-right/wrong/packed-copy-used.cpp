struct NT { int x; NT(int i) : x(i) {} NT(const NT &o) : x(o.x) {} };
struct A { char c; [[gnu::packed, gnu::aligned(4)]] NT n; A(int i) : c(1), n(i) {} };
int f(A &a) { A b = a; return b.n.x; }
int main() { }
// error: cannot bind packed field
