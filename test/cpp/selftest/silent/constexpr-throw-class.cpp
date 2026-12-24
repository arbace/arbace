// cpp-goto-1224: and a class object, its constructor throwing
struct S { int x; constexpr S(int a) : x(a > 2 ? throw 1 : a) {} }; int main() { constexpr S s(5); return s.x; }
