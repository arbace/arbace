struct U { int u = 1; }; struct V { int v = 2; V() = default; V(U) {} }; struct W { int w = 3; };
struct C; struct A { A() = default; A(C); }; struct C { operator A(); };
void f(bool y, A &a, C &c) { (void)(y ? c : a); }
int main() { }
// error: cannot convert 'C' to 'A' implicitly
