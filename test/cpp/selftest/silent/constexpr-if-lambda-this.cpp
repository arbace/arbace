// cpp-ordinary-cures-1225: an if constexpr's condition in a [this] lambda of a member function naming the function's constexpr locals,
// which need no capture (no odr-use): an int, a double and an array's element; and requires { this->n; }. this alone captured
extern "C" int printf(const char *, ...);
struct A {
  int n = 9;
  int f() {
    constexpr int k = 3; constexpr double x = 1.5; constexpr int a[] = {4, 5};
    auto d = [this] { if constexpr (k == 3 && requires { this->n; }) return n; else return 0; };
    auto e = [this] { if constexpr (x > 1 && a[1] == 5) return n + 1; else return 0; };
    return d() * 1000 + e() * 10 + (int)(sizeof(d) + sizeof(e));
  }
};
int main() { printf("%d\n", A().f()); }
