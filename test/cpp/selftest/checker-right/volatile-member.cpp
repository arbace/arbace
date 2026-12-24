struct S { int m(int) { return 1; } int m(int) volatile { return 2; } }; int f() { volatile S v; return v.m(0); }
int main() { }
