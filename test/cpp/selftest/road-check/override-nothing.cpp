struct A { virtual int f() { return 1; } }; struct B : A { int g() override { return 2; } }; int main() { B b; return b.g(); }
