// cpp-part-address-1225: the address of an element of a thread's array is no constant, [expr.const]/13; it had been taken
thread_local int ta[3];
constexpr int *p = &ta[1];
int main() { return p != &ta[1]; }
