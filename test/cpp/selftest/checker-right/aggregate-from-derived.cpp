struct A { int v; }; struct D : A { }; void f() { D d; A c{d}; }
int main() { }
