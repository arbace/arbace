struct A { int *p; }; int main() { const int *A::*q = &A::p; int *A::*r = q; } // error: cannot convert
