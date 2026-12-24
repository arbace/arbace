// cpp-checker-cond-1224: the comma's right operand of class type as it is, an lvalue of its class ([expr.comma]/1)
struct P { int v; operator int() const { return v; } }; struct Q { int *p; operator int *() const { return p; } };
struct W { int k; }; int operator,(W a, W b) { return a.k * 10 + b.k; }
enum F { fa = 3 }; int operator&(F f) { return f * 2; } struct B { int v; }; int operator&(B &b) { return b.v + 1; }
struct N { int v; }; void g();
int f(int k, P p, N n) { (k, p).v = 9; const N &r = (g(), n); (void)(g(), p); return p.v + r.v; }
int main() { }
