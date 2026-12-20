// std: gnu++20
// queue 872: a comment between an unnamed union's const and its key
int g(int &) { return 1; }
int g(const int &) { return 0; }
struct S { const /* never written */ union { int a; float b; }; S() : a(0) {} };
int main() { S s; return g(s.a); }
