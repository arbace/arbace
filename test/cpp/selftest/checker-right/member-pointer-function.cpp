struct K { int g() { return 1; } }; struct L : K { }; int (K::*p)() = &L::g; int (L::*q)() = &L::g; int main() { L l; return (l.*q)(); }
