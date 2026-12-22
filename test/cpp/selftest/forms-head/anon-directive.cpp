// std: gnu++20
// queue 872: a directive that ends with const before an unnamed struct
int g(int &) { return 0; }
int g(const int &) { return 1; }
struct S {
#define CONST const
  struct { int a; };
  S() : a(0) {}
};
int main() { S s; return g(s.a); }
