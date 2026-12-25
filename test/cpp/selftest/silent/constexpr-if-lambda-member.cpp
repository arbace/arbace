// cpp-ordinary-cures-1225: an if constexpr's condition in a [=] lambda of a member function naming the function's constexpr local:
// not captured, and neither is this (sizeof 1); with [=, this] reading the member n, this alone is captured
extern "C" int printf(const char *, ...);
struct A {
  int n = 9;
  void f() const {
    constexpr int k = 3;
    auto d = [=] { if constexpr (k == 3) return 5; else return 0; };
    auto e = [=, this] { if constexpr (k == 3) return n; else return 0; };
    printf("%d %zu %d %zu\n", d(), sizeof(d), e(), sizeof(e));
  }
};
int main() { A().f(); }
