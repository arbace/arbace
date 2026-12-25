struct S { int k; int &m() volatile { return k; } }; int main() { } // error: discards qualifiers
