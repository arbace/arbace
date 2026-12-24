// cpp-goto-1224: a run-time variable's value
int main() { int a = 3; constexpr int k = a; return k; }
