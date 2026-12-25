struct S { int k; void m() volatile { int *p = &k; } }; int main() { } // error: cannot convert
