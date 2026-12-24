// cpp-goto-1224: a call of a function that is not constexpr
int g(); int main() { constexpr int k = g(); return k; } int g() { return 1; }
