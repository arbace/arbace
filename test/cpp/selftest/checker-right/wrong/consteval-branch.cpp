int g(); constexpr int ev() { if consteval { return g(); } else { return 2; } } constexpr int a = ev(); int main() { }
// error: must be initialized by a constant expression
