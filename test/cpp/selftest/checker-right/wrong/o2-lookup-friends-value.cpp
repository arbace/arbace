template <auto> struct Nt {}; struct S { int k; friend char g(...); }; S s; int main() { return sizeof(g(Nt<&s.k>{})); } // error: g
