// std: gnu++20
// queue 872: a comment with the word const before an unnamed struct
int g(int &) { return 0; }
int g(const int &) { return 1; }
struct S {
  // this member is not const
  struct { int a; };
  S() : a(0) {}
};
int main() { S s; return g(s.a); }
