struct S { void n() { } void m() volatile { n(); } }; int main() { } // error: no matching function
