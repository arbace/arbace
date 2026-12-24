struct A { int *p; }; int main() { const int *const A::*q = &A::p; volatile int A::*r = nullptr; int *A::*s = &A::p; return q != s; }
