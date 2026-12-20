// std: gnu++20
// queue 872: a comment between an unnamed class's } and its ;
// text: {:member 1}
int g(int &) { return 1; }
int g(const int &) { return 0; }
struct S { const union { int a; float b; } /* c */; const struct { int c; } // d
 ; S() : a(0), c(0) {} };
static union { int u; } /* e */;
int main() { S s; return g(s.a) + g(s.c) + u; }
