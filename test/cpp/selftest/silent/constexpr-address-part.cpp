// cpp-part-address-1225: the address of a part of an automatic object is no constant, [expr.const]/13; it had been taken
struct A { int a, b[3]; };
int main() { A q{}; constexpr int *p = &q.a; *p = 1; return q.a - 1; }
