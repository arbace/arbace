struct A final { int v = 1; }; struct B : A { }; int main() { B b; return b.v; }
