struct A { virtual int f() { return 1; } }; struct B : A { long f() { return 2; } }; int main() { B b; return b.f(); }
