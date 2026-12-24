// cpp-checker-cond-1224: a class with a conversion function the operand of the built-in unary operators and the subscript by it ([over.match.oper]/7, [over.built])
struct P { int v; operator int() const { return v; } }; struct Q { int *p; operator int *() const { return p; } };
struct W { int k; }; int operator,(W a, W b) { return a.k * 10 + b.k; }
enum F { fa = 3 }; int operator&(F f) { return f * 2; } struct B { int v; }; int operator&(B &b) { return b.v + 1; }
struct N { int v; }; void g();
int f(P p, Q q) { return -p + ~p + +p + q[1] + *q + 1[q]; }
int main() { }
