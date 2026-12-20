// std: gnu++20
// queue 872: a comment with the word static before an unnamed union is no specifier
int next() { return 0; }
struct S {
  // this member is never static
  union { int a; float b; };
  S() : a(0) {}
};
int main() { S s, t; s.a = 1; t.a = 0; return s.a - 1; }
