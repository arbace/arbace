struct A { int x; }; struct B : A { }; int f(bool n, const A &a, const B &b) { const A &r = n ? a : b; return r.x; } int main() { return 0; }
