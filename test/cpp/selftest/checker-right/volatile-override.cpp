struct B { virtual int f() volatile = 0; virtual int f() { return 1; } }; struct D : B { int f() volatile override { return 2; } }; int main() { D d; volatile B &b = d; return b.f(); }
