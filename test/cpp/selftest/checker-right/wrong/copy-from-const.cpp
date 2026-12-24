struct A { A() { } A(A &, int = 0) { } }; int main() { const A a; A b = a; } // error: no matching function
