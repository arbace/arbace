struct A { struct { int p, q; }; union { int u; char c; }; int r; };
struct B { struct A a; int t; };
int main(void) { struct B b = {.a.p = 1, 2, 3, 4, 5}; struct B d = {.a.u = 7, 8, 9}; return !(b.a.p == 1 && b.a.q == 2 && b.a.u == 3 && b.a.r == 4 && b.t == 5) + !(d.a.u == 7 && d.a.r == 8 && d.t == 9) * 2; }
