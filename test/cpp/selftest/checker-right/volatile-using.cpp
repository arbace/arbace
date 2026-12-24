struct A { int m() { return 1; } }; struct B : A { using A::m; int m() volatile { return 2; } }; int main() { B b; return b.m(); }
