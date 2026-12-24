// cpp-checker-cond-1224: operands of two unrelated class types ([expr.cond]/4.3.3), the one that converts to the other's type converted
struct U { int u = 1; }; struct V { int v = 2; V() = default; V(U) {} }; struct W { int w = 3; };
struct C; struct A { A() = default; A(C); }; struct C { operator A(); };
int f(bool y, U &u, V &v) { const V &r1 = y ? u : v; V r2 = y ? v : U(); return r1.v + r2.v; }
int main() { }
