// std: gnu++20
// queue 872: a comment with the word typedef before an unnamed union
struct S {
  // was a typedef
  union { int a; float b; };
};
int main() { S s; s.a = 0; return s.a; }
