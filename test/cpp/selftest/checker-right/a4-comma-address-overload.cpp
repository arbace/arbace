// cpp-checker-cond-1224: an overloaded operator, and unary operator& looked for ([over.match.oper]/3)
struct P { int v; operator int() const { return v; } }; struct Q { int *p; operator int *() const { return p; } };
struct W { int k; }; int operator,(W a, W b) { return a.k * 10 + b.k; }
enum F { fa = 3 }; int operator&(F f) { return f * 2; } struct B { int v; }; int operator&(B &b) { return b.v + 1; }
struct N { int v; }; void g();
int f(W a, W b, F e, B bb) { int r3 = (a, b); int r4 = &e; int r5 = &bb; return r3 + r4 + r5; }
int main() { }
