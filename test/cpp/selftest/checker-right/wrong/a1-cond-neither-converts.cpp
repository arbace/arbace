struct U { int u = 1; }; struct V { int v = 2; V() = default; V(U) {} }; struct W { int w = 3; };
struct C; struct A { A() = default; A(C); }; struct C { operator A(); };
void f(bool y, U &u, W &w) { (void)(y ? u : w); }
int main() { }
// error: cannot convert 'U' to 'W' implicitly
