struct A { int v; }; struct B : A { int w; }; int A::*f(bool b) { return b ? &A::v : &B::v; }
int main() { }
