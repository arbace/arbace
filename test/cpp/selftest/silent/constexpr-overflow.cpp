// cpp-goto-1224: a signed overflow in a constexpr variable
constexpr int f(int n) { return 2147483647 + n; } int main() { constexpr int k = f(1); return k; }
