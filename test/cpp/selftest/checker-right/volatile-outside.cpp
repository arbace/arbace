struct S { int m(); int m() volatile; }; int S::m() { return 1; } int S::m() volatile { return 2; } int main() { volatile S v; return v.m(); }
