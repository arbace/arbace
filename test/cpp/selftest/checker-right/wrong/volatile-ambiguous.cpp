struct S { int m() const { return 1; } int m() volatile { return 2; } }; int main() { S s; return s.m(); } // error: ambiguous
