struct A { A() { } A(const A &, int = 0) { } A(const A &, long = 0) { } }; void f(A) { } int main() { A a; f(a); } // error: ambiguous
