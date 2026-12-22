// std: gnu++23
// after-tag 222/233 (clang's decl-expr-ambiguity.cpp): a block's declaration whose declarators are a variable and a function
// (`int a, b();`, the most vexing parse) is (cpp/decls (c/var a) (c/declare b [])), and the printer took only variables and
// typedefs in a group ("a declaration in a group")
int b() { return 0; }
int *g(int x) { return nullptr; }
int f() {
  int a = 0, b();
  int *p = nullptr, *g(int x), c[2] = {0, 0};
  return a + b() + (g(1) == p ? 0 : 1) + c[1];
}
int main() { return f(); }
