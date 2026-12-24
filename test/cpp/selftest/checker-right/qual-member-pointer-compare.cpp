struct A { int *p; }; int *A::*apx = &A::p; const int *A::*acpx; bool f() { return apx == acpx; }
int main() { }
