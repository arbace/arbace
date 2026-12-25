// cpp-part-address-1225: an automatic object's address that a constexpr constructor stores, [expr.const]/13; it had been taken
struct K { const int *p; constexpr K(int, const int &r) : p(&r) {} };
int main() { int l = 2; constexpr K k(1, l); return *k.p - 2; }
