struct A { int a[2]{3, 4}; int (&arr())[2] { return a; } }; int f(const A &a) { return a.arr()[1]; } int main() { } // error: no matching function for call
